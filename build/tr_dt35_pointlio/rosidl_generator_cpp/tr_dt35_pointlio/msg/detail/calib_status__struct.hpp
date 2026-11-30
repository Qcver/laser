// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__tr_dt35_pointlio__msg__CalibStatus __attribute__((deprecated))
#else
# define DEPRECATED__tr_dt35_pointlio__msg__CalibStatus __declspec(deprecated)
#endif

namespace tr_dt35_pointlio
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CalibStatus_
{
  using Type = CalibStatus_<ContainerAllocator>;

  explicit CalibStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->calibrated = false;
      this->event_active = false;
      this->region = "";
      this->trigger = "";
      this->dt35_valid = false;
      this->dt35_x = 0.0f;
      this->dt35_y = 0.0f;
      this->dt35_yaw_deg = 0.0f;
      this->dt35_rms = 0.0f;
      this->dt35_inliers = 0l;
      this->before_x = 0.0f;
      this->before_y = 0.0f;
      this->before_z = 0.0f;
      this->before_roll_deg = 0.0f;
      this->before_pitch_deg = 0.0f;
      this->before_yaw_deg = 0.0f;
      this->after_x = 0.0f;
      this->after_y = 0.0f;
      this->after_z = 0.0f;
      this->after_roll_deg = 0.0f;
      this->after_pitch_deg = 0.0f;
      this->after_yaw_deg = 0.0f;
      this->offset_x = 0.0f;
      this->offset_y = 0.0f;
      this->offset_yaw_deg = 0.0f;
    }
  }

  explicit CalibStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    region(_alloc),
    trigger(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->calibrated = false;
      this->event_active = false;
      this->region = "";
      this->trigger = "";
      this->dt35_valid = false;
      this->dt35_x = 0.0f;
      this->dt35_y = 0.0f;
      this->dt35_yaw_deg = 0.0f;
      this->dt35_rms = 0.0f;
      this->dt35_inliers = 0l;
      this->before_x = 0.0f;
      this->before_y = 0.0f;
      this->before_z = 0.0f;
      this->before_roll_deg = 0.0f;
      this->before_pitch_deg = 0.0f;
      this->before_yaw_deg = 0.0f;
      this->after_x = 0.0f;
      this->after_y = 0.0f;
      this->after_z = 0.0f;
      this->after_roll_deg = 0.0f;
      this->after_pitch_deg = 0.0f;
      this->after_yaw_deg = 0.0f;
      this->offset_x = 0.0f;
      this->offset_y = 0.0f;
      this->offset_yaw_deg = 0.0f;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _calibrated_type =
    bool;
  _calibrated_type calibrated;
  using _event_active_type =
    bool;
  _event_active_type event_active;
  using _region_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _region_type region;
  using _trigger_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _trigger_type trigger;
  using _dt35_valid_type =
    bool;
  _dt35_valid_type dt35_valid;
  using _dt35_x_type =
    float;
  _dt35_x_type dt35_x;
  using _dt35_y_type =
    float;
  _dt35_y_type dt35_y;
  using _dt35_yaw_deg_type =
    float;
  _dt35_yaw_deg_type dt35_yaw_deg;
  using _dt35_rms_type =
    float;
  _dt35_rms_type dt35_rms;
  using _dt35_inliers_type =
    int32_t;
  _dt35_inliers_type dt35_inliers;
  using _before_x_type =
    float;
  _before_x_type before_x;
  using _before_y_type =
    float;
  _before_y_type before_y;
  using _before_z_type =
    float;
  _before_z_type before_z;
  using _before_roll_deg_type =
    float;
  _before_roll_deg_type before_roll_deg;
  using _before_pitch_deg_type =
    float;
  _before_pitch_deg_type before_pitch_deg;
  using _before_yaw_deg_type =
    float;
  _before_yaw_deg_type before_yaw_deg;
  using _after_x_type =
    float;
  _after_x_type after_x;
  using _after_y_type =
    float;
  _after_y_type after_y;
  using _after_z_type =
    float;
  _after_z_type after_z;
  using _after_roll_deg_type =
    float;
  _after_roll_deg_type after_roll_deg;
  using _after_pitch_deg_type =
    float;
  _after_pitch_deg_type after_pitch_deg;
  using _after_yaw_deg_type =
    float;
  _after_yaw_deg_type after_yaw_deg;
  using _offset_x_type =
    float;
  _offset_x_type offset_x;
  using _offset_y_type =
    float;
  _offset_y_type offset_y;
  using _offset_yaw_deg_type =
    float;
  _offset_yaw_deg_type offset_yaw_deg;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__calibrated(
    const bool & _arg)
  {
    this->calibrated = _arg;
    return *this;
  }
  Type & set__event_active(
    const bool & _arg)
  {
    this->event_active = _arg;
    return *this;
  }
  Type & set__region(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->region = _arg;
    return *this;
  }
  Type & set__trigger(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->trigger = _arg;
    return *this;
  }
  Type & set__dt35_valid(
    const bool & _arg)
  {
    this->dt35_valid = _arg;
    return *this;
  }
  Type & set__dt35_x(
    const float & _arg)
  {
    this->dt35_x = _arg;
    return *this;
  }
  Type & set__dt35_y(
    const float & _arg)
  {
    this->dt35_y = _arg;
    return *this;
  }
  Type & set__dt35_yaw_deg(
    const float & _arg)
  {
    this->dt35_yaw_deg = _arg;
    return *this;
  }
  Type & set__dt35_rms(
    const float & _arg)
  {
    this->dt35_rms = _arg;
    return *this;
  }
  Type & set__dt35_inliers(
    const int32_t & _arg)
  {
    this->dt35_inliers = _arg;
    return *this;
  }
  Type & set__before_x(
    const float & _arg)
  {
    this->before_x = _arg;
    return *this;
  }
  Type & set__before_y(
    const float & _arg)
  {
    this->before_y = _arg;
    return *this;
  }
  Type & set__before_z(
    const float & _arg)
  {
    this->before_z = _arg;
    return *this;
  }
  Type & set__before_roll_deg(
    const float & _arg)
  {
    this->before_roll_deg = _arg;
    return *this;
  }
  Type & set__before_pitch_deg(
    const float & _arg)
  {
    this->before_pitch_deg = _arg;
    return *this;
  }
  Type & set__before_yaw_deg(
    const float & _arg)
  {
    this->before_yaw_deg = _arg;
    return *this;
  }
  Type & set__after_x(
    const float & _arg)
  {
    this->after_x = _arg;
    return *this;
  }
  Type & set__after_y(
    const float & _arg)
  {
    this->after_y = _arg;
    return *this;
  }
  Type & set__after_z(
    const float & _arg)
  {
    this->after_z = _arg;
    return *this;
  }
  Type & set__after_roll_deg(
    const float & _arg)
  {
    this->after_roll_deg = _arg;
    return *this;
  }
  Type & set__after_pitch_deg(
    const float & _arg)
  {
    this->after_pitch_deg = _arg;
    return *this;
  }
  Type & set__after_yaw_deg(
    const float & _arg)
  {
    this->after_yaw_deg = _arg;
    return *this;
  }
  Type & set__offset_x(
    const float & _arg)
  {
    this->offset_x = _arg;
    return *this;
  }
  Type & set__offset_y(
    const float & _arg)
  {
    this->offset_y = _arg;
    return *this;
  }
  Type & set__offset_yaw_deg(
    const float & _arg)
  {
    this->offset_yaw_deg = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__tr_dt35_pointlio__msg__CalibStatus
    std::shared_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__tr_dt35_pointlio__msg__CalibStatus
    std::shared_ptr<tr_dt35_pointlio::msg::CalibStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CalibStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->calibrated != other.calibrated) {
      return false;
    }
    if (this->event_active != other.event_active) {
      return false;
    }
    if (this->region != other.region) {
      return false;
    }
    if (this->trigger != other.trigger) {
      return false;
    }
    if (this->dt35_valid != other.dt35_valid) {
      return false;
    }
    if (this->dt35_x != other.dt35_x) {
      return false;
    }
    if (this->dt35_y != other.dt35_y) {
      return false;
    }
    if (this->dt35_yaw_deg != other.dt35_yaw_deg) {
      return false;
    }
    if (this->dt35_rms != other.dt35_rms) {
      return false;
    }
    if (this->dt35_inliers != other.dt35_inliers) {
      return false;
    }
    if (this->before_x != other.before_x) {
      return false;
    }
    if (this->before_y != other.before_y) {
      return false;
    }
    if (this->before_z != other.before_z) {
      return false;
    }
    if (this->before_roll_deg != other.before_roll_deg) {
      return false;
    }
    if (this->before_pitch_deg != other.before_pitch_deg) {
      return false;
    }
    if (this->before_yaw_deg != other.before_yaw_deg) {
      return false;
    }
    if (this->after_x != other.after_x) {
      return false;
    }
    if (this->after_y != other.after_y) {
      return false;
    }
    if (this->after_z != other.after_z) {
      return false;
    }
    if (this->after_roll_deg != other.after_roll_deg) {
      return false;
    }
    if (this->after_pitch_deg != other.after_pitch_deg) {
      return false;
    }
    if (this->after_yaw_deg != other.after_yaw_deg) {
      return false;
    }
    if (this->offset_x != other.offset_x) {
      return false;
    }
    if (this->offset_y != other.offset_y) {
      return false;
    }
    if (this->offset_yaw_deg != other.offset_yaw_deg) {
      return false;
    }
    return true;
  }
  bool operator!=(const CalibStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CalibStatus_

// alias to use template instance with default allocator
using CalibStatus =
  tr_dt35_pointlio::msg::CalibStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace tr_dt35_pointlio

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__STRUCT_HPP_
