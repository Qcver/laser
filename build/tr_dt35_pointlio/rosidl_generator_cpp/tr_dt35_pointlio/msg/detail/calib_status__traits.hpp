// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__TRAITS_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "tr_dt35_pointlio/msg/detail/calib_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace tr_dt35_pointlio
{

namespace msg
{

inline void to_flow_style_yaml(
  const CalibStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: calibrated
  {
    out << "calibrated: ";
    rosidl_generator_traits::value_to_yaml(msg.calibrated, out);
    out << ", ";
  }

  // member: event_active
  {
    out << "event_active: ";
    rosidl_generator_traits::value_to_yaml(msg.event_active, out);
    out << ", ";
  }

  // member: region
  {
    out << "region: ";
    rosidl_generator_traits::value_to_yaml(msg.region, out);
    out << ", ";
  }

  // member: trigger
  {
    out << "trigger: ";
    rosidl_generator_traits::value_to_yaml(msg.trigger, out);
    out << ", ";
  }

  // member: dt35_valid
  {
    out << "dt35_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_valid, out);
    out << ", ";
  }

  // member: dt35_x
  {
    out << "dt35_x: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_x, out);
    out << ", ";
  }

  // member: dt35_y
  {
    out << "dt35_y: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_y, out);
    out << ", ";
  }

  // member: dt35_yaw_deg
  {
    out << "dt35_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_yaw_deg, out);
    out << ", ";
  }

  // member: dt35_rms
  {
    out << "dt35_rms: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_rms, out);
    out << ", ";
  }

  // member: dt35_inliers
  {
    out << "dt35_inliers: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_inliers, out);
    out << ", ";
  }

  // member: before_x
  {
    out << "before_x: ";
    rosidl_generator_traits::value_to_yaml(msg.before_x, out);
    out << ", ";
  }

  // member: before_y
  {
    out << "before_y: ";
    rosidl_generator_traits::value_to_yaml(msg.before_y, out);
    out << ", ";
  }

  // member: before_z
  {
    out << "before_z: ";
    rosidl_generator_traits::value_to_yaml(msg.before_z, out);
    out << ", ";
  }

  // member: before_roll_deg
  {
    out << "before_roll_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_roll_deg, out);
    out << ", ";
  }

  // member: before_pitch_deg
  {
    out << "before_pitch_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_pitch_deg, out);
    out << ", ";
  }

  // member: before_yaw_deg
  {
    out << "before_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_yaw_deg, out);
    out << ", ";
  }

  // member: after_x
  {
    out << "after_x: ";
    rosidl_generator_traits::value_to_yaml(msg.after_x, out);
    out << ", ";
  }

  // member: after_y
  {
    out << "after_y: ";
    rosidl_generator_traits::value_to_yaml(msg.after_y, out);
    out << ", ";
  }

  // member: after_z
  {
    out << "after_z: ";
    rosidl_generator_traits::value_to_yaml(msg.after_z, out);
    out << ", ";
  }

  // member: after_roll_deg
  {
    out << "after_roll_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_roll_deg, out);
    out << ", ";
  }

  // member: after_pitch_deg
  {
    out << "after_pitch_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_pitch_deg, out);
    out << ", ";
  }

  // member: after_yaw_deg
  {
    out << "after_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_yaw_deg, out);
    out << ", ";
  }

  // member: offset_x
  {
    out << "offset_x: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_x, out);
    out << ", ";
  }

  // member: offset_y
  {
    out << "offset_y: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_y, out);
    out << ", ";
  }

  // member: offset_yaw_deg
  {
    out << "offset_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_yaw_deg, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const CalibStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: calibrated
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "calibrated: ";
    rosidl_generator_traits::value_to_yaml(msg.calibrated, out);
    out << "\n";
  }

  // member: event_active
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "event_active: ";
    rosidl_generator_traits::value_to_yaml(msg.event_active, out);
    out << "\n";
  }

  // member: region
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "region: ";
    rosidl_generator_traits::value_to_yaml(msg.region, out);
    out << "\n";
  }

  // member: trigger
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "trigger: ";
    rosidl_generator_traits::value_to_yaml(msg.trigger, out);
    out << "\n";
  }

  // member: dt35_valid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_valid, out);
    out << "\n";
  }

  // member: dt35_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_x: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_x, out);
    out << "\n";
  }

  // member: dt35_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_y: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_y, out);
    out << "\n";
  }

  // member: dt35_yaw_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_yaw_deg, out);
    out << "\n";
  }

  // member: dt35_rms
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_rms: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_rms, out);
    out << "\n";
  }

  // member: dt35_inliers
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dt35_inliers: ";
    rosidl_generator_traits::value_to_yaml(msg.dt35_inliers, out);
    out << "\n";
  }

  // member: before_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_x: ";
    rosidl_generator_traits::value_to_yaml(msg.before_x, out);
    out << "\n";
  }

  // member: before_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_y: ";
    rosidl_generator_traits::value_to_yaml(msg.before_y, out);
    out << "\n";
  }

  // member: before_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_z: ";
    rosidl_generator_traits::value_to_yaml(msg.before_z, out);
    out << "\n";
  }

  // member: before_roll_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_roll_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_roll_deg, out);
    out << "\n";
  }

  // member: before_pitch_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_pitch_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_pitch_deg, out);
    out << "\n";
  }

  // member: before_yaw_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.before_yaw_deg, out);
    out << "\n";
  }

  // member: after_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_x: ";
    rosidl_generator_traits::value_to_yaml(msg.after_x, out);
    out << "\n";
  }

  // member: after_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_y: ";
    rosidl_generator_traits::value_to_yaml(msg.after_y, out);
    out << "\n";
  }

  // member: after_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_z: ";
    rosidl_generator_traits::value_to_yaml(msg.after_z, out);
    out << "\n";
  }

  // member: after_roll_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_roll_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_roll_deg, out);
    out << "\n";
  }

  // member: after_pitch_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_pitch_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_pitch_deg, out);
    out << "\n";
  }

  // member: after_yaw_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.after_yaw_deg, out);
    out << "\n";
  }

  // member: offset_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "offset_x: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_x, out);
    out << "\n";
  }

  // member: offset_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "offset_y: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_y, out);
    out << "\n";
  }

  // member: offset_yaw_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "offset_yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.offset_yaw_deg, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CalibStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace tr_dt35_pointlio

namespace rosidl_generator_traits
{

[[deprecated("use tr_dt35_pointlio::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const tr_dt35_pointlio::msg::CalibStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  tr_dt35_pointlio::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use tr_dt35_pointlio::msg::to_yaml() instead")]]
inline std::string to_yaml(const tr_dt35_pointlio::msg::CalibStatus & msg)
{
  return tr_dt35_pointlio::msg::to_yaml(msg);
}

template<>
inline const char * data_type<tr_dt35_pointlio::msg::CalibStatus>()
{
  return "tr_dt35_pointlio::msg::CalibStatus";
}

template<>
inline const char * name<tr_dt35_pointlio::msg::CalibStatus>()
{
  return "tr_dt35_pointlio/msg/CalibStatus";
}

template<>
struct has_fixed_size<tr_dt35_pointlio::msg::CalibStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<tr_dt35_pointlio::msg::CalibStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<tr_dt35_pointlio::msg::CalibStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__TRAITS_HPP_
