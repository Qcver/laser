// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_HPP_
#define TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_HPP_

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
# define DEPRECATED__tr_dt35_pointlio__msg__Dt35Pose __attribute__((deprecated))
#else
# define DEPRECATED__tr_dt35_pointlio__msg__Dt35Pose __declspec(deprecated)
#endif

namespace tr_dt35_pointlio
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Dt35Pose_
{
  using Type = Dt35Pose_<ContainerAllocator>;

  explicit Dt35Pose_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->valid = false;
      this->reason = "";
      this->yaw_fixed = false;
      this->x = 0.0;
      this->y = 0.0;
      this->yaw_deg = 0.0;
      this->rms = 0.0;
      this->inliers = 0l;
      this->lambda_min = 0.0;
      this->region = "";
    }
  }

  explicit Dt35Pose_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    reason(_alloc),
    region(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->valid = false;
      this->reason = "";
      this->yaw_fixed = false;
      this->x = 0.0;
      this->y = 0.0;
      this->yaw_deg = 0.0;
      this->rms = 0.0;
      this->inliers = 0l;
      this->lambda_min = 0.0;
      this->region = "";
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _valid_type =
    bool;
  _valid_type valid;
  using _reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _reason_type reason;
  using _yaw_fixed_type =
    bool;
  _yaw_fixed_type yaw_fixed;
  using _x_type =
    double;
  _x_type x;
  using _y_type =
    double;
  _y_type y;
  using _yaw_deg_type =
    double;
  _yaw_deg_type yaw_deg;
  using _rms_type =
    double;
  _rms_type rms;
  using _inliers_type =
    int32_t;
  _inliers_type inliers;
  using _lambda_min_type =
    double;
  _lambda_min_type lambda_min;
  using _region_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _region_type region;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__valid(
    const bool & _arg)
  {
    this->valid = _arg;
    return *this;
  }
  Type & set__reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->reason = _arg;
    return *this;
  }
  Type & set__yaw_fixed(
    const bool & _arg)
  {
    this->yaw_fixed = _arg;
    return *this;
  }
  Type & set__x(
    const double & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const double & _arg)
  {
    this->y = _arg;
    return *this;
  }
  Type & set__yaw_deg(
    const double & _arg)
  {
    this->yaw_deg = _arg;
    return *this;
  }
  Type & set__rms(
    const double & _arg)
  {
    this->rms = _arg;
    return *this;
  }
  Type & set__inliers(
    const int32_t & _arg)
  {
    this->inliers = _arg;
    return *this;
  }
  Type & set__lambda_min(
    const double & _arg)
  {
    this->lambda_min = _arg;
    return *this;
  }
  Type & set__region(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->region = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> *;
  using ConstRawPtr =
    const tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__tr_dt35_pointlio__msg__Dt35Pose
    std::shared_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__tr_dt35_pointlio__msg__Dt35Pose
    std::shared_ptr<tr_dt35_pointlio::msg::Dt35Pose_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Dt35Pose_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->valid != other.valid) {
      return false;
    }
    if (this->reason != other.reason) {
      return false;
    }
    if (this->yaw_fixed != other.yaw_fixed) {
      return false;
    }
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    if (this->yaw_deg != other.yaw_deg) {
      return false;
    }
    if (this->rms != other.rms) {
      return false;
    }
    if (this->inliers != other.inliers) {
      return false;
    }
    if (this->lambda_min != other.lambda_min) {
      return false;
    }
    if (this->region != other.region) {
      return false;
    }
    return true;
  }
  bool operator!=(const Dt35Pose_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Dt35Pose_

// alias to use template instance with default allocator
using Dt35Pose =
  tr_dt35_pointlio::msg::Dt35Pose_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace tr_dt35_pointlio

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__STRUCT_HPP_
