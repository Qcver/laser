// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__TRAITS_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "tr_dt35_pointlio/msg/detail/dt35_pose__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace tr_dt35_pointlio
{

namespace msg
{

inline void to_flow_style_yaml(
  const Dt35Pose & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: valid
  {
    out << "valid: ";
    rosidl_generator_traits::value_to_yaml(msg.valid, out);
    out << ", ";
  }

  // member: reason
  {
    out << "reason: ";
    rosidl_generator_traits::value_to_yaml(msg.reason, out);
    out << ", ";
  }

  // member: yaw_fixed
  {
    out << "yaw_fixed: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_fixed, out);
    out << ", ";
  }

  // member: x
  {
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << ", ";
  }

  // member: y
  {
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << ", ";
  }

  // member: yaw_deg
  {
    out << "yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_deg, out);
    out << ", ";
  }

  // member: rms
  {
    out << "rms: ";
    rosidl_generator_traits::value_to_yaml(msg.rms, out);
    out << ", ";
  }

  // member: inliers
  {
    out << "inliers: ";
    rosidl_generator_traits::value_to_yaml(msg.inliers, out);
    out << ", ";
  }

  // member: lambda_min
  {
    out << "lambda_min: ";
    rosidl_generator_traits::value_to_yaml(msg.lambda_min, out);
    out << ", ";
  }

  // member: region
  {
    out << "region: ";
    rosidl_generator_traits::value_to_yaml(msg.region, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Dt35Pose & msg,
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

  // member: valid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "valid: ";
    rosidl_generator_traits::value_to_yaml(msg.valid, out);
    out << "\n";
  }

  // member: reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "reason: ";
    rosidl_generator_traits::value_to_yaml(msg.reason, out);
    out << "\n";
  }

  // member: yaw_fixed
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw_fixed: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_fixed, out);
    out << "\n";
  }

  // member: x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << "\n";
  }

  // member: y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << "\n";
  }

  // member: yaw_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_deg, out);
    out << "\n";
  }

  // member: rms
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rms: ";
    rosidl_generator_traits::value_to_yaml(msg.rms, out);
    out << "\n";
  }

  // member: inliers
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "inliers: ";
    rosidl_generator_traits::value_to_yaml(msg.inliers, out);
    out << "\n";
  }

  // member: lambda_min
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "lambda_min: ";
    rosidl_generator_traits::value_to_yaml(msg.lambda_min, out);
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
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Dt35Pose & msg, bool use_flow_style = false)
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
  const tr_dt35_pointlio::msg::Dt35Pose & msg,
  std::ostream & out, size_t indentation = 0)
{
  tr_dt35_pointlio::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use tr_dt35_pointlio::msg::to_yaml() instead")]]
inline std::string to_yaml(const tr_dt35_pointlio::msg::Dt35Pose & msg)
{
  return tr_dt35_pointlio::msg::to_yaml(msg);
}

template<>
inline const char * data_type<tr_dt35_pointlio::msg::Dt35Pose>()
{
  return "tr_dt35_pointlio::msg::Dt35Pose";
}

template<>
inline const char * name<tr_dt35_pointlio::msg::Dt35Pose>()
{
  return "tr_dt35_pointlio/msg/Dt35Pose";
}

template<>
struct has_fixed_size<tr_dt35_pointlio::msg::Dt35Pose>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<tr_dt35_pointlio::msg::Dt35Pose>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<tr_dt35_pointlio::msg::Dt35Pose>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__TRAITS_HPP_
