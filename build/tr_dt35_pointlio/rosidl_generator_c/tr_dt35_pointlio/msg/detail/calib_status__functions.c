// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice
#include "tr_dt35_pointlio/msg/detail/calib_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `region`
// Member `trigger`
#include "rosidl_runtime_c/string_functions.h"

bool
tr_dt35_pointlio__msg__CalibStatus__init(tr_dt35_pointlio__msg__CalibStatus * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    tr_dt35_pointlio__msg__CalibStatus__fini(msg);
    return false;
  }
  // calibrated
  // event_active
  // region
  if (!rosidl_runtime_c__String__init(&msg->region)) {
    tr_dt35_pointlio__msg__CalibStatus__fini(msg);
    return false;
  }
  // trigger
  if (!rosidl_runtime_c__String__init(&msg->trigger)) {
    tr_dt35_pointlio__msg__CalibStatus__fini(msg);
    return false;
  }
  // dt35_valid
  // dt35_x
  // dt35_y
  // dt35_yaw_deg
  // dt35_rms
  // dt35_inliers
  // before_x
  // before_y
  // before_z
  // before_roll_deg
  // before_pitch_deg
  // before_yaw_deg
  // after_x
  // after_y
  // after_z
  // after_roll_deg
  // after_pitch_deg
  // after_yaw_deg
  // offset_x
  // offset_y
  // offset_yaw_deg
  return true;
}

void
tr_dt35_pointlio__msg__CalibStatus__fini(tr_dt35_pointlio__msg__CalibStatus * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // calibrated
  // event_active
  // region
  rosidl_runtime_c__String__fini(&msg->region);
  // trigger
  rosidl_runtime_c__String__fini(&msg->trigger);
  // dt35_valid
  // dt35_x
  // dt35_y
  // dt35_yaw_deg
  // dt35_rms
  // dt35_inliers
  // before_x
  // before_y
  // before_z
  // before_roll_deg
  // before_pitch_deg
  // before_yaw_deg
  // after_x
  // after_y
  // after_z
  // after_roll_deg
  // after_pitch_deg
  // after_yaw_deg
  // offset_x
  // offset_y
  // offset_yaw_deg
}

bool
tr_dt35_pointlio__msg__CalibStatus__are_equal(const tr_dt35_pointlio__msg__CalibStatus * lhs, const tr_dt35_pointlio__msg__CalibStatus * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // calibrated
  if (lhs->calibrated != rhs->calibrated) {
    return false;
  }
  // event_active
  if (lhs->event_active != rhs->event_active) {
    return false;
  }
  // region
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->region), &(rhs->region)))
  {
    return false;
  }
  // trigger
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->trigger), &(rhs->trigger)))
  {
    return false;
  }
  // dt35_valid
  if (lhs->dt35_valid != rhs->dt35_valid) {
    return false;
  }
  // dt35_x
  if (lhs->dt35_x != rhs->dt35_x) {
    return false;
  }
  // dt35_y
  if (lhs->dt35_y != rhs->dt35_y) {
    return false;
  }
  // dt35_yaw_deg
  if (lhs->dt35_yaw_deg != rhs->dt35_yaw_deg) {
    return false;
  }
  // dt35_rms
  if (lhs->dt35_rms != rhs->dt35_rms) {
    return false;
  }
  // dt35_inliers
  if (lhs->dt35_inliers != rhs->dt35_inliers) {
    return false;
  }
  // before_x
  if (lhs->before_x != rhs->before_x) {
    return false;
  }
  // before_y
  if (lhs->before_y != rhs->before_y) {
    return false;
  }
  // before_z
  if (lhs->before_z != rhs->before_z) {
    return false;
  }
  // before_roll_deg
  if (lhs->before_roll_deg != rhs->before_roll_deg) {
    return false;
  }
  // before_pitch_deg
  if (lhs->before_pitch_deg != rhs->before_pitch_deg) {
    return false;
  }
  // before_yaw_deg
  if (lhs->before_yaw_deg != rhs->before_yaw_deg) {
    return false;
  }
  // after_x
  if (lhs->after_x != rhs->after_x) {
    return false;
  }
  // after_y
  if (lhs->after_y != rhs->after_y) {
    return false;
  }
  // after_z
  if (lhs->after_z != rhs->after_z) {
    return false;
  }
  // after_roll_deg
  if (lhs->after_roll_deg != rhs->after_roll_deg) {
    return false;
  }
  // after_pitch_deg
  if (lhs->after_pitch_deg != rhs->after_pitch_deg) {
    return false;
  }
  // after_yaw_deg
  if (lhs->after_yaw_deg != rhs->after_yaw_deg) {
    return false;
  }
  // offset_x
  if (lhs->offset_x != rhs->offset_x) {
    return false;
  }
  // offset_y
  if (lhs->offset_y != rhs->offset_y) {
    return false;
  }
  // offset_yaw_deg
  if (lhs->offset_yaw_deg != rhs->offset_yaw_deg) {
    return false;
  }
  return true;
}

bool
tr_dt35_pointlio__msg__CalibStatus__copy(
  const tr_dt35_pointlio__msg__CalibStatus * input,
  tr_dt35_pointlio__msg__CalibStatus * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // calibrated
  output->calibrated = input->calibrated;
  // event_active
  output->event_active = input->event_active;
  // region
  if (!rosidl_runtime_c__String__copy(
      &(input->region), &(output->region)))
  {
    return false;
  }
  // trigger
  if (!rosidl_runtime_c__String__copy(
      &(input->trigger), &(output->trigger)))
  {
    return false;
  }
  // dt35_valid
  output->dt35_valid = input->dt35_valid;
  // dt35_x
  output->dt35_x = input->dt35_x;
  // dt35_y
  output->dt35_y = input->dt35_y;
  // dt35_yaw_deg
  output->dt35_yaw_deg = input->dt35_yaw_deg;
  // dt35_rms
  output->dt35_rms = input->dt35_rms;
  // dt35_inliers
  output->dt35_inliers = input->dt35_inliers;
  // before_x
  output->before_x = input->before_x;
  // before_y
  output->before_y = input->before_y;
  // before_z
  output->before_z = input->before_z;
  // before_roll_deg
  output->before_roll_deg = input->before_roll_deg;
  // before_pitch_deg
  output->before_pitch_deg = input->before_pitch_deg;
  // before_yaw_deg
  output->before_yaw_deg = input->before_yaw_deg;
  // after_x
  output->after_x = input->after_x;
  // after_y
  output->after_y = input->after_y;
  // after_z
  output->after_z = input->after_z;
  // after_roll_deg
  output->after_roll_deg = input->after_roll_deg;
  // after_pitch_deg
  output->after_pitch_deg = input->after_pitch_deg;
  // after_yaw_deg
  output->after_yaw_deg = input->after_yaw_deg;
  // offset_x
  output->offset_x = input->offset_x;
  // offset_y
  output->offset_y = input->offset_y;
  // offset_yaw_deg
  output->offset_yaw_deg = input->offset_yaw_deg;
  return true;
}

tr_dt35_pointlio__msg__CalibStatus *
tr_dt35_pointlio__msg__CalibStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__CalibStatus * msg = (tr_dt35_pointlio__msg__CalibStatus *)allocator.allocate(sizeof(tr_dt35_pointlio__msg__CalibStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(tr_dt35_pointlio__msg__CalibStatus));
  bool success = tr_dt35_pointlio__msg__CalibStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
tr_dt35_pointlio__msg__CalibStatus__destroy(tr_dt35_pointlio__msg__CalibStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    tr_dt35_pointlio__msg__CalibStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
tr_dt35_pointlio__msg__CalibStatus__Sequence__init(tr_dt35_pointlio__msg__CalibStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__CalibStatus * data = NULL;

  if (size) {
    data = (tr_dt35_pointlio__msg__CalibStatus *)allocator.zero_allocate(size, sizeof(tr_dt35_pointlio__msg__CalibStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = tr_dt35_pointlio__msg__CalibStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        tr_dt35_pointlio__msg__CalibStatus__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
tr_dt35_pointlio__msg__CalibStatus__Sequence__fini(tr_dt35_pointlio__msg__CalibStatus__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      tr_dt35_pointlio__msg__CalibStatus__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

tr_dt35_pointlio__msg__CalibStatus__Sequence *
tr_dt35_pointlio__msg__CalibStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__CalibStatus__Sequence * array = (tr_dt35_pointlio__msg__CalibStatus__Sequence *)allocator.allocate(sizeof(tr_dt35_pointlio__msg__CalibStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = tr_dt35_pointlio__msg__CalibStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
tr_dt35_pointlio__msg__CalibStatus__Sequence__destroy(tr_dt35_pointlio__msg__CalibStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    tr_dt35_pointlio__msg__CalibStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
tr_dt35_pointlio__msg__CalibStatus__Sequence__are_equal(const tr_dt35_pointlio__msg__CalibStatus__Sequence * lhs, const tr_dt35_pointlio__msg__CalibStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!tr_dt35_pointlio__msg__CalibStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
tr_dt35_pointlio__msg__CalibStatus__Sequence__copy(
  const tr_dt35_pointlio__msg__CalibStatus__Sequence * input,
  tr_dt35_pointlio__msg__CalibStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(tr_dt35_pointlio__msg__CalibStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    tr_dt35_pointlio__msg__CalibStatus * data =
      (tr_dt35_pointlio__msg__CalibStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!tr_dt35_pointlio__msg__CalibStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          tr_dt35_pointlio__msg__CalibStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!tr_dt35_pointlio__msg__CalibStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
