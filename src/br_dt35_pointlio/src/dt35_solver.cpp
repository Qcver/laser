// dt35_solver.cpp
//
// 作用：用 8 路 DT35 的测距值，在已知场地几何上做“射线匹配”，解算底盘中心
//       在场地系中的绝对位姿 (x, y, ψ)。
//
// 输入：
//   /radar/chassis_odom_raw  nav_msgs/Odometry  （本包 chassis_odom_global，雷达原始位姿，场地系）
//   /dt35/ranges          std_msgs/Float32MultiArray（8 路，m，NaN=无效）
// 输出：
//   /dt35/pose            br_dt35_pointlio/Dt35Pose
//
// 解算只在指定功能区进行（start / retry / br_fusion），
// 区域以雷达位姿判断；先验就是雷达位姿，所以先验错了会解不出来并报警，
// 不会把错误结果当成“重定位成功”。
//
// 关键约定：
//   · 场地系：原点=场地中心，+x 向上（北），+y 向左（西），+z 向上。
//   · 航向 ψ：0° = 车头（底盘 +y）朝场地 +x，逆时针为正。
//   · 底盘系：x 右 / y 前 / z 上；dt35 的 yaw 是射线相对底盘 +x 的逆时针角。
//   · z / roll / pitch 不参与解算，永远来自雷达。

#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include <geometry_msgs/msg/pose_with_covariance_stamped.hpp>

#include <Eigen/Dense>
#include <Eigen/Eigenvalues>

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "br_dt35_pointlio/field_model.hpp"
#include "br_dt35_pointlio/msg/dt35_pose.hpp"

namespace br_dt35_pointlio
{

namespace
{
constexpr size_t kChannels = 8;

struct Dt35Spec
{
  double x{0.0};
  double y{0.0};
  double z{0.0};
  double yaw_rad{0.0};
  bool enabled{false};
};

struct Observation
{
  int slot{0};
  double meas{0.0};
  double sensor_z{0.0};
};

struct SolveResult
{
  bool valid{false};
  bool yaw_fixed{false};
  std::string reason{"no_solution"};
  double x{0.0};
  double y{0.0};
  double yaw{0.0};
  double rms{0.0};
  int inliers{0};
  double lambda_min{0.0};
  int used{0};
  // 反馈给 Point-LIO iEKF 的量测协方差（map 系 x/y 与 yaw）
  Eigen::Matrix2d cov_xy{Eigen::Matrix2d::Identity() * 0.01};
  double cov_yaw{1e9};
};

// "x,y,z,yaw_deg,enabled"
Dt35Spec parseSpec(const std::string & text)
{
  std::vector<std::string> tok;
  std::stringstream ss(text);
  std::string item;
  while (std::getline(ss, item, ',')) {
    tok.push_back(item);
  }
  if (tok.size() != 5) {
    throw std::runtime_error("dt35_specs 每项必须是 x,y,z,yaw_deg,enabled：" + text);
  }
  Dt35Spec s;
  s.x = std::stod(tok[0]);
  s.y = std::stod(tok[1]);
  s.z = std::stod(tok[2]);
  s.yaw_rad = deg2rad(std::stod(tok[3]));
  std::string e = tok[4];
  e.erase(std::remove_if(e.begin(), e.end(), [](unsigned char c) {return std::isspace(c);}), e.end());
  s.enabled = (e == "true" || e == "True" || e == "1");
  return s;
}
}  // namespace

class Dt35Solver : public rclcpp::Node
{
public:
  Dt35Solver() : Node("dt35_solver")
  {
    // ---------------- 安装参数 ----------------
    // 与 launch 保持一致：底盘 500x500 mm，槽位 4-7 为实测值，0-3 未实测保持关闭。
    const std::vector<std::string> default_specs = {
      "-0.25,0.35,0.05,90,false",          // 0 上边左（前左，占位）
      "-0.35,0.25,0.05,180,false",         // 1 左边上（占位）
      "-0.35,-0.25,0.05,180,false",        // 2 左边下（占位）
      "-0.25,-0.35,0.05,-90,false",        // 3 下边左（后左，占位）
      "0.21085,-0.305,-0.075,-90,true",    // 4 下边右（后右，实测）
      "0.305,-0.21085,-0.075,0,true",      // 5 右边下（实测）
      "0.305,0.21085,-0.075,0,true",       // 6 右边上（实测）
      "0.21085,0.305,-0.075,90,true"       // 7 上边右（前右，实测）
    };
    const auto spec_texts = this->declare_parameter<std::vector<std::string>>("dt35_specs", default_specs);
    if (spec_texts.size() != kChannels) {
      RCLCPP_WARN(
        this->get_logger(), "dt35_specs 需要 %zu 项，实际 %zu 项，缺失的按“未安装”处理",
        kChannels, spec_texts.size());
    }
    specs_.resize(kChannels);
    for (size_t i = 0; i < spec_texts.size() && i < kChannels; ++i) {
      specs_[i] = parseSpec(spec_texts[i]);
    }

    const std::vector<int64_t> default_map = {0, 1, 2, 3, 4, 5, 6, 7};
    const auto map_in = this->declare_parameter<std::vector<int64_t>>("dt35_index_map", default_map);
    index_map_.fill(-1);
    for (size_t i = 0; i < map_in.size() && i < kChannels; ++i) {
      const int slot = static_cast<int>(map_in[i]);
      if (slot >= 0 && slot < static_cast<int>(kChannels)) {
        index_map_[i] = slot;
      }
    }

    // ---------------- 场地 / 队伍 ----------------
    team_color_ = this->declare_parameter<std::string>("team_color", "blue");
    field_config_path_ = this->declare_parameter<std::string>(
      "field_config", "config/field_layout.yaml");
    initial_x_ = this->declare_parameter<double>("initial_x", 0.0);
    initial_y_ = this->declare_parameter<double>("initial_y", 0.0);

    const bool mirror = (team_color_ == "blue");
    cfg_ = loadFieldConfig(field_config_path_, mirror);
    regions_ = buildRegions(cfg_, initial_x_, initial_y_);

    // ---------------- 解算参数 ----------------
    prior_sigma_xy_ = this->declare_parameter<double>("prior_sigma_xy", 0.30);
    prior_sigma_yaw_ = deg2rad(this->declare_parameter<double>("prior_sigma_yaw_deg", 5.0));
    range_sigma_ = this->declare_parameter<double>("range_sigma", 0.02);
    robust_scale_ = this->declare_parameter<double>("robust_scale", 0.15);
    max_iterations_ = this->declare_parameter<int>("max_iterations", 8);
    max_range_ = this->declare_parameter<double>("max_range", 5.0);
    // L1 重试区可能只有两面墙（2 路），允许 2 自由度解；地面/融合区仍按 3 路
    // 内点要求，误解会被 max_rms / lambda / 区域 z 门限挡住。
    min_inliers_ = this->declare_parameter<int>("min_inliers", 2);
    max_rms_ = this->declare_parameter<double>("max_rms", 0.05);
    lambda_min_thresh_ = this->declare_parameter<double>("lambda_min", 0.05);
    max_iter_step_xy_ = this->declare_parameter<double>("max_iter_step_xy", 0.25);
    max_iter_step_yaw_ = deg2rad(
      this->declare_parameter<double>("max_iter_step_yaw_deg", 3.0));
    // 解只允许在先验附近这个范围内（DT35 是局部修正，先验偏 20 cm 也是常态）
    trust_xy_ = this->declare_parameter<double>("trust_xy", 0.6);
    trust_yaw_ = deg2rad(this->declare_parameter<double>("trust_yaw_deg", 12.0));
    max_heading_dev_ = deg2rad(
      this->declare_parameter<double>("max_heading_dev_deg", 30.0));
    check_wall_height_ = this->declare_parameter<bool>("check_wall_height", true);
    wall_height_tol_ = this->declare_parameter<double>("wall_height_tol", 0.0);
    stale_timeout_ = this->declare_parameter<double>("stale_timeout", 0.5);
    region_hysteresis_ = this->declare_parameter<double>("region_hysteresis", 0.1);
    publish_rate_ = this->declare_parameter<double>("publish_rate", 100.0);
    debug_log_ = this->declare_parameter<bool>("debug_log", true);

    // ---------------- 反馈给 Point-LIO 的参数 ----------------
    // use_radar_prior_in_cost=false 时雷达位姿只作初值/信任域/区域判定，
    // 不再把先验梯度/Hessian 加入代价，避免雷达信息被重复计入。
    use_radar_prior_in_cost_ = this->declare_parameter<bool>("use_radar_prior_in_cost", true);
    publish_feedback_pose_ = this->declare_parameter<bool>("publish_feedback_pose", false);
    feedback_pose_topic_ = this->declare_parameter<std::string>(
      "feedback_pose_topic", "/dt35/pose_map");
    feedback_regions_ = this->declare_parameter<std::vector<std::string>>(
      "feedback_regions", std::vector<std::string>{});
    cov_inflation_ = this->declare_parameter<double>("cov_inflation", 4.0);
    cov_floor_xy_ = this->declare_parameter<double>("cov_floor_xy", 0.02);
    cov_floor_yaw_ = deg2rad(this->declare_parameter<double>("cov_floor_yaw_deg", 1.0));

    if (max_iterations_ < 1) {
      max_iterations_ = 1;
    }
    if (publish_rate_ <= 0.0) {
      publish_rate_ = 20.0;
    }
    range_sigma_ = std::max(range_sigma_, 1e-4);
    inv_range_var_ = 1.0 / (range_sigma_ * range_sigma_);

    // ---------------- 订阅 / 发布 ----------------
    odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
      "/radar/chassis_odom_raw", rclcpp::QoS(rclcpp::KeepLast(20)),
      std::bind(&Dt35Solver::onOdom, this, std::placeholders::_1));
    ranges_sub_ = this->create_subscription<std_msgs::msg::Float32MultiArray>(
      "/dt35/ranges", rclcpp::QoS(rclcpp::KeepLast(20)),
      std::bind(&Dt35Solver::onRanges, this, std::placeholders::_1));
    pub_ = this->create_publisher<br_dt35_pointlio::msg::Dt35Pose>("/dt35/pose", 20);
    feedback_pub_ = this->create_publisher<geometry_msgs::msg::PoseWithCovarianceStamped>(
      feedback_pose_topic_, 20);

    const auto period = std::chrono::duration<double>(1.0 / publish_rate_);
    timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(period),
      std::bind(&Dt35Solver::solveOnce, this));

    // ---------------- 启动信息 ----------------
    std::string enabled_desc;
    for (size_t i = 0; i < specs_.size(); ++i) {
      if (!specs_[i].enabled) {
        continue;
      }
      char buf[128];
      std::snprintf(
        buf, sizeof(buf), "  [%zu] (%.2f, %.2f, z=%.2f) yaw=%.0f deg\n",
        i, specs_[i].x, specs_[i].y, specs_[i].z, rad2deg(specs_[i].yaw_rad));
      enabled_desc += buf;
    }
    RCLCPP_INFO(
      this->get_logger(), "场地配置: %s（team_color=%s，区域数=%zu，墙面数=%zu）",
      field_config_path_.c_str(), team_color_.c_str(), regions_.size(), cfg_.walls.size());
    RCLCPP_INFO(
      this->get_logger(), "启用的 DT35 路数:\n%s", enabled_desc.empty() ? "  （无）\n" : enabled_desc.c_str());
    RCLCPP_INFO(
      this->get_logger(),
      "解算参数: prior_sigma=(%.2f m, %.1f deg), robust=%.3f, min_inliers=%d, max_rms=%.3f, lambda_min=%.3f, 高度过滤=%s",
      prior_sigma_xy_, rad2deg(prior_sigma_yaw_), robust_scale_, min_inliers_, max_rms_,
      lambda_min_thresh_, check_wall_height_ ? "true" : "false");
  }

private:
  // ---------------- 回调 ----------------
  void onOdom(const nav_msgs::msg::Odometry::SharedPtr msg)
  {
    odom_ = msg;
    odom_stamp_ = this->now();
    has_odom_ = true;
  }

  void onRanges(const std_msgs::msg::Float32MultiArray::SharedPtr msg)
  {
    ranges_ = msg;
    ranges_stamp_ = this->now();
    has_ranges_ = true;
  }

  // ---------------- 射线模型 ----------------
  // 底盘向量 (a, b) 在场地系中的方向：
  //   a*(sinψ, -cosψ) + b*(cosψ, sinψ)
  // 因为底盘 x（右）的方位角 = ψ - 90°，底盘 y（前）的方位角 = ψ。
  bool predictRange(
    const Dt35Spec & spec, double x, double y, double psi,
    double sensor_z, double & range) const
  {
    const double sp = std::sin(psi);
    const double cp = std::cos(psi);
    const double ca = std::cos(spec.yaw_rad);
    const double sa = std::sin(spec.yaw_rad);

    const double ox = x + spec.x * sp + spec.y * cp;
    const double oy = y - spec.x * cp + spec.y * sp;
    const double dx = ca * sp + sa * cp;
    const double dy = -ca * cp + sa * sp;

    double best = -1.0;
    for (const auto & w : cfg_.walls) {
      if (check_wall_height_ && w.height + wall_height_tol_ < sensor_z) {
        continue;
      }
      double t = 0.0;
      if (raySegment(ox, oy, dx, dy, w, t) && (best < 0.0 || t < best)) {
        best = t;
      }
    }
    for (const auto & c : cfg_.circles) {
      if (check_wall_height_ && c.height + wall_height_tol_ < sensor_z) {
        continue;
      }
      double t = 0.0;
      if (rayCircle(ox, oy, dx, dy, c, t) && (best < 0.0 || t < best)) {
        best = t;
      }
    }

    if (best <= 0.0 || best > max_range_) {
      return false;
    }
    range = best;
    return true;
  }

  // ---------------- 单帧解算 ----------------
  SolveResult solve(
    const Pose2D & prior, const std::vector<Observation> & obs,
    bool with_yaw = true, bool use_prior_cost = true) const
  {
    SolveResult res;
    double x = prior.x;
    double y = prior.y;
    double psi = prior.yaw;

    const double sx0 = std::max(prior_sigma_xy_, 1e-3);
    const double sa0 = std::max(prior_sigma_yaw_, 1e-4);

    // 代价函数（Huber 加权测距残差 + 先验），用来做 LM 的接受判据。
    // 只靠 Gauss-Newton 的步长限幅还不够：几何弱可观时（启动区贴角、贴墙停车）
    // 线性化方向会持续指向错误关联，几次迭代就能把解拖到 2 m 外。
    auto cost_at = [&](double cx, double cy, double cpsi) {
        double c = 0.0;
        for (const auto & o : obs) {
          const Dt35Spec & s = specs_[static_cast<size_t>(o.slot)];
          double r0 = 0.0;
          if (!predictRange(s, cx, cy, cpsi, o.sensor_z, r0)) {
            continue;
          }
          const double e = o.meas - r0;
          const double k = e / robust_scale_;
          c += 0.5 * robust_scale_ * robust_scale_ * std::log1p(k * k) * inv_range_var_;
        }
        if (use_prior_cost) {
          const double dx = cx - prior.x;
          const double dy = cy - prior.y;
          const double dpsi = wrapAngle(cpsi - prior.yaw);
          c += 0.5 * (dx * dx + dy * dy) / (sx0 * sx0);
          c += 0.5 * dpsi * dpsi / (sa0 * sa0);
        }
        return c;
      };

    double cost = cost_at(x, y, psi);
    double lambda = 0.0;   // 0 表示还没初始化，第一轮按 H 的量级取

    for (int it = 0; it < max_iterations_; ++it) {
      Eigen::Matrix3d H = Eigen::Matrix3d::Zero();
      Eigen::Vector3d g = Eigen::Vector3d::Zero();
      int used = 0;

      for (const auto & o : obs) {
        const Dt35Spec & s = specs_[static_cast<size_t>(o.slot)];
        double r0 = 0.0;
        if (!predictRange(s, x, y, psi, o.sensor_z, r0)) {
          continue;
        }
        const double e = o.meas - r0;

        Eigen::Vector3d J = Eigen::Vector3d::Zero();
        const double eps_xy = 1e-4;   // m
        const double eps_yaw = 1e-5;  // rad
        double rp = 0.0;
        double rm = 0.0;
        if (predictRange(s, x + eps_xy, y, psi, o.sensor_z, rp) &&
          predictRange(s, x - eps_xy, y, psi, o.sensor_z, rm))
        {
          J(0) = -(rp - rm) / (2.0 * eps_xy);
        }
        if (predictRange(s, x, y + eps_xy, psi, o.sensor_z, rp) &&
          predictRange(s, x, y - eps_xy, psi, o.sensor_z, rm))
        {
          J(1) = -(rp - rm) / (2.0 * eps_xy);
        }
        if (predictRange(s, x, y, psi + eps_yaw, o.sensor_z, rp) &&
          predictRange(s, x, y, psi - eps_yaw, o.sensor_z, rm))
        {
          J(2) = -(rp - rm) / (2.0 * eps_yaw);
        }

        // Cauchy 型有界损失：先验偏得多时，某一路可能“看到的是另一面墙”，
        // 残差能到几米；用有界损失把这种观测压到几乎无影响，避免一次线性化就走飞。
        const double k = e / robust_scale_;
        const double wgt_h = 1.0 / (1.0 + k * k);
        // 测距噪声按 range_sigma 归一化，否则“4 路测距”的信息量会远小于先验，
        // 解算就退化成一味跟着雷达走、纠不动。
        const double wgt = wgt_h * inv_range_var_;
        // with_yaw=false：把航向列清零，psi 只剩下先验项，等于固定在先验上。
        // 用于“墙面全部垂直于视线、航向不可观测”的场合（如启动区四个角落）。
        if (!with_yaw) {
          J(2) = 0.0;
        }
        H += wgt * J * J.transpose();
        g += wgt * J * e;
        ++used;
      }

      // 先验（把雷达位姿当作一个 σ 已知的观测，防止病态几何下解跑飞）
      // use_prior_cost=false 时不加入代价：雷达位姿只作初值、信任域和航向偏差检查，
      // 避免把雷达信息重复计入回传到 Point-LIO 的量测里。
      if (use_prior_cost) {
        const double sx = std::max(prior_sigma_xy_, 1e-3);
        const double sa = std::max(prior_sigma_yaw_, 1e-4);
        Eigen::Vector3d Jx = Eigen::Vector3d::Zero();
        Jx(0) = 1.0 / sx;
        H += Jx * Jx.transpose();
        g += Jx * ((x - prior.x) / sx);

        Eigen::Vector3d Jy = Eigen::Vector3d::Zero();
        Jy(1) = 1.0 / sx;
        H += Jy * Jy.transpose();
        g += Jy * ((y - prior.y) / sx);

        Eigen::Vector3d Ja = Eigen::Vector3d::Zero();
        Ja(2) = 1.0 / sa;
        H += Ja * Ja.transpose();
        g += Ja * (wrapAngle(psi - prior.yaw) / sa);
      }

      if (lambda <= 0.0) {
        lambda = 1e-4 * std::max(1.0, H.trace());
      }

      // LM：一帧内多次尝试，只有代价下降才接受；代价上升就加大阻尼重试，
      // 这样病态几何下解只会停在先验附近，不会跑飞到错误关联上去。
      bool accepted = false;
      double step_norm = 0.0;
      for (int attempt = 0; attempt < 6; ++attempt) {
        const Eigen::Matrix3d Hd = H + lambda * Eigen::Matrix3d::Identity();
        Eigen::Vector3d delta = Hd.ldlt().solve(-g);

        // 单步限幅：弱可观时一次线性化可能给出十几度的航向步长
        const double step_xy = std::hypot(delta(0), delta(1));
        if (max_iter_step_xy_ > 0.0 && step_xy > max_iter_step_xy_) {
          const double k = max_iter_step_xy_ / step_xy;
          delta(0) *= k;
          delta(1) *= k;
        }
        if (max_iter_step_yaw_ > 0.0) {
          delta(2) = std::clamp(delta(2), -max_iter_step_yaw_, max_iter_step_yaw_);
        }

        const double nx = x + delta(0);
        const double ny = y + delta(1);
        const double npsi = wrapAngle(psi + delta(2));
        const double nc = cost_at(nx, ny, npsi);

        // 信任域：解不能跑出先验附近。贴墙只有几厘米时，模型对“看到的是哪一面墙”
        // 非常敏感，一旦关联判错，代价沿错误方向单调下降，会把解拖出好几米。
        const bool in_trust =
          std::hypot(nx - prior.x, ny - prior.y) <= trust_xy_ &&
          std::fabs(wrapAngle(npsi - prior.yaw)) <= trust_yaw_;

        if (in_trust && nc <= cost) {
          x = nx;
          y = ny;
          psi = npsi;
          cost = nc;
          step_norm = delta.norm();
          lambda = std::max(lambda * 0.3, 1e-9);
          accepted = true;
          break;
        }
        lambda *= 10.0;
      }

      RCLCPP_DEBUG(
        this->get_logger(), "  [it%d] yaw=%d n=%d lam=%.2g x=%.3f y=%.3f psi=%.2f cost=%.3f",
        it, with_yaw ? 1 : 0, used, lambda, x, y, rad2deg(psi), cost);

      if (!accepted || step_norm < 1e-6) {
        break;
      }
    }

    res.x = x;
    res.y = y;
    res.yaw = psi;

    // ---- 后验统计 ----
    std::vector<double> residuals;
    Eigen::Matrix3d Hr = Eigen::Matrix3d::Zero();
    for (const auto & o : obs) {
      const Dt35Spec & s = specs_[static_cast<size_t>(o.slot)];
      double r0 = 0.0;
      if (!predictRange(s, x, y, psi, o.sensor_z, r0)) {
        continue;
      }
      residuals.push_back(o.meas - r0);

      Eigen::Vector3d J = Eigen::Vector3d::Zero();
      const double eps_xy = 1e-4;
      const double eps_yaw = 1e-5;
      double rp = 0.0;
      double rm = 0.0;
      if (predictRange(s, x + eps_xy, y, psi, o.sensor_z, rp) &&
        predictRange(s, x - eps_xy, y, psi, o.sensor_z, rm))
      {
        J(0) = -(rp - rm) / (2.0 * eps_xy);
      }
      if (predictRange(s, x, y + eps_xy, psi, o.sensor_z, rp) &&
        predictRange(s, x, y - eps_xy, psi, o.sensor_z, rm))
      {
        J(1) = -(rp - rm) / (2.0 * eps_xy);
      }
      if (predictRange(s, x, y, psi + eps_yaw, o.sensor_z, rp) &&
        predictRange(s, x, y, psi - eps_yaw, o.sensor_z, rm))
      {
        J(2) = -(rp - rm) / (2.0 * eps_yaw);
      }
      if (!with_yaw) {
        J(2) = 0.0;
      }
      Hr += J * J.transpose();
    }

    res.used = static_cast<int>(residuals.size());
    if (residuals.empty()) {
      res.valid = false;
      res.reason = "no_wall";
      return res;
    }

    double sum_sq = 0.0;
    for (double e : residuals) {
      sum_sq += e * e;
    }
    res.rms = std::sqrt(sum_sq / static_cast<double>(residuals.size()));

    const double thresh = std::max(3.0 * res.rms, 0.005);
    int inliers = 0;
    for (double e : residuals) {
      if (std::fabs(e) <= thresh) {
        ++inliers;
      }
    }
    res.inliers = inliers;

    // 2 自由度解（yaw 固定）时 J(2)=0，3x3 信息矩阵必然有一个 0 特征值；
    // 必须只看 x/y 的 2x2 子块，否则 lambda_min 永远为 0，2 自由度解会被误杀。
    double lambda_min = 0.0;
    if (with_yaw) {
      Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> es(Hr);
      lambda_min = es.eigenvalues()(0);
    } else {
      const Eigen::Matrix2d H2 = Hr.topLeftCorner<2, 2>();
      Eigen::SelfAdjointEigenSolver<Eigen::Matrix2d> es(H2);
      lambda_min = es.eigenvalues()(0);
    }
    res.lambda_min = lambda_min;

    if (res.inliers < min_inliers_) {
      res.reason = "inliers";
      return res;
    }
    if (res.rms > max_rms_) {
      res.reason = "rms";
      return res;
    }
    if (res.lambda_min < lambda_min_thresh_) {
      res.reason = "lambda";
      return res;
    }
    if (std::fabs(res.x) > cfg_.half_extent || std::fabs(res.y) > cfg_.half_extent) {
      res.reason = "out_of_field";
      return res;
    }
    if (with_yaw && std::fabs(wrapAngle(res.yaw - prior.yaw)) > max_heading_dev_) {
      res.reason = "heading_dev";
      return res;
    }

    res.valid = true;
    res.reason = "ok";
    res.yaw_fixed = !with_yaw;

    // 反馈协方差：由测距残差信息矩阵 Hr 换算，乘 cov_inflation 放大，并加下限保证正定
    const double s_r = std::max(res.rms, range_sigma_);
    const double scale = cov_inflation_ * s_r * s_r;
    Eigen::Matrix2d cov_xy = Eigen::Matrix2d::Zero();
    double cov_yaw = 1e9;
    if (with_yaw) {
      const Eigen::Matrix3d cov3 =
        scale * (Hr + 1e-9 * Eigen::Matrix3d::Identity()).inverse();
      cov_xy = cov3.topLeftCorner<2, 2>();
      cov_yaw = cov3(2, 2);
    } else {
      const Eigen::Matrix2d H2 = Hr.topLeftCorner<2, 2>() + 1e-9 * Eigen::Matrix2d::Identity();
      cov_xy = scale * H2.inverse();
    }
    cov_xy = 0.5 * (cov_xy + cov_xy.transpose());
    const double floor_xy2 = cov_floor_xy_ * cov_floor_xy_;
    cov_xy(0, 0) += floor_xy2;
    cov_xy(1, 1) += floor_xy2;
    const double min_xy2 = std::max(floor_xy2, 1e-6);
    if (!std::isfinite(cov_xy(0, 0)) || !std::isfinite(cov_xy(1, 1)) ||
      !std::isfinite(cov_xy(0, 1)) || cov_xy(0, 0) <= 0.0 || cov_xy(1, 1) <= 0.0)
    {
      cov_xy = Eigen::Matrix2d::Zero();
      cov_xy(0, 0) = min_xy2;
      cov_xy(1, 1) = min_xy2;
    }
    if (res.yaw_fixed) {
      cov_yaw = 1e9;  // yaw 不可用标记，Point-LIO 据此跳过航向行
    } else {
      const double floor_yaw2 = cov_floor_yaw_ * cov_floor_yaw_;
      if (!std::isfinite(cov_yaw) || cov_yaw < floor_yaw2) {
        cov_yaw = floor_yaw2;
      }
    }
    res.cov_xy = cov_xy;
    res.cov_yaw = cov_yaw;
    return res;
  }

  // ---------------- 定时解算 ----------------
  void solveOnce()
  {
    br_dt35_pointlio::msg::Dt35Pose out;
    out.header.stamp = this->now();
    out.header.frame_id = "map";
    out.valid = false;
    out.reason = "stale";

    if (!has_odom_ || !has_ranges_ ||
      (this->now() - odom_stamp_).seconds() > stale_timeout_ ||
      (this->now() - ranges_stamp_).seconds() > stale_timeout_)
    {
      pub_->publish(out);
      return;
    }

    const auto & p = odom_->pose.pose.position;
    const double psi = headingFromQuaternion(odom_->pose.pose.orientation);

    // 区域判断（带迟滞）
    const double margin = cfg_.region_margin;
    std::string region = classifyRegion(regions_, p.x, p.y, p.z, margin);
    if (region.empty() && !active_region_.empty()) {
      for (const auto & r : regions_) {
        if (r.name == active_region_ &&
          p.z >= r.z_min && p.z <= r.z_max &&
          pointInRegion(r.polygon, p.x, p.y, margin + region_hysteresis_))
        {
          region = r.name;
          break;
        }
      }
    }
    active_region_ = region;

    out.region = region;
    if (region.empty()) {
      out.reason = "outside_zone";
      pub_->publish(out);
      last_result_valid_ = false;
      return;
    }

    // 组装观测
    std::vector<Observation> obs;
    const auto & data = ranges_->data;
    for (size_t i = 0; i < kChannels && i < data.size(); ++i) {
      const int slot = index_map_[i];
      if (slot < 0 || slot >= static_cast<int>(kChannels)) {
        continue;
      }
      const Dt35Spec & s = specs_[static_cast<size_t>(slot)];
      if (!s.enabled) {
        continue;
      }
      const double m = static_cast<double>(data[i]);
      if (!std::isfinite(m) || m <= 0.0 || m > max_range_) {
        continue;
      }
      obs.push_back(Observation{slot, m, p.z + s.z});
    }

    if (obs.empty()) {
      out.reason = "no_dt35";
      pub_->publish(out);
      last_result_valid_ = false;
      logDebug(region, p.x, p.y, psi, p.z, obs, out);
      return;
    }

    const Pose2D prior{p.x, p.y, psi};
    // 只有真正回传给 Point-LIO 的功能区才需要去掉雷达先验代价，避免同一份雷达信息
    // 同时进入 solver 和 iEKF；start/retry 等区域结果走 /tr/reanchor，仍保留先验稳定解算。
    const bool in_feedback_region = isFeedbackRegion(region);
    const bool use_prior_cost = use_radar_prior_in_cost_ || !in_feedback_region;
    SolveResult res = solve(prior, obs, true, use_prior_cost);
    if (!res.valid) {
      // 3 自由度解失败时退化为 2 自由度（yaw 固定在雷达先验上）再试一次。
      // 典型场景：启动区贴角，几路 DT35 全部垂直于墙，航向在几何上不可观测，
      // 强行解 yaw 会让信息矩阵病态 → lambda 不通过；但 x,y 往往是可解的。
      SolveResult res2 = solve(prior, obs, false, use_prior_cost);
      if (res2.valid) {
        res = res2;
      }
    }

    out.valid = res.valid;
    out.reason = res.reason;
    out.yaw_fixed = res.yaw_fixed;
    out.x = res.x;
    out.y = res.y;
    out.yaw_deg = rad2deg(res.yaw);
    out.rms = res.rms;
    out.inliers = res.inliers;
    out.lambda_min = res.lambda_min;
    pub_->publish(out);

    // 功能区反馈位姿：发 map 系底盘位姿 + 3DOF 协方差，供 Point-LIO iEKF 更新
    if (publish_feedback_pose_ && res.valid && isFeedbackRegion(region)) {
      publishFeedbackPose(out.header.stamp, res, p.z);
    }

    last_result_valid_ = res.valid;
    last_result_reason_ = res.reason;
    logDebug(region, p.x, p.y, psi, p.z, obs, out);
  }

  bool isFeedbackRegion(const std::string & region) const
  {
    for (const auto & r : feedback_regions_) {
      if (r == region) {
        return true;
      }
    }
    return false;
  }

  // 发布 /dt35/pose_map：map 系底盘位姿（x,y,ψ）与 3DOF 协方差
  void publishFeedbackPose(
    const builtin_interfaces::msg::Time & stamp, const SolveResult & res, double z)
  {
    geometry_msgs::msg::PoseWithCovarianceStamped msg;
    msg.header.stamp = stamp;
    msg.header.frame_id = "map";
    msg.pose.pose.position.x = res.x;
    msg.pose.pose.position.y = res.y;
    msg.pose.pose.position.z = z;
    // 底盘姿态：RPY yaw = ψ - 90°，roll/pitch 由 DT35 不参与
    msg.pose.pose.orientation = quaternionFromHeading(res.yaw, 0.0, 0.0);
    msg.pose.covariance.fill(0.0);
    msg.pose.covariance[0] = res.cov_xy(0, 0);
    msg.pose.covariance[1] = res.cov_xy(0, 1);
    msg.pose.covariance[6] = res.cov_xy(1, 0);
    msg.pose.covariance[7] = res.cov_xy(1, 1);
    msg.pose.covariance[35] = res.cov_yaw;
    feedback_pub_->publish(msg);
  }

  // 1 Hz 打印，便于现场核对“每一路看到的是哪面墙”
  void logDebug(
    const std::string & region, double x, double y, double psi, double z,
    const std::vector<Observation> & obs,
    const br_dt35_pointlio::msg::Dt35Pose & out)
  {
    if (!debug_log_) {
      return;
    }
    const auto now = this->now();
    if (last_debug_time_.nanoseconds() != 0 && (now - last_debug_time_).seconds() < 1.0) {
      return;
    }
    last_debug_time_ = now;

    std::string detail;
    // 有解时按“解算位姿”算预测距离，否则按雷达先验；这样现场核对时是同一套坐标
    const double px = out.valid ? out.x : x;
    const double py = out.valid ? out.y : y;
    const double ppsi = out.valid ? deg2rad(out.yaw_deg) : psi;
    for (const auto & o : obs) {
      const Dt35Spec & s = specs_[static_cast<size_t>(o.slot)];
      double pred = 0.0;
      const bool has = predictRange(s, px, py, ppsi, o.sensor_z, pred);
      char buf[96];
      std::snprintf(
        buf, sizeof(buf), " [%d]m=%.3f%s",
        o.slot, o.meas, has ? "" : "(no_wall)");
      detail += buf;
      if (has) {
        char b2[48];
        std::snprintf(b2, sizeof(b2), " p=%.3f", pred);
        detail += b2;
      }
    }

    RCLCPP_INFO(
      this->get_logger(),
      "zone=%s valid=%d(%s) radar=(%.3f,%.3f,%.1fdeg) dt35=(%.3f,%.3f,%.1fdeg) rms=%.4f inl=%d lam=%.3f n=%zu%s",
      region.c_str(), out.valid ? 1 : 0, out.reason.c_str(),
      x, y, rad2deg(psi), out.x, out.y, out.yaw_deg, out.rms, out.inliers, out.lambda_min,
      obs.size(), detail.c_str());
  }

  // ---- 安装 / 场地 ----
  std::vector<Dt35Spec> specs_;
  std::array<int, kChannels> index_map_{};
  std::string team_color_;
  std::string field_config_path_;
  double initial_x_{0.0};
  double initial_y_{0.0};
  FieldConfig cfg_;
  std::vector<Region> regions_;

  // ---- 参数 ----
  double prior_sigma_xy_{0.3};
  double prior_sigma_yaw_{0.1};
  double range_sigma_{0.02};
  double inv_range_var_{2500.0};
  double robust_scale_{0.15};
  int max_iterations_{8};
  double max_range_{5.0};
  int min_inliers_{3};
  double max_rms_{0.05};
  double lambda_min_thresh_{0.05};
  double max_iter_step_xy_{0.25};
  double max_iter_step_yaw_{0.052};
  double trust_xy_{0.6};
  double trust_yaw_{0.209};
  double max_heading_dev_{0.5};
  bool check_wall_height_{true};
  double wall_height_tol_{0.0};
  double stale_timeout_{0.5};
  double region_hysteresis_{0.1};
  double publish_rate_{20.0};
  bool debug_log_{true};

  // ---- 反馈给 Point-LIO 的参数 ----
  bool use_radar_prior_in_cost_{true};
  bool publish_feedback_pose_{false};
  std::string feedback_pose_topic_;
  std::vector<std::string> feedback_regions_;
  double cov_inflation_{4.0};
  double cov_floor_xy_{0.02};
  double cov_floor_yaw_{0.0175};

  // ---- 状态 ----
  nav_msgs::msg::Odometry::SharedPtr odom_;
  std_msgs::msg::Float32MultiArray::SharedPtr ranges_;
  rclcpp::Time odom_stamp_{0, 0, RCL_ROS_TIME};
  rclcpp::Time ranges_stamp_{0, 0, RCL_ROS_TIME};
  bool has_odom_{false};
  bool has_ranges_{false};
  std::string active_region_;
  bool last_result_valid_{false};
  std::string last_result_reason_;
  rclcpp::Time last_debug_time_{0, 0, RCL_ROS_TIME};

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr ranges_sub_;
  rclcpp::Publisher<br_dt35_pointlio::msg::Dt35Pose>::SharedPtr pub_;
  rclcpp::Publisher<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr feedback_pub_;
  rclcpp::TimerBase::SharedPtr timer_;
};

}  // namespace br_dt35_pointlio

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  try {
    rclcpp::spin(std::make_shared<br_dt35_pointlio::Dt35Solver>());
  } catch (const std::exception & e) {
    RCLCPP_ERROR(rclcpp::get_logger("dt35_solver"), "启动失败: %s", e.what());
    rclcpp::shutdown();
    return 1;
  }
  rclcpp::shutdown();
  return 0;
}
