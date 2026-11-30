// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__BUILDER_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "tr_dt35_pointlio/msg/detail/calib_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace tr_dt35_pointlio
{

namespace msg
{

namespace builder
{

class Init_CalibStatus_offset_yaw_deg
{
public:
  explicit Init_CalibStatus_offset_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  ::tr_dt35_pointlio::msg::CalibStatus offset_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus::_offset_yaw_deg_type arg)
  {
    msg_.offset_yaw_deg = std::move(arg);
    return std::move(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_offset_y
{
public:
  explicit Init_CalibStatus_offset_y(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_offset_yaw_deg offset_y(::tr_dt35_pointlio::msg::CalibStatus::_offset_y_type arg)
  {
    msg_.offset_y = std::move(arg);
    return Init_CalibStatus_offset_yaw_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_offset_x
{
public:
  explicit Init_CalibStatus_offset_x(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_offset_y offset_x(::tr_dt35_pointlio::msg::CalibStatus::_offset_x_type arg)
  {
    msg_.offset_x = std::move(arg);
    return Init_CalibStatus_offset_y(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_yaw_deg
{
public:
  explicit Init_CalibStatus_after_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_offset_x after_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus::_after_yaw_deg_type arg)
  {
    msg_.after_yaw_deg = std::move(arg);
    return Init_CalibStatus_offset_x(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_pitch_deg
{
public:
  explicit Init_CalibStatus_after_pitch_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_yaw_deg after_pitch_deg(::tr_dt35_pointlio::msg::CalibStatus::_after_pitch_deg_type arg)
  {
    msg_.after_pitch_deg = std::move(arg);
    return Init_CalibStatus_after_yaw_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_roll_deg
{
public:
  explicit Init_CalibStatus_after_roll_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_pitch_deg after_roll_deg(::tr_dt35_pointlio::msg::CalibStatus::_after_roll_deg_type arg)
  {
    msg_.after_roll_deg = std::move(arg);
    return Init_CalibStatus_after_pitch_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_z
{
public:
  explicit Init_CalibStatus_after_z(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_roll_deg after_z(::tr_dt35_pointlio::msg::CalibStatus::_after_z_type arg)
  {
    msg_.after_z = std::move(arg);
    return Init_CalibStatus_after_roll_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_y
{
public:
  explicit Init_CalibStatus_after_y(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_z after_y(::tr_dt35_pointlio::msg::CalibStatus::_after_y_type arg)
  {
    msg_.after_y = std::move(arg);
    return Init_CalibStatus_after_z(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_after_x
{
public:
  explicit Init_CalibStatus_after_x(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_y after_x(::tr_dt35_pointlio::msg::CalibStatus::_after_x_type arg)
  {
    msg_.after_x = std::move(arg);
    return Init_CalibStatus_after_y(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_yaw_deg
{
public:
  explicit Init_CalibStatus_before_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_after_x before_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus::_before_yaw_deg_type arg)
  {
    msg_.before_yaw_deg = std::move(arg);
    return Init_CalibStatus_after_x(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_pitch_deg
{
public:
  explicit Init_CalibStatus_before_pitch_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_yaw_deg before_pitch_deg(::tr_dt35_pointlio::msg::CalibStatus::_before_pitch_deg_type arg)
  {
    msg_.before_pitch_deg = std::move(arg);
    return Init_CalibStatus_before_yaw_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_roll_deg
{
public:
  explicit Init_CalibStatus_before_roll_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_pitch_deg before_roll_deg(::tr_dt35_pointlio::msg::CalibStatus::_before_roll_deg_type arg)
  {
    msg_.before_roll_deg = std::move(arg);
    return Init_CalibStatus_before_pitch_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_z
{
public:
  explicit Init_CalibStatus_before_z(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_roll_deg before_z(::tr_dt35_pointlio::msg::CalibStatus::_before_z_type arg)
  {
    msg_.before_z = std::move(arg);
    return Init_CalibStatus_before_roll_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_y
{
public:
  explicit Init_CalibStatus_before_y(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_z before_y(::tr_dt35_pointlio::msg::CalibStatus::_before_y_type arg)
  {
    msg_.before_y = std::move(arg);
    return Init_CalibStatus_before_z(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_before_x
{
public:
  explicit Init_CalibStatus_before_x(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_y before_x(::tr_dt35_pointlio::msg::CalibStatus::_before_x_type arg)
  {
    msg_.before_x = std::move(arg);
    return Init_CalibStatus_before_y(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_inliers
{
public:
  explicit Init_CalibStatus_dt35_inliers(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_before_x dt35_inliers(::tr_dt35_pointlio::msg::CalibStatus::_dt35_inliers_type arg)
  {
    msg_.dt35_inliers = std::move(arg);
    return Init_CalibStatus_before_x(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_rms
{
public:
  explicit Init_CalibStatus_dt35_rms(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_inliers dt35_rms(::tr_dt35_pointlio::msg::CalibStatus::_dt35_rms_type arg)
  {
    msg_.dt35_rms = std::move(arg);
    return Init_CalibStatus_dt35_inliers(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_yaw_deg
{
public:
  explicit Init_CalibStatus_dt35_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_rms dt35_yaw_deg(::tr_dt35_pointlio::msg::CalibStatus::_dt35_yaw_deg_type arg)
  {
    msg_.dt35_yaw_deg = std::move(arg);
    return Init_CalibStatus_dt35_rms(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_y
{
public:
  explicit Init_CalibStatus_dt35_y(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_yaw_deg dt35_y(::tr_dt35_pointlio::msg::CalibStatus::_dt35_y_type arg)
  {
    msg_.dt35_y = std::move(arg);
    return Init_CalibStatus_dt35_yaw_deg(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_x
{
public:
  explicit Init_CalibStatus_dt35_x(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_y dt35_x(::tr_dt35_pointlio::msg::CalibStatus::_dt35_x_type arg)
  {
    msg_.dt35_x = std::move(arg);
    return Init_CalibStatus_dt35_y(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_dt35_valid
{
public:
  explicit Init_CalibStatus_dt35_valid(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_x dt35_valid(::tr_dt35_pointlio::msg::CalibStatus::_dt35_valid_type arg)
  {
    msg_.dt35_valid = std::move(arg);
    return Init_CalibStatus_dt35_x(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_trigger
{
public:
  explicit Init_CalibStatus_trigger(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_dt35_valid trigger(::tr_dt35_pointlio::msg::CalibStatus::_trigger_type arg)
  {
    msg_.trigger = std::move(arg);
    return Init_CalibStatus_dt35_valid(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_region
{
public:
  explicit Init_CalibStatus_region(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_trigger region(::tr_dt35_pointlio::msg::CalibStatus::_region_type arg)
  {
    msg_.region = std::move(arg);
    return Init_CalibStatus_trigger(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_event_active
{
public:
  explicit Init_CalibStatus_event_active(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_region event_active(::tr_dt35_pointlio::msg::CalibStatus::_event_active_type arg)
  {
    msg_.event_active = std::move(arg);
    return Init_CalibStatus_region(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_calibrated
{
public:
  explicit Init_CalibStatus_calibrated(::tr_dt35_pointlio::msg::CalibStatus & msg)
  : msg_(msg)
  {}
  Init_CalibStatus_event_active calibrated(::tr_dt35_pointlio::msg::CalibStatus::_calibrated_type arg)
  {
    msg_.calibrated = std::move(arg);
    return Init_CalibStatus_event_active(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

class Init_CalibStatus_header
{
public:
  Init_CalibStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CalibStatus_calibrated header(::tr_dt35_pointlio::msg::CalibStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_CalibStatus_calibrated(msg_);
  }

private:
  ::tr_dt35_pointlio::msg::CalibStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::tr_dt35_pointlio::msg::CalibStatus>()
{
  return tr_dt35_pointlio::msg::builder::Init_CalibStatus_header();
}

}  // namespace tr_dt35_pointlio

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__BUILDER_HPP_
