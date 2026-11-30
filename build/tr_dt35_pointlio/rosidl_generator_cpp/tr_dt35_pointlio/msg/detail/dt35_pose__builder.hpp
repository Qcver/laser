// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__BUILDER_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "tr_dt35_pointlio/msg/detail/dt35_pose__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace tr_dt35_pointlio
{

namespace msg
{

namespace builder
{

class Init_Dt35Pose_region
{
public:
  explicit Init_Dt35Pose_region(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  ::tr_dt35_pointlio::msg::Dt35Pose region(::tr_dt35_pointlio::msg::Dt35Pose::_region_type arg)
  {
    msg_.region = std::move(arg);
    return std::move(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_lambda_min
{
public:
  explicit Init_Dt35Pose_lambda_min(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_region lambda_min(::tr_dt35_pointlio::msg::Dt35Pose::_lambda_min_type arg)
  {
    msg_.lambda_min = std::move(arg);
    return Init_Dt35Pose_region(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_inliers
{
public:
  explicit Init_Dt35Pose_inliers(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_lambda_min inliers(::tr_dt35_pointlio::msg::Dt35Pose::_inliers_type arg)
  {
    msg_.inliers = std::move(arg);
    return Init_Dt35Pose_lambda_min(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_rms
{
public:
  explicit Init_Dt35Pose_rms(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_inliers rms(::tr_dt35_pointlio::msg::Dt35Pose::_rms_type arg)
  {
    msg_.rms = std::move(arg);
    return Init_Dt35Pose_inliers(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_yaw_deg
{
public:
  explicit Init_Dt35Pose_yaw_deg(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_rms yaw_deg(::tr_dt35_pointlio::msg::Dt35Pose::_yaw_deg_type arg)
  {
    msg_.yaw_deg = std::move(arg);
    return Init_Dt35Pose_rms(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_y
{
public:
  explicit Init_Dt35Pose_y(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_yaw_deg y(::tr_dt35_pointlio::msg::Dt35Pose::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_Dt35Pose_yaw_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_x
{
public:
  explicit Init_Dt35Pose_x(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_y x(::tr_dt35_pointlio::msg::Dt35Pose::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_Dt35Pose_y(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_yaw_fixed
{
public:
  explicit Init_Dt35Pose_yaw_fixed(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_x yaw_fixed(::tr_dt35_pointlio::msg::Dt35Pose::_yaw_fixed_type arg)
  {
    msg_.yaw_fixed = std::move(arg);
    return Init_Dt35Pose_x(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_reason
{
public:
  explicit Init_Dt35Pose_reason(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_yaw_fixed reason(::tr_dt35_pointlio::msg::Dt35Pose::_reason_type arg)
  {
    msg_.reason = std::move(arg);
    return Init_Dt35Pose_yaw_fixed(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_valid
{
public:
  explicit Init_Dt35Pose_valid(::tr_dt35_pointlio::msg::Dt35Pose & msg)
  : msg_(msg)
  {}
  Init_Dt35Pose_reason valid(::tr_dt35_pointlio::msg::Dt35Pose::_valid_type arg)
  {
    msg_.valid = std::move(arg);
    return Init_Dt35Pose_reason(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

class Init_Dt35Pose_header
{
public:
  Init_Dt35Pose_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Dt35Pose_valid header(::tr_dt35_pointlio::msg::Dt35Pose::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_Dt35Pose_valid(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::Dt35Pose msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::tr_dt35_pointlio::msg::Dt35Pose>()
{
  return tr_dt35_pointlio::msg::builder::Init_Dt35Pose_header();
}

}  // namespace tr_dt35_pointlio

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__BUILDER_HPP_
