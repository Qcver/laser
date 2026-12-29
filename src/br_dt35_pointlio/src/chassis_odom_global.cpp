// chassis_odom_global.cpp
//
// 作用：把 Point-LIO 的 /aft_mapped_to_init（body/IMU 在 camera_init 中的位姿）
//       换算成“底盘中心在场地系（map）中的位姿”，并输出速度、TF。
//
//   lio_naver/global_chassis_odom 的 map 坐标系是沿用 Point-LIO 世界系的，
//   本功能包要求 map 就是场地系：
//       原点 = 场地中心
//       +x = 向上（场地北侧）
//       +y = 向左（场地西侧）
//       +z = 向上
//       左上角 = (5.5, 5.5, 0)，场地 11 m x 11 m
//   两者的区别不是“旋转一下 map 系”能糊过去的：开机位姿、航向定义、后续 DT35
//   解算与纠偏都按场地系写死，所以这里重新实现，参数也改成场地语义。
//
// 坐标系：
//   body  B：x 前 / y 左 / z 上（Point-LIO 输出）
//   chassis C：x 右 / y 前 / z 上（base_link）
//   场地  map：x 上（北）/ y 左（西）/ z 上
//   航向 ψ：0° = 车头（底盘 +y）朝场地 +x，逆时针为正；
//           底盘 x 轴的方位角 θ = ψ - 90°，也就是输出的 RPY yaw。
//
// 变换链：
//   R_BC = Rz(-90°) * RPY(mount_*)      轴系重映射 + 安装修正
//   t_BC = -R_BC * d_C + trim           d_C = 雷达中心在底盘系中的坐标
//   T_WC = T_WB * T_BC                  底盘中心在 camera_init 中的位姿
//   anchor = T_WC(t0)^-1                开机锚定（anchor_samples 次平均）
//   T_out = R * A * anchor * T_WC       A = (RPY(roll0, pitch0, ψ0-90°), (x0,y0,z0))
//
// 重锚（R）：
//   开机时 launch 里的 initial_x/initial_y/initial_yaw_deg 只是“猜”的位姿，
//   不准的话整场坐标都跟着偏，且偏差不会随运动消失。DT35 在启动区/重试区解出
//   真实位姿后，由 laser_ctrl 发 /tr/reanchor（PoseWithCovarianceStamped，map 系）
//   到本节点，本节点把当时的输出钳到该位姿：
//       R = T_target * T_out(t)^-1
//   之后所有输出都变成 T_out = R * A * anchor * T_WC，等价于“把 initial_x/y/yaw
//   换成了 DT35 的实测值”。因为改的是本节点自己的变换链，下游拿到的
//   /radar/chassis_odom_raw 本身就是准的，离开校准区也不会回退。
//
// 输出：
//   /radar/chassis_odom_raw  nav_msgs/Odometry（frame_id=map, child_frame_id=base_link）
//   静态 TF map -> camera_init（把 Point-LIO 的树接到 map 下，重锚后重发）
//   动态 TF map -> base_link 默认关闭：最终位姿由 laser_ctrl 统一发布，避免多父系。

#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <geometry_msgs/msg/pose_with_covariance_stamped.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/LinearMath/Matrix3x3.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/LinearMath/Transform.h>
#include <tf2/LinearMath/Vector3.h>
#include <tf2_ros/static_transform_broadcaster.h>
#include <tf2_ros/transform_broadcaster.h>

#include <array>
#include <cmath>
#include <memory>
#include <string>
#include <vector>

namespace
{
double deg2rad(double d)
{
  return d * M_PI / 180.0;
}

double rad2deg(double r)
{
  return r * 180.0 / M_PI;
}

// 把角度归一到 [-pi, pi)
double wrapAngle(double a)
{
  return std::remainder(a, 2.0 * M_PI);
}
}  

class ChassisOdomGlobal : public rclcpp::Node
{
public:
  ChassisOdomGlobal() : Node("chassis_odom_global")
  {
    // ---------------- 话题 / 坐标系 ----------------
    input_odom_topic_ = this->declare_parameter<std::string>("input_odom_topic", "/aft_mapped_to_init");
    // 纯雷达（仅开机锚定、未经 DT35 纠偏）的位姿。对外统一的位姿是
    // /global/chassis_odom，由 laser_ctrl 发布（已在雷达基础上纠偏）。
    output_odom_topic_ = this->declare_parameter<std::string>(
      "output_odom_topic", "/radar/chassis_odom_raw");
    map_frame_id_ = this->declare_parameter<std::string>("map_frame_id", "map");
    base_frame_id_ = this->declare_parameter<std::string>("base_frame_id", "base_link");
    camera_init_frame_id_ = this->declare_parameter<std::string>("camera_init_frame_id", "camera_init");
    publish_rate_ = this->declare_parameter<double>("publish_rate", 50.0);

    // ---------------- 开机时底盘中心在场地系中的位姿 ----------------
    initial_x_ = this->declare_parameter<double>("initial_x", 0.0);
    initial_y_ = this->declare_parameter<double>("initial_y", 0.0);
    initial_z_ = this->declare_parameter<double>("initial_z", 0.0);
    initial_roll_deg_ = this->declare_parameter<double>("initial_roll_deg", 0.0);
    initial_pitch_deg_ = this->declare_parameter<double>("initial_pitch_deg", 0.0);
    initial_yaw_deg_ = this->declare_parameter<double>("initial_yaw_deg", 0.0);  // 场地航向 ψ

    // ---------------- 雷达安装外参（与 lio_naver 标定值一致）----------------
    mount_roll_deg_ = this->declare_parameter<double>("mount_roll_deg", 0.0);
    mount_pitch_deg_ = this->declare_parameter<double>("mount_pitch_deg", 0.0);
    mount_yaw_deg_ = this->declare_parameter<double>("mount_yaw_deg", 90.0);
    lidar_x_ = this->declare_parameter<double>("lidar_x", 0.138);
    lidar_y_ = this->declare_parameter<double>("lidar_y", 0.277);
    lidar_z_ = this->declare_parameter<double>("lidar_z", 0.047);
    trim_x_ = this->declare_parameter<double>("trim_x", 0.0);
    trim_y_ = this->declare_parameter<double>("trim_y", 0.0);
    trim_z_ = this->declare_parameter<double>("trim_z", 0.0);

    // ---------------- 其它 ----------------
    reanchor_topic_ = this->declare_parameter<std::string>("reanchor_topic", "/tr/reanchor");

    // ---------------- DT35 反馈链路 ----------------
    // /dt35/pose_map（map 系底盘位姿）-> 转成 camera_init 系 body 位姿 -> /dt35/pose_for_lio
    dt35_map_pose_topic_ = this->declare_parameter<std::string>(
      "dt35_map_pose_topic", "/dt35/pose_map");
    dt35_feedback_topic_ = this->declare_parameter<std::string>(
      "dt35_feedback_topic", "/dt35/pose_for_lio");
    enable_dt35_feedback_ = this->declare_parameter<bool>("enable_dt35_feedback", true);
    anchor_on_start_ = this->declare_parameter<bool>("anchor_on_start", true);
    anchor_samples_ = this->declare_parameter<int>("anchor_samples", 10);
    publish_tf_ = this->declare_parameter<bool>("publish_tf", false);
    publish_map_to_camera_init_tf_ = this->declare_parameter<bool>("publish_map_to_camera_init_tf", true);
    convert_twist_ = this->declare_parameter<bool>("convert_twist", true);
    compensate_lever_arm_ = this->declare_parameter<bool>("compensate_lever_arm", true);
    copy_covariance_ = this->declare_parameter<bool>("copy_covariance", true);

    if (publish_rate_ <= 0.0) {
      publish_rate_ = 50.0;
    }
    if (anchor_samples_ < 1) {
      anchor_samples_ = 1;
    }

    // ---------------- 轴系重映射 + 安装姿态 ----------------
    // body: x 前 / y 左 / z 上 ；chassis: x 右 / y 前 / z 上
    // (f, l, u) -> (-l, f, u) 即 R_{B<-C} = Rz(-90°)
    tf2::Quaternion q_axis;
    q_axis.setRPY(0.0, 0.0, -M_PI_2);

    tf2::Quaternion q_mount;
    q_mount.setRPY(deg2rad(mount_roll_deg_), deg2rad(mount_pitch_deg_), deg2rad(mount_yaw_deg_));

    tf2::Quaternion q_BC = q_axis * q_mount;
    q_BC.normalize();

    // t_BC = -R_BC * d_C + trim
    const tf2::Vector3 d_C(lidar_x_, lidar_y_, lidar_z_);
    const tf2::Vector3 t_BC = -tf2::quatRotate(q_BC, d_C) +
      tf2::Vector3(trim_x_, trim_y_, trim_z_);
    T_BC_ = tf2::Transform(q_BC, t_BC);
    q_CB_ = q_BC.inverse();

    // ---------------- 全局偏置 A ----------------
    // 开机瞬间底盘中心 = (initial_x, initial_y, initial_z)，
    // 底盘 RPY = (initial_roll, initial_pitch, ψ0 - 90°)
    const double theta0_deg = initial_yaw_deg_ - 90.0;
    tf2::Quaternion q_A;
    q_A.setRPY(deg2rad(initial_roll_deg_), deg2rad(initial_pitch_deg_), deg2rad(theta0_deg));
    q_A.normalize();
    A_ = tf2::Transform(q_A, tf2::Vector3(initial_x_, initial_y_, initial_z_));

    // tf2::Transform 的默认构造不初始化（No initialization constructor），
    // 这几个成员必须在用之前显式置单位阵
    R_.setIdentity();
    T_WC_.setIdentity();
    anchor_.setIdentity();

    // ---------------- 订阅 / 发布 ----------------
    auto qos = rclcpp::QoS(rclcpp::KeepLast(50));
    sub_ = this->create_subscription<nav_msgs::msg::Odometry>(
      input_odom_topic_, qos,
      std::bind(&ChassisOdomGlobal::odomCallback, this, std::placeholders::_1));
    reanchor_sub_ = this->create_subscription<geometry_msgs::msg::PoseWithCovarianceStamped>(
      reanchor_topic_, rclcpp::QoS(rclcpp::KeepLast(10)),
      std::bind(&ChassisOdomGlobal::reanchorCallback, this, std::placeholders::_1));
    pub_ = this->create_publisher<nav_msgs::msg::Odometry>(output_odom_topic_, 50);
    dt35_map_sub_ = this->create_subscription<geometry_msgs::msg::PoseWithCovarianceStamped>(
      dt35_map_pose_topic_, rclcpp::QoS(rclcpp::KeepLast(20)),
      std::bind(&ChassisOdomGlobal::dt35MapPoseCallback, this, std::placeholders::_1));
    dt35_feedback_pub_ = this->create_publisher<geometry_msgs::msg::PoseWithCovarianceStamped>(
      dt35_feedback_topic_, 20);
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(*this);
    static_tf_broadcaster_ = std::make_unique<tf2_ros::StaticTransformBroadcaster>(*this);

    timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(1.0 / publish_rate_)),
      std::bind(&ChassisOdomGlobal::publishOutput, this));

    if (!anchor_on_start_) {
      anchor_ = tf2::Transform::getIdentity();
      anchored_ = true;
    }

    RCLCPP_INFO(
      this->get_logger(), "chassis_odom_global: [%s] -> [%s] (%s -> %s)",
      input_odom_topic_.c_str(), output_odom_topic_.c_str(),
      map_frame_id_.c_str(), base_frame_id_.c_str());
    RCLCPP_INFO(
      this->get_logger(),
      "  场地系：原点=场地中心，+x 向上（北），+y 向左（西），+z 向上；航向 ψ=0° 表示车头朝 +x");
    RCLCPP_INFO(
      this->get_logger(),
      "  开机位姿：底盘中心=(%.3f, %.3f, %.3f) m, 航向 ψ=%.2f deg（对应 RPY yaw=%.2f deg）, roll=%.2f pitch=%.2f deg",
      initial_x_, initial_y_, initial_z_, initial_yaw_deg_, theta0_deg,
      initial_roll_deg_, initial_pitch_deg_);
    RCLCPP_INFO(
      this->get_logger(),
      "  安装：mount rpy=(%.2f, %.2f, %.2f) deg, 雷达在底盘=(%.3f, %.3f, %.3f) m, |t_BC|=%.3f m",
      mount_roll_deg_, mount_pitch_deg_, mount_yaw_deg_,
      lidar_x_, lidar_y_, lidar_z_, t_BC.length());
    RCLCPP_INFO(
      this->get_logger(), "  anchor_on_start=%s, samples=%d, publish_tf=%s, 重锚话题=[%s]",
      anchor_on_start_ ? "true" : "false", anchor_samples_, publish_tf_ ? "true" : "false",
      reanchor_topic_.c_str());
  }

private:
  void odomCallback(const nav_msgs::msg::Odometry::SharedPtr msg)
  {
    const auto & p = msg->pose.pose.position;
    const auto & q = msg->pose.pose.orientation;

    tf2::Quaternion q_WB(q.x, q.y, q.z, q.w);
    if (q_WB.length2() < 1e-12) {
      q_WB = tf2::Quaternion::getIdentity();
    }
    q_WB.normalize();

    const tf2::Transform T_WB(q_WB, tf2::Vector3(p.x, p.y, p.z));
    T_WC_ = T_WB * T_BC_;

    if (anchor_on_start_ && !anchored_) {
      accumulateAnchorSample(T_WC_);
      return;
    }

    output_ = R_ * A_ * anchor_ * T_WC_;

    if (convert_twist_) {
      // Point-LIO 的 twist.linear 是 **世界系（camera_init）** 下 body 原点的速度，
      // twist.angular 是 body 系角速度。线速度不需要再乘 R_WB，直接补杠杆臂后转到 map。
      const auto & lin = msg->twist.twist.linear;
      const auto & ang = msg->twist.twist.angular;
      const tf2::Vector3 omega_B(ang.x, ang.y, ang.z);
      tf2::Vector3 v_center_W(lin.x, lin.y, lin.z);

      if (compensate_lever_arm_) {
        const tf2::Vector3 r_arm_W = tf2::quatRotate(q_WB, T_BC_.getOrigin());
        const tf2::Vector3 omega_W = tf2::quatRotate(q_WB, omega_B);
        v_center_W = v_center_W + omega_W.cross(r_arm_W);
      }

      const tf2::Vector3 v_map = tf2::quatRotate((R_ * A_ * anchor_).getRotation(), v_center_W);
      const tf2::Vector3 w_C = tf2::quatRotate(q_CB_, omega_B);
      out_twist_.linear.x = v_map.x();
      out_twist_.linear.y = v_map.y();
      out_twist_.linear.z = v_map.z();
      out_twist_.angular.x = w_C.x();
      out_twist_.angular.y = w_C.y();
      out_twist_.angular.z = w_C.z();
    } else {
      out_twist_ = msg->twist.twist;
    }

    stamp_ = msg->header.stamp;
    if (copy_covariance_) {
      out_pose_cov_ = msg->pose.covariance;
      out_twist_cov_ = msg->twist.covariance;
    }
    has_output_ = true;
  }

  // 重锚：把“当前输出”钳到指定位姿，等价于用 DT35 的实测值覆盖
  // initial_x/initial_y/initial_yaw_deg。之后所有输出都在这个新初值上累加。
  void reanchorCallback(const geometry_msgs::msg::PoseWithCovarianceStamped::SharedPtr msg)
  {
    if (!has_output_) {
      RCLCPP_WARN(this->get_logger(), "收到重锚指令，但还没有雷达位姿，忽略");
      return;
    }

    const auto & p = msg->pose.pose.position;
    const auto & q_in = msg->pose.pose.orientation;
    tf2::Quaternion q(q_in.x, q_in.y, q_in.z, q_in.w);
    if (q.length2() < 1e-9) {
      RCLCPP_ERROR(this->get_logger(), "重锚指令里的四元数为 0，忽略");
      return;
    }
    q.normalize();

    const tf2::Transform T_target(q, tf2::Vector3(p.x, p.y, p.z));
    // 注意：基准必须是“未重锚”的 A*anchor*T_WC，不能是已经带过 R_ 的输出，
    // 否则第二次重锚会把上一次的修正抵消掉（重试时位姿会跳回 A）。
    const tf2::Transform base = A_ * anchor_ * T_WC_;
    R_ = T_target * base.inverse();
    // 立即生效：紧接着发布出去的就是目标位姿，不用等下一帧雷达数据
    output_ = T_target;

    double roll = 0.0;
    double pitch = 0.0;
    double yaw = 0.0;
    tf2::Matrix3x3(q).getRPY(roll, pitch, yaw);
    const double psi = wrapAngle(yaw + M_PI_2);

    RCLCPP_INFO(
      this->get_logger(),
      "重锚：输出钳到 pos=(%.3f, %.3f, %.3f) m, ψ=%.2f deg"
      "（等效 initial_x=%.3f, initial_y=%.3f, initial_yaw=%.2f）",
      p.x, p.y, p.z, rad2deg(psi), p.x, p.y, rad2deg(psi));

    // map->camera_init 跟着变，下一拍重发
    static_tf_sent_ = false;
  }

  // DT35 反馈：map 系底盘位姿 -> camera_init 系 body 位姿
  // T_map_chassis = T_map_cam * T_cam_body * T_BC
  // => T_cam_body = T_map_cam^-1 * T_map_chassis * T_BC^-1
  void dt35MapPoseCallback(const geometry_msgs::msg::PoseWithCovarianceStamped::SharedPtr msg)
  {
    if (!enable_dt35_feedback_) {
      return;
    }
    if (!anchored_) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "收到 DT35 反馈位姿，但尚未完成锚定，丢弃");
      return;
    }

    const auto & p = msg->pose.pose.position;
    const auto & q_in = msg->pose.pose.orientation;
    tf2::Quaternion q_map_c(q_in.x, q_in.y, q_in.z, q_in.w);
    if (q_map_c.length2() < 1e-12) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "DT35 反馈位姿四元数非法，丢弃");
      return;
    }
    q_map_c.normalize();

    const tf2::Transform T_map_chassis(q_map_c, tf2::Vector3(p.x, p.y, p.z));
    const tf2::Transform T_map_cam = R_ * A_ * anchor_;
    tf2::Transform T_cam_body = T_map_cam.inverse() * T_map_chassis * T_BC_.inverse();
    T_cam_body.getRotation().normalize();

    // 位置 2x2 协方差从 map 系转到 camera_init 系：Cov_cam = R2^T * Cov_map * R2
    const tf2::Matrix3x3 R_map_cam(T_map_cam.getRotation());
    const tf2::Vector3 row0 = R_map_cam.getRow(0);
    const tf2::Vector3 row1 = R_map_cam.getRow(1);
    const double r00 = row0.x(), r01 = row0.y();
    const double r10 = row1.x(), r11 = row1.y();
    const auto & c = msg->pose.covariance;
    const double c00 = c[0], c01 = c[1], c10 = c[6], c11 = c[7];
    const double t00 = c00 * r00 + c01 * r10;
    const double t01 = c00 * r01 + c01 * r11;
    const double t10 = c10 * r00 + c11 * r10;
    const double t11 = c10 * r01 + c11 * r11;
    const double o00 = r00 * t00 + r10 * t10;
    const double o01 = r00 * t01 + r10 * t11;
    const double o10 = r01 * t00 + r11 * t10;
    const double o11 = r01 * t01 + r11 * t11;
    // 两系只差固定旋转，航向误差方差保持不变
    const double var_yaw = c[35];

    const tf2::Vector3 & o = T_cam_body.getOrigin();
    const tf2::Quaternion & q = T_cam_body.getRotation();

    geometry_msgs::msg::PoseWithCovarianceStamped out;
    out.header.stamp = msg->header.stamp;
    out.header.frame_id = camera_init_frame_id_;
    out.pose.pose.position.x = o.x();
    out.pose.pose.position.y = o.y();
    out.pose.pose.position.z = o.z();
    out.pose.pose.orientation.x = q.x();
    out.pose.pose.orientation.y = q.y();
    out.pose.pose.orientation.z = q.z();
    out.pose.pose.orientation.w = q.w();
    out.pose.covariance.fill(0.0);
    out.pose.covariance[0] = o00;
    out.pose.covariance[1] = o01;
    out.pose.covariance[6] = o10;
    out.pose.covariance[7] = o11;
    out.pose.covariance[35] = var_yaw;
    dt35_feedback_pub_->publish(out);
  }

  void accumulateAnchorSample(const tf2::Transform & T_WC)
  {
    anchor_pos_sum_ += T_WC.getOrigin();

    tf2::Quaternion qq = T_WC.getRotation();
    if (!anchor_quats_.empty() && anchor_quats_.front().dot(qq) < 0.0) {
      qq = tf2::Quaternion(-qq.x(), -qq.y(), -qq.z(), -qq.w());
    }
    anchor_quats_.push_back(qq);

    if (static_cast<int>(anchor_quats_.size()) >= anchor_samples_) {
      finalizeAnchor();
    }
  }

  void finalizeAnchor()
  {
    const double n = static_cast<double>(anchor_quats_.size());
    const tf2::Vector3 pos = anchor_pos_sum_ * (1.0 / n);

    tf2::Quaternion q_sum(0.0, 0.0, 0.0, 0.0);
    for (const auto & qq : anchor_quats_) {
      q_sum += qq;
    }
    q_sum.normalize();

    anchor_ = tf2::Transform(q_sum, pos).inverse();
    anchored_ = true;

    RCLCPP_INFO(
      this->get_logger(),
      "已锚定：底盘中心当时在 camera_init 中 pos=(%.3f, %.3f, %.3f) -> 输出起点 (%.3f, %.3f, %.3f)",
      pos.x(), pos.y(), pos.z(), initial_x_, initial_y_, initial_z_);
  }

  void publishOutput()
  {
    if (!has_output_) {
      RCLCPP_WARN_THROTTLE(
        this->get_logger(), *this->get_clock(), 2000,
        "等待 %s ...", input_odom_topic_.c_str());
      return;
    }

    const tf2::Vector3 & o = output_.getOrigin();
    const tf2::Quaternion & r = output_.getRotation();

    nav_msgs::msg::Odometry out;
    out.header.stamp = stamp_;
    out.header.frame_id = map_frame_id_;
    out.child_frame_id = base_frame_id_;
    out.pose.pose.position.x = o.x();
    out.pose.pose.position.y = o.y();
    out.pose.pose.position.z = o.z();
    out.pose.pose.orientation.x = r.x();
    out.pose.pose.orientation.y = r.y();
    out.pose.pose.orientation.z = r.z();
    out.pose.pose.orientation.w = r.w();
    out.twist.twist = out_twist_;
    if (copy_covariance_) {
      out.pose.covariance = out_pose_cov_;
      out.twist.covariance = out_twist_cov_;
    }
    pub_->publish(out);

    if (publish_tf_) {
      geometry_msgs::msg::TransformStamped tf;
      tf.header.stamp = stamp_;
      tf.header.frame_id = map_frame_id_;
      tf.child_frame_id = base_frame_id_;
      tf.transform.translation.x = o.x();
      tf.transform.translation.y = o.y();
      tf.transform.translation.z = o.z();
      tf.transform.rotation.x = r.x();
      tf.transform.rotation.y = r.y();
      tf.transform.rotation.z = r.z();
      tf.transform.rotation.w = r.w();
      tf_broadcaster_->sendTransform(tf);
    }

    publishStaticTransform();
  }

  void publishStaticTransform()
  {
    if (static_tf_sent_ || !anchored_ || !publish_map_to_camera_init_tf_) {
      return;
    }
    // T_map_camera_init = R * A * anchor
    const tf2::Transform T = R_ * A_ * anchor_;
    const tf2::Vector3 & t = T.getOrigin();
    const tf2::Quaternion & q = T.getRotation();

    geometry_msgs::msg::TransformStamped tf;
    tf.header.stamp = this->now();
    tf.header.frame_id = map_frame_id_;
    tf.child_frame_id = camera_init_frame_id_;
    tf.transform.translation.x = t.x();
    tf.transform.translation.y = t.y();
    tf.transform.translation.z = t.z();
    tf.transform.rotation.x = q.x();
    tf.transform.rotation.y = q.y();
    tf.transform.rotation.z = q.z();
    tf.transform.rotation.w = q.w();
    static_tf_broadcaster_->sendTransform(tf);

    static_tf_sent_ = true;
    RCLCPP_INFO(
      this->get_logger(), "静态 TF: %s -> %s 已发布",
      map_frame_id_.c_str(), camera_init_frame_id_.c_str());
  }

  // ---- 参数 ----
  std::string input_odom_topic_;
  std::string output_odom_topic_;
  std::string reanchor_topic_;
  std::string dt35_map_pose_topic_;
  std::string dt35_feedback_topic_;
  bool enable_dt35_feedback_{true};
  std::string map_frame_id_;
  std::string base_frame_id_;
  std::string camera_init_frame_id_;
  double publish_rate_;
  double initial_x_;
  double initial_y_;
  double initial_z_;
  double initial_roll_deg_;
  double initial_pitch_deg_;
  double initial_yaw_deg_;
  double mount_roll_deg_;
  double mount_pitch_deg_;
  double mount_yaw_deg_;
  double lidar_x_;
  double lidar_y_;
  double lidar_z_;
  double trim_x_;
  double trim_y_;
  double trim_z_;
  bool anchor_on_start_;
  int anchor_samples_;
  bool publish_tf_;
  bool publish_map_to_camera_init_tf_;
  bool convert_twist_;
  bool compensate_lever_arm_;
  bool copy_covariance_;

  // ---- 变换 ----
  tf2::Transform T_BC_;
  tf2::Quaternion q_CB_;
  tf2::Transform A_;
  tf2::Transform anchor_;
  tf2::Transform R_;        // 重锚：T_out = R * A * anchor * T_WC
  tf2::Transform T_WC_;     // 最近一帧底盘中心在 camera_init 中的位姿
  bool anchored_{false};

  // ---- 锚定累加 ----
  tf2::Vector3 anchor_pos_sum_{0.0, 0.0, 0.0};
  std::vector<tf2::Quaternion> anchor_quats_;

  // ---- 输出 ----
  tf2::Transform output_;
  geometry_msgs::msg::Twist out_twist_;
  std::array<double, 36> out_pose_cov_{};
  std::array<double, 36> out_twist_cov_{};
  rclcpp::Time stamp_{0, 0, RCL_ROS_TIME};
  bool has_output_{false};
  bool static_tf_sent_{false};

  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr reanchor_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr dt35_map_sub_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr pub_;
  rclcpp::Publisher<geometry_msgs::msg::PoseWithCovarianceStamped>::SharedPtr dt35_feedback_pub_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  std::unique_ptr<tf2_ros::StaticTransformBroadcaster> static_tf_broadcaster_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ChassisOdomGlobal>());
  rclcpp::shutdown();
  return 0;
}
