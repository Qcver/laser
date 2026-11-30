// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice
#include "tr_dt35_pointlio/msg/detail/calib_status__rosidl_typesupport_fastrtps_cpp.hpp"
#include "tr_dt35_pointlio/msg/detail/calib_status__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace std_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const std_msgs::msg::Header &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  std_msgs::msg::Header &);
size_t get_serialized_size(
  const std_msgs::msg::Header &,
  size_t current_alignment);
size_t
max_serialized_size_Header(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace std_msgs


namespace tr_dt35_pointlio
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_tr_dt35_pointlio
cdr_serialize(
  const tr_dt35_pointlio::msg::CalibStatus & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: header
  std_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.header,
    cdr);
  // Member: calibrated
  cdr << (ros_message.calibrated ? true : false);
  // Member: event_active
  cdr << (ros_message.event_active ? true : false);
  // Member: region
  cdr << ros_message.region;
  // Member: trigger
  cdr << ros_message.trigger;
  // Member: dt35_valid
  cdr << (ros_message.dt35_valid ? true : false);
  // Member: dt35_x
  cdr << ros_message.dt35_x;
  // Member: dt35_y
  cdr << ros_message.dt35_y;
  // Member: dt35_yaw_deg
  cdr << ros_message.dt35_yaw_deg;
  // Member: dt35_rms
  cdr << ros_message.dt35_rms;
  // Member: dt35_inliers
  cdr << ros_message.dt35_inliers;
  // Member: before_x
  cdr << ros_message.before_x;
  // Member: before_y
  cdr << ros_message.before_y;
  // Member: before_z
  cdr << ros_message.before_z;
  // Member: before_roll_deg
  cdr << ros_message.before_roll_deg;
  // Member: before_pitch_deg
  cdr << ros_message.before_pitch_deg;
  // Member: before_yaw_deg
  cdr << ros_message.before_yaw_deg;
  // Member: after_x
  cdr << ros_message.after_x;
  // Member: after_y
  cdr << ros_message.after_y;
  // Member: after_z
  cdr << ros_message.after_z;
  // Member: after_roll_deg
  cdr << ros_message.after_roll_deg;
  // Member: after_pitch_deg
  cdr << ros_message.after_pitch_deg;
  // Member: after_yaw_deg
  cdr << ros_message.after_yaw_deg;
  // Member: offset_x
  cdr << ros_message.offset_x;
  // Member: offset_y
  cdr << ros_message.offset_y;
  // Member: offset_yaw_deg
  cdr << ros_message.offset_yaw_deg;
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_tr_dt35_pointlio
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  tr_dt35_pointlio::msg::CalibStatus & ros_message)
{
  // Member: header
  std_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.header);

  // Member: calibrated
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.calibrated = tmp ? true : false;
  }

  // Member: event_active
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.event_active = tmp ? true : false;
  }

  // Member: region
  cdr >> ros_message.region;

  // Member: trigger
  cdr >> ros_message.trigger;

  // Member: dt35_valid
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.dt35_valid = tmp ? true : false;
  }

  // Member: dt35_x
  cdr >> ros_message.dt35_x;

  // Member: dt35_y
  cdr >> ros_message.dt35_y;

  // Member: dt35_yaw_deg
  cdr >> ros_message.dt35_yaw_deg;

  // Member: dt35_rms
  cdr >> ros_message.dt35_rms;

  // Member: dt35_inliers
  cdr >> ros_message.dt35_inliers;

  // Member: before_x
  cdr >> ros_message.before_x;

  // Member: before_y
  cdr >> ros_message.before_y;

  // Member: before_z
  cdr >> ros_message.before_z;

  // Member: before_roll_deg
  cdr >> ros_message.before_roll_deg;

  // Member: before_pitch_deg
  cdr >> ros_message.before_pitch_deg;

  // Member: before_yaw_deg
  cdr >> ros_message.before_yaw_deg;

  // Member: after_x
  cdr >> ros_message.after_x;

  // Member: after_y
  cdr >> ros_message.after_y;

  // Member: after_z
  cdr >> ros_message.after_z;

  // Member: after_roll_deg
  cdr >> ros_message.after_roll_deg;

  // Member: after_pitch_deg
  cdr >> ros_message.after_pitch_deg;

  // Member: after_yaw_deg
  cdr >> ros_message.after_yaw_deg;

  // Member: offset_x
  cdr >> ros_message.offset_x;

  // Member: offset_y
  cdr >> ros_message.offset_y;

  // Member: offset_yaw_deg
  cdr >> ros_message.offset_yaw_deg;

  return true;
}  // NOLINT(readability/fn_size)

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_tr_dt35_pointlio
get_serialized_size(
  const tr_dt35_pointlio::msg::CalibStatus & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: header

  current_alignment +=
    std_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.header, current_alignment);
  // Member: calibrated
  {
    size_t item_size = sizeof(ros_message.calibrated);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: event_active
  {
    size_t item_size = sizeof(ros_message.event_active);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: region
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.region.size() + 1);
  // Member: trigger
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message.trigger.size() + 1);
  // Member: dt35_valid
  {
    size_t item_size = sizeof(ros_message.dt35_valid);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: dt35_x
  {
    size_t item_size = sizeof(ros_message.dt35_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: dt35_y
  {
    size_t item_size = sizeof(ros_message.dt35_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: dt35_yaw_deg
  {
    size_t item_size = sizeof(ros_message.dt35_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: dt35_rms
  {
    size_t item_size = sizeof(ros_message.dt35_rms);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: dt35_inliers
  {
    size_t item_size = sizeof(ros_message.dt35_inliers);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_x
  {
    size_t item_size = sizeof(ros_message.before_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_y
  {
    size_t item_size = sizeof(ros_message.before_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_z
  {
    size_t item_size = sizeof(ros_message.before_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_roll_deg
  {
    size_t item_size = sizeof(ros_message.before_roll_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_pitch_deg
  {
    size_t item_size = sizeof(ros_message.before_pitch_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: before_yaw_deg
  {
    size_t item_size = sizeof(ros_message.before_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_x
  {
    size_t item_size = sizeof(ros_message.after_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_y
  {
    size_t item_size = sizeof(ros_message.after_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_z
  {
    size_t item_size = sizeof(ros_message.after_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_roll_deg
  {
    size_t item_size = sizeof(ros_message.after_roll_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_pitch_deg
  {
    size_t item_size = sizeof(ros_message.after_pitch_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: after_yaw_deg
  {
    size_t item_size = sizeof(ros_message.after_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: offset_x
  {
    size_t item_size = sizeof(ros_message.offset_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: offset_y
  {
    size_t item_size = sizeof(ros_message.offset_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: offset_yaw_deg
  {
    size_t item_size = sizeof(ros_message.offset_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_tr_dt35_pointlio
max_serialized_size_CalibStatus(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;


  // Member: header
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        std_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_Header(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: calibrated
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: event_active
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: region
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Member: trigger
  {
    size_t array_size = 1;

    full_bounded = false;
    is_plain = false;
    for (size_t index = 0; index < array_size; ++index) {
      current_alignment += padding +
        eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
        1;
    }
  }

  // Member: dt35_valid
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: dt35_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: dt35_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: dt35_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: dt35_rms
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: dt35_inliers
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_roll_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_pitch_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: before_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_roll_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_pitch_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: after_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: offset_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: offset_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: offset_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = tr_dt35_pointlio::msg::CalibStatus;
    is_plain =
      (
      offsetof(DataType, offset_yaw_deg) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static bool _CalibStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const tr_dt35_pointlio::msg::CalibStatus *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _CalibStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<tr_dt35_pointlio::msg::CalibStatus *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _CalibStatus__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const tr_dt35_pointlio::msg::CalibStatus *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _CalibStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_CalibStatus(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _CalibStatus__callbacks = {
  "tr_dt35_pointlio::msg",
  "CalibStatus",
  _CalibStatus__cdr_serialize,
  _CalibStatus__cdr_deserialize,
  _CalibStatus__get_serialized_size,
  _CalibStatus__max_serialized_size
};

static rosidl_message_type_support_t _CalibStatus__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_CalibStatus__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace tr_dt35_pointlio

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_tr_dt35_pointlio
const rosidl_message_type_support_t *
get_message_type_support_handle<tr_dt35_pointlio::msg::CalibStatus>()
{
  return &tr_dt35_pointlio::msg::typesupport_fastrtps_cpp::_CalibStatus__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, tr_dt35_pointlio, msg, CalibStatus)() {
  return &tr_dt35_pointlio::msg::typesupport_fastrtps_cpp::_CalibStatus__handle;
}

#ifdef __cplusplus
}
#endif
