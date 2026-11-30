// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice
#include "tr_dt35_pointlio/msg/detail/calib_status__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "tr_dt35_pointlio/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "tr_dt35_pointlio/msg/detail/calib_status__struct.h"
#include "tr_dt35_pointlio/msg/detail/calib_status__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "rosidl_runtime_c/string.h"  // region, trigger
#include "rosidl_runtime_c/string_functions.h"  // region, trigger
#include "std_msgs/msg/detail/header__functions.h"  // header

// forward declare type support functions
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_tr_dt35_pointlio
size_t get_serialized_size_std_msgs__msg__Header(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_tr_dt35_pointlio
size_t max_serialized_size_std_msgs__msg__Header(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_tr_dt35_pointlio
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, std_msgs, msg, Header)();


using _CalibStatus__ros_msg_type = tr_dt35_pointlio__msg__CalibStatus;

static bool _CalibStatus__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _CalibStatus__ros_msg_type * ros_message = static_cast<const _CalibStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->header, cdr))
    {
      return false;
    }
  }

  // Field name: calibrated
  {
    cdr << (ros_message->calibrated ? true : false);
  }

  // Field name: event_active
  {
    cdr << (ros_message->event_active ? true : false);
  }

  // Field name: region
  {
    const rosidl_runtime_c__String * str = &ros_message->region;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: trigger
  {
    const rosidl_runtime_c__String * str = &ros_message->trigger;
    if (str->capacity == 0 || str->capacity <= str->size) {
      fprintf(stderr, "string capacity not greater than size\n");
      return false;
    }
    if (str->data[str->size] != '\0') {
      fprintf(stderr, "string not null-terminated\n");
      return false;
    }
    cdr << str->data;
  }

  // Field name: dt35_valid
  {
    cdr << (ros_message->dt35_valid ? true : false);
  }

  // Field name: dt35_x
  {
    cdr << ros_message->dt35_x;
  }

  // Field name: dt35_y
  {
    cdr << ros_message->dt35_y;
  }

  // Field name: dt35_yaw_deg
  {
    cdr << ros_message->dt35_yaw_deg;
  }

  // Field name: dt35_rms
  {
    cdr << ros_message->dt35_rms;
  }

  // Field name: dt35_inliers
  {
    cdr << ros_message->dt35_inliers;
  }

  // Field name: before_x
  {
    cdr << ros_message->before_x;
  }

  // Field name: before_y
  {
    cdr << ros_message->before_y;
  }

  // Field name: before_z
  {
    cdr << ros_message->before_z;
  }

  // Field name: before_roll_deg
  {
    cdr << ros_message->before_roll_deg;
  }

  // Field name: before_pitch_deg
  {
    cdr << ros_message->before_pitch_deg;
  }

  // Field name: before_yaw_deg
  {
    cdr << ros_message->before_yaw_deg;
  }

  // Field name: after_x
  {
    cdr << ros_message->after_x;
  }

  // Field name: after_y
  {
    cdr << ros_message->after_y;
  }

  // Field name: after_z
  {
    cdr << ros_message->after_z;
  }

  // Field name: after_roll_deg
  {
    cdr << ros_message->after_roll_deg;
  }

  // Field name: after_pitch_deg
  {
    cdr << ros_message->after_pitch_deg;
  }

  // Field name: after_yaw_deg
  {
    cdr << ros_message->after_yaw_deg;
  }

  // Field name: offset_x
  {
    cdr << ros_message->offset_x;
  }

  // Field name: offset_y
  {
    cdr << ros_message->offset_y;
  }

  // Field name: offset_yaw_deg
  {
    cdr << ros_message->offset_yaw_deg;
  }

  return true;
}

static bool _CalibStatus__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _CalibStatus__ros_msg_type * ros_message = static_cast<_CalibStatus__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->header))
    {
      return false;
    }
  }

  // Field name: calibrated
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->calibrated = tmp ? true : false;
  }

  // Field name: event_active
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->event_active = tmp ? true : false;
  }

  // Field name: region
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->region.data) {
      rosidl_runtime_c__String__init(&ros_message->region);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->region,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'region'\n");
      return false;
    }
  }

  // Field name: trigger
  {
    std::string tmp;
    cdr >> tmp;
    if (!ros_message->trigger.data) {
      rosidl_runtime_c__String__init(&ros_message->trigger);
    }
    bool succeeded = rosidl_runtime_c__String__assign(
      &ros_message->trigger,
      tmp.c_str());
    if (!succeeded) {
      fprintf(stderr, "failed to assign string into field 'trigger'\n");
      return false;
    }
  }

  // Field name: dt35_valid
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->dt35_valid = tmp ? true : false;
  }

  // Field name: dt35_x
  {
    cdr >> ros_message->dt35_x;
  }

  // Field name: dt35_y
  {
    cdr >> ros_message->dt35_y;
  }

  // Field name: dt35_yaw_deg
  {
    cdr >> ros_message->dt35_yaw_deg;
  }

  // Field name: dt35_rms
  {
    cdr >> ros_message->dt35_rms;
  }

  // Field name: dt35_inliers
  {
    cdr >> ros_message->dt35_inliers;
  }

  // Field name: before_x
  {
    cdr >> ros_message->before_x;
  }

  // Field name: before_y
  {
    cdr >> ros_message->before_y;
  }

  // Field name: before_z
  {
    cdr >> ros_message->before_z;
  }

  // Field name: before_roll_deg
  {
    cdr >> ros_message->before_roll_deg;
  }

  // Field name: before_pitch_deg
  {
    cdr >> ros_message->before_pitch_deg;
  }

  // Field name: before_yaw_deg
  {
    cdr >> ros_message->before_yaw_deg;
  }

  // Field name: after_x
  {
    cdr >> ros_message->after_x;
  }

  // Field name: after_y
  {
    cdr >> ros_message->after_y;
  }

  // Field name: after_z
  {
    cdr >> ros_message->after_z;
  }

  // Field name: after_roll_deg
  {
    cdr >> ros_message->after_roll_deg;
  }

  // Field name: after_pitch_deg
  {
    cdr >> ros_message->after_pitch_deg;
  }

  // Field name: after_yaw_deg
  {
    cdr >> ros_message->after_yaw_deg;
  }

  // Field name: offset_x
  {
    cdr >> ros_message->offset_x;
  }

  // Field name: offset_y
  {
    cdr >> ros_message->offset_y;
  }

  // Field name: offset_yaw_deg
  {
    cdr >> ros_message->offset_yaw_deg;
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_tr_dt35_pointlio
size_t get_serialized_size_tr_dt35_pointlio__msg__CalibStatus(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _CalibStatus__ros_msg_type * ros_message = static_cast<const _CalibStatus__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name header

  current_alignment += get_serialized_size_std_msgs__msg__Header(
    &(ros_message->header), current_alignment);
  // field.name calibrated
  {
    size_t item_size = sizeof(ros_message->calibrated);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name event_active
  {
    size_t item_size = sizeof(ros_message->event_active);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name region
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->region.size + 1);
  // field.name trigger
  current_alignment += padding +
    eprosima::fastcdr::Cdr::alignment(current_alignment, padding) +
    (ros_message->trigger.size + 1);
  // field.name dt35_valid
  {
    size_t item_size = sizeof(ros_message->dt35_valid);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dt35_x
  {
    size_t item_size = sizeof(ros_message->dt35_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dt35_y
  {
    size_t item_size = sizeof(ros_message->dt35_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dt35_yaw_deg
  {
    size_t item_size = sizeof(ros_message->dt35_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dt35_rms
  {
    size_t item_size = sizeof(ros_message->dt35_rms);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dt35_inliers
  {
    size_t item_size = sizeof(ros_message->dt35_inliers);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_x
  {
    size_t item_size = sizeof(ros_message->before_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_y
  {
    size_t item_size = sizeof(ros_message->before_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_z
  {
    size_t item_size = sizeof(ros_message->before_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_roll_deg
  {
    size_t item_size = sizeof(ros_message->before_roll_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_pitch_deg
  {
    size_t item_size = sizeof(ros_message->before_pitch_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_yaw_deg
  {
    size_t item_size = sizeof(ros_message->before_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_x
  {
    size_t item_size = sizeof(ros_message->after_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_y
  {
    size_t item_size = sizeof(ros_message->after_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_z
  {
    size_t item_size = sizeof(ros_message->after_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_roll_deg
  {
    size_t item_size = sizeof(ros_message->after_roll_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_pitch_deg
  {
    size_t item_size = sizeof(ros_message->after_pitch_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_yaw_deg
  {
    size_t item_size = sizeof(ros_message->after_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name offset_x
  {
    size_t item_size = sizeof(ros_message->offset_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name offset_y
  {
    size_t item_size = sizeof(ros_message->offset_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name offset_yaw_deg
  {
    size_t item_size = sizeof(ros_message->offset_yaw_deg);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _CalibStatus__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_tr_dt35_pointlio__msg__CalibStatus(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_tr_dt35_pointlio
size_t max_serialized_size_tr_dt35_pointlio__msg__CalibStatus(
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

  // member: header
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_std_msgs__msg__Header(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: calibrated
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: event_active
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: region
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
  // member: trigger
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
  // member: dt35_valid
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: dt35_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dt35_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dt35_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dt35_rms
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dt35_inliers
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_roll_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_pitch_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: before_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_roll_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_pitch_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: after_yaw_deg
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: offset_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: offset_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: offset_yaw_deg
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
    using DataType = tr_dt35_pointlio__msg__CalibStatus;
    is_plain =
      (
      offsetof(DataType, offset_yaw_deg) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _CalibStatus__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_tr_dt35_pointlio__msg__CalibStatus(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_CalibStatus = {
  "tr_dt35_pointlio::msg",
  "CalibStatus",
  _CalibStatus__cdr_serialize,
  _CalibStatus__cdr_deserialize,
  _CalibStatus__get_serialized_size,
  _CalibStatus__max_serialized_size
};

static rosidl_message_type_support_t _CalibStatus__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_CalibStatus,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, tr_dt35_pointlio, msg, CalibStatus)() {
  return &_CalibStatus__type_support;
}

#if defined(__cplusplus)
}
#endif
