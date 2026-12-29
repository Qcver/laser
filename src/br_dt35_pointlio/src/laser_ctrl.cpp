// laser_ctrl.cpp
//
// 作用：纠偏决策 + 最终位姿输出。
//
//   输入：
//     /radar/chassis_odom_raw  nav_msgs/Odometry        雷达（Point-LIO）全局位姿（已重锚）
//     /dt35/pose               br_dt35_pointlio/Dt35Pose DT35 解算出的绝对位姿
//   输出：
//     /global/chassis_odom     br_dt35_pointlio/ChassisPose  最终底盘位姿（10 Hz，x/y/z + RPY）
//     /tr/calib_status         br_dt35_pointlio/CalibStatus  是否校准 + 校准前后 6 自由度位姿
//     /tr/reanchor             geometry_msgs/PoseWithCovarianceStamped 重锚指令
//     TF map->base_link                                 只由本节点发布
//
// 纠偏分两层：
//   · 硬覆盖（start / retry；br_fusion 也可由 YAML mode=override 启用）：不在本地改坐标，
//     而是把 DT35 解出的位姿发到 /tr/reanchor，让雷达节点覆盖自己的
//     initial_x/initial_y/initial_yaw_deg。这样雷达话题本身就是准的，离开校准区也不会回退。
//     等待期内先按住上一帧，避免旧 C 与已重锚的雷达数据叠加；超时（雷达没响应）则退回本地纠偏。
//   · 门限融合（YAML mode=fuse 的区域）：本地平面刚性变换 C，P_out = C ∘ P_raw。
//     先按 gate 卡住“偏差过大”的解，再按 alpha 向 C_target 靠拢，并对每帧变化
//     限幅，避免控制环抖动。
//   · z / roll / pitch 永远来自雷达，只改 x, y, ψ。
//
// 航向约定：ψ = 0° 表示车头（底盘 +y）朝场地 +x，逆时针为正；
//           底盘 x 轴方位 θ = ψ - 90°，也就是 global_chassis_odom 输出的 RPY yaw。

#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/pose_with_covariance_stamped.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2_ros/transform_broadcaster.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <memory>
#include <string>
#include <vector>

#include "br_dt35_pointlio/field_model.hpp"
#include "br_dt35_pointlio/msg/calib_status.hpp"
#include "br_dt35_pointlio/msg/chassis_pose.hpp"
#include "br_dt35_pointlio/msg/dt35_pose.hpp"

namespace br_dt35_pointlio
{

class LaserCtrl : public rclcpp::Node
{
public:
  LaserCtrl() : Node("laser_ctrl")
  {
    // ---------------- 话题 / 坐标系 ----------------
    odom_topic_ = this->declare_parameter<std::string>(
      "radar_odom_topic", "/radar/chassis_odom_raw");
    dt35_topic_ = this->declare_parameter<std::string>("dt35_pose_topic", "/dt35/pose");
    // 最终对外位姿直接发在 /global/chassis_odom 上（ChassisPose：x/y/z + RPY）：
    // 下游（控制/导航）订阅这一个话题即可，它永远是被 DT35 修正过的。
    output_topic_ = this->declare_parameter<std::string>(
      "output_pose_topic", "/global/chassis_odom");
    status_topic_ = this->declare_parameter<std::string>("status_topic", "/tr/calib_status");
    map_frame_id_ = this->declare_parameter<std::string>("map_frame_id", "map");
    base_frame_id_ = this->declare_parameter<std::string>("base_frame_id", "base_link");
    publish_tf_ = this->declare_parameter<bool>("publish_tf", true);

    publish_rate_ = this->declare_parameter<double>("publish_rate", 10.0);
    output_filter_window_ = this->declare_parameter<int>("output_filter_window", 5);
    if (output_filter_window_ < 1) {
      output_filter_window_ = 1;
    }
    status_rate_ = this->declare_parameter<double>("status_rate", 5.0);
    print_rate_ = this->declare_parameter<double>("print_rate", 2.0);
    stale_timeout_ = this->declare_parameter<double>("stale_timeout", 0.5);

    // ---------------- 场地 / 队伍 ----------------
    team_color_ = this->declare_parameter<std::string>("team_color", "blue");
    field_config_path_ = this->declare_parameter<std::string>(
      "field_config", "config/field_layout.yaml");
    initial_x_ = this->declare_parameter<double>("initial_x", 0.0);
    initial_y_ = this->declare_parameter<double>("initial_y", 0.0);

    const bool mirror = (team_color_ == "blue");
    cfg_ = loadFieldConfig(field_config_path_, mirror);
    regions_ = buildRegions(cfg_, initial_x_, initial_y_);

    // ---------------- 校准参数 ----------------
    confirm_frames_ = this->declare_parameter<int>("confirm_frames", 100);
    // 开机位姿是整场锚点：用 20 帧（20 Hz 下 1 s）均值，比 10 帧更稳；
    // 再长收益递减（相邻解高度相关，且系统性偏差不随帧数减小）。
    dt35_rate_hz_ = this->declare_parameter<double>("dt35_rate_hz", 100.0);
    start_confirm_frames_ = this->declare_parameter<int>("start_confirm_frames", 100);
    confirm_pos_std_ = this->declare_parameter<double>("confirm_pos_std", 0.02);
    confirm_yaw_std_ = deg2rad(
      this->declare_parameter<double>("confirm_yaw_std_deg", 0.5));

    // 硬覆盖的合理性校验：DT35 与雷达差太多说明解错了，宁可不改
    max_override_xy_ = this->declare_parameter<double>("max_override_xy", 1.5);
    max_override_yaw_ = deg2rad(
      this->declare_parameter<double>("max_override_yaw_deg", 30.0));
    // 非 start/retry 区域若切到 override（例如 br_fusion），用更严的门限，
    // 防止一次被塔基带偏的解把整场基准拉走。
    override_gate_xy_ = this->declare_parameter<double>("override_gate_xy", 0.35);
    override_gate_yaw_ = deg2rad(
      this->declare_parameter<double>("override_gate_yaw_deg", 5.0));

    // 重锚：把 DT35 解出的位姿发给雷达节点，由雷达在自己变换链里覆盖初值
    reanchor_topic_ = this->declare_parameter<std::string>("reanchor_topic", "/tr/reanchor");
    reanchor_timeout_ = this->declare_parameter<double>("reanchor_timeout", 0.3);
    reanchor_pos_tol_ = this->declare_parameter<double>("reanchor_pos_tol", 0.05);
    reanchor_yaw_tol_ = deg2rad(
      this->declare_parameter<double>("reanchor_yaw_tol_deg", 2.0));

    // 相邻两帧 DT35 解的最大间隔；超过就认为“不是连续帧”，确认窗口重数
    confirm_gap_timeout_ = this->declare_parameter<double>("confirm_gap_timeout", 0.15);

    // 雷达线速度的中值滤波窗口（帧，50 Hz 下 5 帧 = 100 ms）
    speed_filter_window_ = this->declare_parameter<int>("speed_filter_window", 5);

    fuse_gate_xy_ = this->declare_parameter<double>("fuse_gate_xy", 0.5);
    fuse_gate_yaw_ = deg2rad(this->declare_parameter<double>("fuse_gate_yaw_deg", 10.0));
    fuse_alpha_ = this->declare_parameter<double>("fuse_alpha", 0.3);
    max_step_xy_ = this->declare_parameter<double>("max_step_xy", 0.01);
    max_step_yaw_ = deg2rad(this->declare_parameter<double>("max_step_yaw_deg", 0.2));
    // 本地融合纠偏的硬上限（相对雷达重锚后的位姿）
    max_fuse_xy_ = this->declare_parameter<double>("max_fuse_xy", 0.6);
    max_fuse_yaw_ = deg2rad(this->declare_parameter<double>("max_fuse_yaw_deg", 10.0));
    // true 时 fuse 区纠偏交给 Point-LIO iEKF（/dt35/pose_for_lio），本地不再修改 C_
    lio_feedback_enabled_ = this->declare_parameter<bool>("lio_feedback_enabled", false);

    if (confirm_frames_ < 1) {
      confirm_frames_ = 1;
    }
    if (start_confirm_frames_ < 1) {
      start_confirm_frames_ = 1;
    }
    if (dt35_rate_hz_ <= 0.0) {
      dt35_rate_hz_ = 100.0;
    }
    if (speed_filter_window_ < 1) {
      speed_filter_window_ = 1;
    }
    if (publish_rate_ <= 0.0) {
      publish_rate_ = 10.0;
    }
    if (status_rate_ <= 0.0) {
      status_rate_ = 5.0;
    }
    if (print_rate_ <= 0.0) {
      print_rate_ = 2.0;
    }
    fuse_alpha_ = std::clamp(fuse_alpha_, 0.0, 1.0);

    // ---------------- 订阅 / 发布 ----------------
    odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
      odom_topic_, rclcpp::QoS(rclcpp::KeepLast(20)),
      std::bind(&LaserCtrl::onOdom, this, std::placeholders::_1));
    dt35_sub_ = this->create_subscription<br_dt35_pointlio::msg::Dt35Pose>(
      dt35_topic_, rclcpp::QoS(rclcpp::KeepLast(20)),
      std::bind(&LaserCtrl::onDt35Pose, this, std::placeholders::_1));

    odom_pub_ = this->create_publisher<br_dt35_pointlio::msg::ChassisPose>(output_topic_, 10);
    status_pub_ = this->create_publisher<br_dt35_pointlio::msg::CalibStatus>(status_topic_, 10);
    reanchor_pub_ = this->create_publisher<geometry_msgs::msg::PoseWithCovarianceStamped>(
      reanchor_topic_, 10);
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);

    timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(1.0 / publish_rate_)),
      std::bind(&LaserCtrl::publishOutput, this));
    status_timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(1.0 / status_rate_)),
      std::bind(&LaserCtrl::publishStatus, this));
    print_timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(1.0 / print_rate_)),
      std::bind(&LaserCtrl::printStatus, this));

    RCLCPP_INFO(
      this->get_logger(),
      "laser_ctrl: [%s] + [%s] -> [%s] / [%s]，team_color=%s，publish_tf=%s",
      odom_topic_.c_str(), dt35_topic_.c_str(), output_topic_.c_str(), status_topic_.c_str(),
      team_color_.c_str(), publish_tf_ ? "true" : "false");
    RCLCPP_INFO(
      this->get_logger(),
      "校准：start 硬覆盖（连续 %d 帧 = %.2f s，取均值，不看速度）；retry 硬覆盖（连续 %d 帧 = %.2f s）；"
      "两者均要求位置 std<%.3f m、航向 std<%.1f deg，且与雷达偏差 <%.2f m / %.1f deg；"
      "br_fusion 等其它区域按 YAML mode（fuse=门限融合 / override=硬覆盖）；"
      "fuse 门限 %.2f m / %.1f deg，alpha=%.2f，每帧限幅 %.3f m / %.2f deg",
      start_confirm_frames_, start_confirm_frames_ / dt35_rate_hz_,
      confirm_frames_, confirm_frames_ / dt35_rate_hz_,
      confirm_pos_std_, rad2deg(confirm_yaw_std_),
      max_override_xy_, rad2deg(max_override_yaw_),
      fuse_gate_xy_, rad2deg(fuse_gate_yaw_), fuse_alpha_,
      max_step_xy_, rad2deg(max_step_yaw_));
    RCLCPP_INFO(
      this->get_logger(),
      "硬校准落地方式：发 [%s] 让雷达节点重锚（超时 %.2f s 则退回本地纠偏），"
      "不再在本地叠加 C_", reanchor_topic_.c_str(), reanchor_timeout_);
    RCLCPP_INFO(
      this->get_logger(), "速度判据：雷达 twists 取 %d 帧中值（50 Hz 下 %.0f ms），再与各区域速度上限比较",
      speed_filter_window_, speed_filter_window_ * 100.0);
    for (const auto & r : regions_) {
      char speed_text[32] = {0};
      if (r.name == "start") {
        std::snprintf(speed_text, sizeof(speed_text), "不看");
      } else {
        std::snprintf(speed_text, sizeof(speed_text), "%.2f", r.speed_max);
      }
      RCLCPP_INFO(
        this->get_logger(), "  区域 %-10s 速度上限 %s m/s，模式 %s",
        r.name.c_str(), speed_text, r.mode.c_str());
    }
  }

private:
  // ---------------- 回调 ----------------
  void onOdom(const nav_msgs::msg::Odometry::SharedPtr msg)
  {
    odom_ = msg;
    odom_stamp_ = this->now();
    has_odom_ = true;

    const auto & v = msg->twist.twist.linear;
    speed_window_.push_back(std::hypot(v.x, v.y));
    while (static_cast<int>(speed_window_.size()) > speed_filter_window_) {
      speed_window_.pop_front();
    }
    std::vector<double> tmp(speed_window_.begin(), speed_window_.end());
    std::sort(tmp.begin(), tmp.end());
    const size_t n = tmp.size();
    speed_filtered_ = (n % 2 == 1) ? tmp[n / 2] : 0.5 * (tmp[n / 2 - 1] + tmp[n / 2]);
  }

  void onDt35Pose(const br_dt35_pointlio::msg::Dt35Pose::SharedPtr msg)
  {
    dt35_ = msg;
    dt35_yaw_fixed_ = msg->yaw_fixed;
    dt35_stamp_ = this->now();
    has_dt35_ = true;
    evaluate();
  }

  // ---------------- 位姿读取 ----------------
  // 雷达位姿 -> (x, y, ψ) + z/roll/pitch
  bool radarPose(Pose2D & planar, double & z, double & roll, double & pitch) const
  {
    if (!has_odom_ || !odom_) {
      return false;
    }
    const auto & p = odom_->pose.pose.position;
    double theta = 0.0;
    rpyFromQuaternion(odom_->pose.pose.orientation, roll, pitch, theta);
    planar = Pose2D{p.x, p.y, wrapAngle(theta + 0.5 * kPi)};
    z = p.z;
    return true;
  }

  // 雷达线速度模长，取最近 speed_filter_window_ 帧的中值。
  // 单帧 twist 偶发毛刺在中值滤波后会被去掉，避免速度条件被噪声打断。
  double linearSpeed() const
  {
    return speed_filtered_;
  }

  const Region * findRegion(const std::string & name) const
  {
    for (const auto & r : regions_) {
      if (r.name == name) {
        return &r;
      }
    }
    return nullptr;
  }

  // ---------------- 纠偏决策 ----------------
  void evaluate()
  {
    // DT35 解中间断过档（超过 confirm_gap_timeout 没有新解），
    // 之前的样本不能算“连续帧”，清掉重数。
    const rclcpp::Time now = this->now();
    if (last_eval_time_.nanoseconds() != 0 &&
      (now - last_eval_time_).seconds() > confirm_gap_timeout_)
    {
      confirm_samples_.clear();
      confirm_trigger_.clear();
    }
    last_eval_time_ = now;

    Pose2D raw;
    double z = 0.0;
    double roll = 0.0;
    double pitch = 0.0;
    if (!radarPose(raw, z, roll, pitch)) {
      return;
    }
    // 硬校准时重锚指令要把 z/roll/pitch 一起带上，DT35 只改 x,y,ψ
    cur_z_ = z;
    cur_roll_ = roll;
    cur_pitch_ = pitch;

    // 区域判定必须用“纠偏后的位姿”，因为 field_layout.yaml 里的多边形是场地坐标；
    // 用纯雷达位姿会在 C_ 有几十厘米偏置时把边界判错。
    const Pose2D cur = compose(C_, raw);
    current_region_ = classifyRegion(regions_, cur.x, cur.y, z, cfg_.region_margin);
    const Region * region = findRegion(current_region_);
    if (region == nullptr) {
      event_active_ = false;
      trigger_.clear();
      confirm_samples_.clear();
      confirm_trigger_.clear();
      fuse_samples_.clear();
      fuse_trigger_.clear();
      // 不在任何功能区也要重新武装：否则开机那一次硬校准的 latch 会一直挂着，
      // 之后回到启动区重试时就不肯再覆盖了。
      hard_latched_ = false;
      return;
    }

    const double speed = linearSpeed();
    const bool dt35_ok = has_dt35_ && dt35_ &&
      (this->now() - dt35_stamp_).seconds() <= stale_timeout_ && dt35_->valid;

    bool active = false;
    std::string mode;
    std::string trigger;
    int required = confirm_frames_;

    if (region->name == "start" || region->name == "retry") {
      // 同一块物理区域，按是否已校准切换语义：
      //   未校准 -> 开机定位（start）：连续 start_confirm_frames_ 帧一致后覆盖，取均值
      //   已校准 -> 重试（retry）：要求车头基本朝 +x，连续 confirm_frames_ 帧一致后覆盖
      // 两者都不信单帧：开机位姿是整场锚点，单帧解可能只是某一刻的偶发结果。
      if (!calibrated_) {
        // 开机不看速度：车本来就静止，用「连续 10 帧一致 + 与雷达偏差校验」兜底
        active = true;
        trigger = "start";
        required = start_confirm_frames_;
      } else {
        // 已校准后的 retry 必须落到更小的 retry 区（默认 ±0.35 m，即启动方块内），
        // 不能沿用 start 的 ±0.8 m 外圈：否则车中心离方块还有 0.5 m 就会触发重锚。
        const bool in_retry = anyRegionContains(
          regions_, "retry", cur.x, cur.y, z, cfg_.region_margin);
        active = in_retry &&
          speed <= cfg_.retry_speed_max &&
          std::fabs(cur.yaw) <= deg2rad(cfg_.retry_yaw_max_deg);
        trigger = "retry";
        if (in_retry) {
          current_region_ = "retry";
        }
      }
      mode = "override";
    } else {
      required = region->confirm_frames > 0 ? region->confirm_frames : confirm_frames_;
      active = speed <= region->speed_max;
      trigger = region->name;
      mode = region->mode;
    }

    if (!active) {
      // 离开区域 / 速度或航向条件不满足：清空确认窗口并重新武装硬校准
      event_active_ = false;
      trigger_.clear();
      confirm_samples_.clear();
      confirm_trigger_.clear();
      fuse_samples_.clear();
      fuse_trigger_.clear();
      hard_latched_ = false;
      return;
    }
    if (!dt35_ok) {
      // DT35 短暂掉帧（贴盲区、解算失败）不解除 latch，
      // 否则恢复后会原地又触发一次 retry，造成无意义的二次重锚。
      event_active_ = false;
      trigger_.clear();
      confirm_samples_.clear();
      confirm_trigger_.clear();
      fuse_samples_.clear();
      fuse_trigger_.clear();
      return;
    }

    event_active_ = true;

    const Pose2D target{dt35_->x, dt35_->y, deg2rad(dt35_->yaw_deg)};
    if (mode == "override") {
      tryHardOverride(trigger, raw, target, required);
    } else if (lio_feedback_enabled_) {
      // fuse 区纠偏由 Point-LIO iEKF 处理：本地保持 C_ 不变，避免双重纠偏
      fuse_samples_.clear();
      fuse_trigger_.clear();
      RCLCPP_INFO_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "[fuse 反馈模式] zone=%s 纠偏由 Point-LIO iEKF 处理，本地 C_ 保持不变",
        trigger.c_str());
    } else {
      tryFuseConfirmed(trigger, raw, target, required);
    }
  }

  // 硬覆盖：连续 required 帧一致后，用这 required 帧的均值把位姿改成 DT35 解。
  // 开机 required = start_confirm_frames_，重试 required = confirm_frames_。
  // 同一次停留只触发一次，离开区域后重新武装，避免原地反复硬跳。
  void tryHardOverride(
    const std::string & trigger, const Pose2D & raw, const Pose2D & target, int required)
  {
    if (hard_latched_) {
      return;
    }
    // 该区域航向不可观测时（solver 只给出 x,y），航向沿用雷达当前值，不做覆盖
    const Pose2D tgt = dt35_yaw_fixed_ ? Pose2D{target.x, target.y, raw.yaw} : target;
    if (confirm_trigger_ != trigger) {
      confirm_samples_.clear();
      confirm_trigger_ = trigger;
    }
    confirm_samples_.push_back(tgt);
    while (static_cast<int>(confirm_samples_.size()) > required) {
      confirm_samples_.pop_front();
    }
    if (static_cast<int>(confirm_samples_.size()) < required) {
      return;
    }

    const double n = static_cast<double>(confirm_samples_.size());
    double mx = 0.0;
    double my = 0.0;
    double cs = 0.0;
    double sn = 0.0;
    for (const auto & s : confirm_samples_) {
      mx += s.x;
      my += s.y;
      cs += std::cos(s.yaw);
      sn += std::sin(s.yaw);
    }
    mx /= n;
    my /= n;
    const double myaw = std::atan2(sn, cs);

    double vx = 0.0;
    double vy = 0.0;
    double vth = 0.0;
    for (const auto & s : confirm_samples_) {
      vx += (s.x - mx) * (s.x - mx);
      vy += (s.y - my) * (s.y - my);
      const double d = wrapAngle(s.yaw - myaw);
      vth += d * d;
    }
    const double sx = std::sqrt(vx / n);
    const double sy = std::sqrt(vy / n);
    const double sth = std::sqrt(vth / n);

    if (sx > confirm_pos_std_ || sy > confirm_pos_std_ || sth > confirm_yaw_std_) {
      return;  // 解算还不稳定，继续等
    }

    // 合理性校验：DT35 解与雷达差太多，说明解算本身有问题，宁可不改。
    // start/retry 是整场锚点，允许 1.5 m / 30°；其它区域（如 br_fusion 切 override）
    // 用更严的 0.35 m / 5°，避免被遮挡的错解把基准拉走。
    const bool startup = (trigger == "start" || trigger == "retry");
    const double gate_xy = startup ? max_override_xy_ : override_gate_xy_;
    const double gate_yaw = startup ? max_override_yaw_ : override_gate_yaw_;
    const double dxy = std::hypot(mx - raw.x, my - raw.y);
    const double dth = std::fabs(wrapAngle(myaw - raw.yaw));
    if (dxy > gate_xy || dth > gate_yaw) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "[硬校准被拒] trigger=%s DT35 与雷达差 %.2f m / %.1f deg，超过 %.2f m / %.1f deg，保持雷达位姿",
        trigger.c_str(), dxy, rad2deg(dth), gate_xy, rad2deg(gate_yaw));
      confirm_samples_.clear();  // 丢弃这批样本，等下一批再判
      confirm_trigger_.clear();
      return;
    }

    const Pose2D P_target{mx, my, myaw};
    const bool first = !calibrated_;
    calibrated_ = true;
    hard_latched_ = true;
    trigger_ = trigger;  // 只有真正下发重锚时才更新状态里的 trigger
    confirm_samples_.clear();
    confirm_trigger_.clear();

    // 不在本地改 C_，而是让雷达节点自己重锚（覆盖 initial_x/initial_y/initial_yaw），
    // 这样 /radar/chassis_odom_raw 本身就是准的，离开校准区也不会回退。
    requestReanchor(P_target);

    RCLCPP_INFO(
      this->get_logger(),
      "[硬校准] trigger=%s%s radar=(%.3f, %.3f, %.1fdeg) -> dt35=(%.3f, %.3f, %.1fdeg)，"
      "已下发重锚指令",
      trigger.c_str(), first ? "（开机定位）" : "",
      raw.x, raw.y, rad2deg(raw.yaw), P_target.x, P_target.y, rad2deg(P_target.yaw));
  }

  // 把目标位姿发给雷达节点，让它把自己的输出钳到该位姿
  void requestReanchor(const Pose2D & target)
  {
    geometry_msgs::msg::PoseWithCovarianceStamped req;
    req.header.stamp = this->now();
    req.header.frame_id = map_frame_id_;
    req.pose.pose.position.x = target.x;
    req.pose.pose.position.y = target.y;
    req.pose.pose.position.z = cur_z_;
    req.pose.pose.orientation = quaternionFromHeading(target.yaw, cur_roll_, cur_pitch_);
    reanchor_pub_->publish(req);

    reanchor_pending_ = true;
    reanchor_target_ = target;
    reanchor_deadline_ = this->now() + rclcpp::Duration::from_seconds(reanchor_timeout_);
  }

  // 雷达输出是否已经被钳到重锚目标
  bool radarReachedTarget(const Pose2D & raw) const
  {
    const double dxy = std::hypot(raw.x - reanchor_target_.x, raw.y - reanchor_target_.y);
    const double dth = std::fabs(wrapAngle(raw.yaw - reanchor_target_.yaw));
    return dxy <= reanchor_pos_tol_ && dth <= reanchor_yaw_tol_;
  }

  // 融合前先攒 required 帧 DT35 解，取均值再融合：
  // 单帧解可能被近墙/遮挡带偏，25 帧均值比逐帧 alpha 更稳。
  void tryFuseConfirmed(
    const std::string & trigger, const Pose2D & raw, const Pose2D & target, int required)
  {
    if (required < 1) {
      required = 1;
    }
    if (fuse_trigger_ != trigger) {
      fuse_samples_.clear();
      fuse_trigger_ = trigger;
    }
    fuse_samples_.push_back(target);
    while (static_cast<int>(fuse_samples_.size()) > required) {
      fuse_samples_.pop_front();
    }
    if (static_cast<int>(fuse_samples_.size()) < required) {
      return;
    }
    const double n = static_cast<double>(fuse_samples_.size());
    double mx = 0.0;
    double my = 0.0;
    double cs = 0.0;
    double sn = 0.0;
    for (const auto & s : fuse_samples_) {
      mx += s.x;
      my += s.y;
      cs += std::cos(s.yaw);
      sn += std::sin(s.yaw);
    }
    tryFuse(trigger, raw, Pose2D{mx / n, my / n, std::atan2(sn, cs)});
  }

  // 门限融合：偏差太离谱就拒绝；否则按 alpha 靠拢并限幅
  void tryFuse(const std::string & trigger, const Pose2D & raw, const Pose2D & target)
  {
    if (fuse_alpha_ <= 0.0) {
      return;
    }
    const Pose2D out = compose(C_, raw);
    // 航向不可观测时只用 DT35 修位置，航向保持雷达值
    const Pose2D tgt = dt35_yaw_fixed_ ? Pose2D{target.x, target.y, out.yaw} : target;
    const double dxy = std::hypot(tgt.x - out.x, tgt.y - out.y);
    const double dth = wrapAngle(tgt.yaw - out.yaw);

    if (dxy > fuse_gate_xy_ || std::fabs(dth) > fuse_gate_yaw_) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "[融合被拒] trigger=%s 偏差过大：dt35 与当前输出差 %.3f m / %.1f deg（门限 %.2f m / %.1f deg）",
        trigger.c_str(), dxy, rad2deg(dth), fuse_gate_xy_, rad2deg(fuse_gate_yaw_));
      return;
    }

    const Pose2D C_target = relative(tgt, raw);

    // 平移线性插值、航向按最短角插值
    double nx = C_.x + fuse_alpha_ * (C_target.x - C_.x);
    double ny = C_.y + fuse_alpha_ * (C_target.y - C_.y);
    double nth = wrapAngle(C_.yaw + fuse_alpha_ * wrapAngle(C_target.yaw - C_.yaw));

    // 每帧变化限幅
    double dx = nx - C_.x;
    double dy = ny - C_.y;
    const double dn = std::hypot(dx, dy);
    if (dn > max_step_xy_ && dn > 1e-9) {
      const double k = max_step_xy_ / dn;
      dx *= k;
      dy *= k;
    }
    double dth_step = wrapAngle(nth - C_.yaw);
    dth_step = std::clamp(dth_step, -max_step_yaw_, max_step_yaw_);

    C_ = Pose2D{C_.x + dx, C_.y + dy, wrapAngle(C_.yaw + dth_step)};

    // 本地纠偏只允许是“微调”：DT35 解偶尔会被近墙的错关联带偏，若放任 C 无限
    // 累积，一个错解就能把整场位姿慢慢拖走。这里给它一个硬上限。
    const double cxy = std::hypot(C_.x, C_.y);
    if (cxy > max_fuse_xy_ && cxy > 1e-9) {
      const double k = max_fuse_xy_ / cxy;
      C_.x *= k;
      C_.y *= k;
    }
    C_.yaw = std::clamp(C_.yaw, -max_fuse_yaw_, max_fuse_yaw_);
    trigger_ = trigger;  // 只有真正应用融合时才更新触发来源
  }

  // ---------------- 输出 ----------------
  void publishOutput()
  {
    Pose2D raw;
    double z = 0.0;
    double roll = 0.0;
    double pitch = 0.0;
    if (!radarPose(raw, z, roll, pitch)) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "等待雷达位姿 %s ...", odom_topic_.c_str());
      return;
    }

    // 开机校准完成前不对外发布任何坐标（话题与 TF 都停），
    // 避免下游控制拿到一个还没被 DT35 确认过的初始位姿。
    if (!calibrated_) {
      out_window_.clear();
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "开机校准中（等待连续 %d 帧一致的 DT35 解），暂不输出 %s 与 TF %s->%s",
        start_confirm_frames_, output_topic_.c_str(),
        map_frame_id_.c_str(), base_frame_id_.c_str());
      return;
    }

    // 重锚等待期：雷达还没把输出钳到 DT35 位姿时，先按住上一帧不动。
    // 否则旧 C_ 会和已经重锚的雷达数据叠加，出现双重修正的跳变。
    bool hold = false;
    if (reanchor_pending_) {
      if (radarReachedTarget(raw)) {
        reanchor_pending_ = false;
        C_ = Pose2D{0.0, 0.0, 0.0};
        out_window_.clear();
        RCLCPP_INFO(
          this->get_logger(),
          "[重锚生效] 雷达输出已等于 DT35 解 pos=(%.3f, %.3f, ψ=%.1fdeg)",
          raw.x, raw.y, rad2deg(raw.yaw));
      } else if (this->now() >= reanchor_deadline_) {
        reanchor_pending_ = false;
        C_ = relative(reanchor_target_, raw);
        out_window_.clear();
        RCLCPP_WARN(
          this->get_logger(),
          "[重锚超时] %.2f s 内雷达未重锚，退回本地纠偏 C=(%.3f, %.3f, %.1fdeg)",
          reanchor_timeout_, C_.x, C_.y, rad2deg(C_.yaw));
      } else if (has_pub_) {
        hold = true;
      } else {
        return;  // 开机阶段还没有可冻结的位姿，等重锚生效
      }
    }

    Pose2D out = hold ? Pose2D{last_pub_x_, last_pub_y_, last_pub_yaw_} : compose(C_, raw);
    double oz = hold ? last_pub_z_ : z;
    double oroll = hold ? last_pub_roll_ : roll;
    double opitch = hold ? last_pub_pitch_ : pitch;

    // 对外输出滑动均值滤波（窗口 n，默认 5）：
    // 位置/roll/pitch 算术平均，航向做圆均值；重锚生效时清空窗口，避免新旧基准混叠。
    if (!hold) {
      OutSample s{out.x, out.y, oz, oroll, opitch, out.yaw};
      out_window_.push_back(s);
      while (static_cast<int>(out_window_.size()) > output_filter_window_) {
        out_window_.pop_front();
      }
      if (out_window_.size() > 1) {
        const double n = static_cast<double>(out_window_.size());
        double sx = 0.0, sy = 0.0, sz = 0.0, sroll = 0.0, spitch = 0.0, sc = 0.0, ss = 0.0;
        for (const auto & w : out_window_) {
          sx += w.x;
          sy += w.y;
          sz += w.z;
          sroll += w.roll;
          spitch += w.pitch;
          sc += std::cos(w.yaw);
          ss += std::sin(w.yaw);
        }
        out.x = sx / n;
        out.y = sy / n;
        oz = sz / n;
        oroll = sroll / n;
        opitch = spitch / n;
        out.yaw = std::atan2(ss, sc);
      }
    }

    br_dt35_pointlio::msg::ChassisPose msg;
    msg.header.stamp = odom_->header.stamp;
    msg.header.frame_id = map_frame_id_;
    msg.x = static_cast<float>(out.x);
    msg.y = static_cast<float>(out.y);
    msg.z = static_cast<float>(oz);  // z 永远来自雷达
    msg.roll_deg = static_cast<float>(rad2deg(oroll));
    msg.pitch_deg = static_cast<float>(rad2deg(opitch));
    // yaw_deg 是 RPY 的 θ（底盘 x 轴方位角）；场地航向 ψ = yaw_deg + 90°
    msg.yaw_deg = static_cast<float>(rad2deg(wrapAngle(out.yaw - 0.5 * kPi)));
    odom_pub_->publish(msg);
    last_pub_x_ = out.x;
    last_pub_y_ = out.y;
    last_pub_z_ = oz;
    last_pub_roll_ = oroll;
    last_pub_pitch_ = opitch;
    last_pub_yaw_ = out.yaw;
    has_pub_ = true;

    if (publish_tf_) {
      geometry_msgs::msg::TransformStamped tf;
      tf.header = msg.header;
      tf.child_frame_id = base_frame_id_;
      tf.transform.translation.x = out.x;
      tf.transform.translation.y = out.y;
      tf.transform.translation.z = oz;
      tf.transform.rotation = quaternionFromHeading(out.yaw, oroll, opitch);
      tf_broadcaster_->sendTransform(tf);
    }
  }

  void publishStatus()
  {
    Pose2D raw;
    double z = 0.0;
    double roll = 0.0;
    double pitch = 0.0;
    if (!radarPose(raw, z, roll, pitch)) {
      return;
    }
    const Pose2D out = compose(C_, raw);

    br_dt35_pointlio::msg::CalibStatus msg;
    msg.header.stamp = this->now();
    msg.header.frame_id = map_frame_id_;
    msg.calibrated = calibrated_;
    msg.event_active = event_active_;
    msg.region = current_region_;
    msg.trigger = trigger_;

    const bool dt35_fresh = has_dt35_ && dt35_ &&
      (this->now() - dt35_stamp_).seconds() <= stale_timeout_;
    msg.dt35_valid = dt35_fresh && dt35_->valid;
    if (dt35_fresh) {
      msg.dt35_x = static_cast<float>(dt35_->x);
      msg.dt35_y = static_cast<float>(dt35_->y);
      msg.dt35_yaw_deg = static_cast<float>(dt35_->yaw_deg);
      msg.dt35_rms = static_cast<float>(dt35_->rms);
      msg.dt35_inliers = dt35_->inliers;
    }

    msg.before_x = static_cast<float>(has_pub_ ? last_pub_x_ : raw.x);
    msg.before_y = static_cast<float>(has_pub_ ? last_pub_y_ : raw.y);
    msg.before_z = static_cast<float>(has_pub_ ? last_pub_z_ : z);
    msg.before_roll_deg = static_cast<float>(rad2deg(has_pub_ ? last_pub_roll_ : roll));
    msg.before_pitch_deg = static_cast<float>(rad2deg(has_pub_ ? last_pub_pitch_ : pitch));
    msg.before_yaw_deg = static_cast<float>(rad2deg(has_pub_ ? last_pub_yaw_ : raw.yaw));

    msg.after_x = static_cast<float>(out.x);
    msg.after_y = static_cast<float>(out.y);
    msg.after_z = static_cast<float>(z);
    msg.after_roll_deg = static_cast<float>(rad2deg(roll));
    msg.after_pitch_deg = static_cast<float>(rad2deg(pitch));
    msg.after_yaw_deg = static_cast<float>(rad2deg(out.yaw));

    status_pub_->publish(msg);
  }

  void printStatus()
  {
    Pose2D raw;
    double z = 0.0;
    double roll = 0.0;
    double pitch = 0.0;
    if (!radarPose(raw, z, roll, pitch)) {
      return;
    }
    const Pose2D out = compose(C_, raw);

    const bool dt35_fresh = has_dt35_ && dt35_ &&
      (this->now() - dt35_stamp_).seconds() <= stale_timeout_;
    const bool dv = dt35_fresh && dt35_->valid;

    RCLCPP_INFO(
      this->get_logger(),
      "[CALIB] zone=%s valid=%d calibrated=%d trigger=%s | "
      "radar=(%.3f,%.3f,%.3f,%.1f,%.1f,%.1f) | out=(%.3f,%.3f,%.3f,%.1f,%.1f,%.1f) | "
      "dt35=(%.3f,%.3f,%.1f) rms=%.3f inl=%d",
      current_region_.empty() ? "-" : current_region_.c_str(), dv ? 1 : 0, calibrated_ ? 1 : 0,
      trigger_.empty() ? "-" : trigger_.c_str(),
      raw.x, raw.y, z, rad2deg(roll), rad2deg(pitch), rad2deg(raw.yaw),
      out.x, out.y, z, rad2deg(roll), rad2deg(pitch), rad2deg(out.yaw),
      dt35_fresh ? dt35_->x : 0.0, dt35_fresh ? dt35_->y : 0.0,
      dt35_fresh ? dt35_->yaw_deg : 0.0, dt35_fresh ? dt35_->rms : 0.0,
      dt35_fresh ? dt35_->inliers : 0);
  }

  // ---- 参数 ----
  std::string odom_topic_;
  std::string dt35_topic_;
  std::string output_topic_;
  std::string status_topic_;
  std::string reanchor_topic_;
  std::string map_frame_id_;
  std::string base_frame_id_;
  bool publish_tf_{true};
  double publish_rate_{50.0};
  double status_rate_{5.0};
  double print_rate_{2.0};
  double stale_timeout_{0.5};

  std::string team_color_;
  std::string field_config_path_;
  double initial_x_{0.0};
  double initial_y_{0.0};
  FieldConfig cfg_;
  std::vector<Region> regions_;

  int confirm_frames_{10};
  int start_confirm_frames_{20};
  double dt35_rate_hz_{100.0};
  double confirm_pos_std_{0.02};
  double confirm_yaw_std_{0.01};
  double max_override_xy_{1.5};
  double max_override_yaw_{0.524};
  double reanchor_timeout_{0.3};
  double reanchor_pos_tol_{0.05};
  double reanchor_yaw_tol_{0.035};
  double confirm_gap_timeout_{0.15};
  int speed_filter_window_{5};
  double speed_filtered_{0.0};
  std::deque<double> speed_window_;
  double fuse_gate_xy_{0.5};
  double fuse_gate_yaw_{0.175};
  double fuse_alpha_{0.3};
  double max_step_xy_{0.01};
  double max_step_yaw_{0.0035};
  double max_fuse_xy_{0.6};
  double max_fuse_yaw_{0.175};
  double override_gate_xy_{0.35};
  double override_gate_yaw_{0.0873};
  bool lio_feedback_enabled_{false};

  // ---- 状态 ----
  Pose2D C_{0.0, 0.0, 0.0};  // 纠偏变换：P_out = C ∘ P_raw
  bool calibrated_{false};
  bool event_active_{false};
  bool hard_latched_{false};
  std::string current_region_;
  std::string trigger_;
  std::string confirm_trigger_;
  std::deque<Pose2D> confirm_samples_;
  std::deque<Pose2D> fuse_samples_;
  std::string fuse_trigger_;

  nav_msgs::msg::Odometry::SharedPtr odom_;
  br_dt35_pointlio::msg::Dt35Pose::SharedPtr dt35_;
  bool dt35_yaw_fixed_{false};
  rclcpp::Time odom_stamp_{0, 0, RCL_ROS_TIME};
  rclcpp::Time dt35_stamp_{0, 0, RCL_ROS_TIME};
  rclcpp::Time last_eval_time_{0, 0, RCL_ROS_TIME};

  // 最近一次 evaluate() 拿到的雷达 z/roll/pitch（重锚指令要带上，只让 DT35 改 x,y,ψ）
  double cur_z_{0.0};
  double cur_roll_{0.0};
  double cur_pitch_{0.0};

  // 重锚等待状态
  bool reanchor_pending_{false};
  Pose2D reanchor_target_{};
  rclcpp::Time reanchor_deadline_{0, 0, RCL_ROS_TIME};

  // 对外输出滑动均值滤波窗口
  struct OutSample
  {
    double x{0.0};
    double y{0.0};
    double z{0.0};
    double roll{0.0};
    double pitch{0.0};
    double yaw{0.0};
  };
  std::deque<OutSample> out_window_;
  int output_filter_window_{5};

  // 上一帧真正发布出去的位姿，用于 CalibStatus 的 before_*（校准前看到的值）
  bool has_pub_{false};
  double last_pub_x_{0.0};
  double last_pub_y_{0.0};
  double last_pub_z_{0.0};
  double last_pub_roll_{0.0};
  double last_pub_pitch_{0.0};
  double last_pub_yaw_{0.0};
  bool has_odom_{false};
  bool has_dt35_{false};

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_sub_;
  rclcpp::Subscription<br_dt35_pointlio::msg::Dt35Pose>::SharedPtr dt35_sub_;
  rclcpp::Publisher<br_dt35_pointlio::msg::ChassisPose>::SharedPtr odom_pub_;
  rclcpp::Publisher<br_dt35_pointlio::msg::CalibStatus>::SharedPtr status_pub_;
  rclcpp::Publisher<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr reanchor_pub_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::TimerBase::SharedPtr status_timer_;
  rclcpp::TimerBase::SharedPtr print_timer_;
};

}  // namespace br_dt35_pointlio

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  try {
    rclcpp::spin(std::make_shared<br_dt35_pointlio::LaserCtrl>());
  } catch (const std::exception & e) {
    RCLCPP_ERROR(rclcpp::get_logger("laser_ctrl"), "启动失败: %s", e.what());
    rclcpp::shutdown();
    return 1;
  }
  rclcpp::shutdown();
  return 0;
}
