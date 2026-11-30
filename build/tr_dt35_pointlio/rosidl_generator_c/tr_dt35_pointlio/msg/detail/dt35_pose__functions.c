// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice
#include "tr_dt35_pointlio/msg/detail/dt35_pose__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `reason`
// Member `region`
#include "rosidl_runtime_c/string_functions.h"

bool
tr_dt35_pointlio__msg__Dt35Pose__init(tr_dt35_pointlio__msg__Dt35Pose * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    tr_dt35_pointlio__msg__Dt35Pose__fini(msg);
    return false;
  }
  // valid
  // reason
  if (!rosidl_runtime_c__String__init(&msg->reason)) {
    tr_dt35_pointlio__msg__Dt35Pose__fini(msg);
    return false;
  }
  // yaw_fixed
  // x
  // y
  // yaw_deg
  // rms
  // inliers
  // lambda_min
  // region
  if (!rosidl_runtime_c__String__init(&msg->region)) {
    tr_dt35_pointlio__msg__Dt35Pose__fini(msg);
    return false;
  }
  return true;
}

void
tr_dt35_pointlio__msg__Dt35Pose__fini(tr_dt35_pointlio__msg__Dt35Pose * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // valid
  // reason
  rosidl_runtime_c__String__fini(&msg->reason);
  // yaw_fixed
  // x
  // y
  // yaw_deg
  // rms
  // inliers
  // lambda_min
  // region
  rosidl_runtime_c__String__fini(&msg->region);
}

bool
tr_dt35_pointlio__msg__Dt35Pose__are_equal(const tr_dt35_pointlio__msg__Dt35Pose * lhs, const tr_dt35_pointlio__msg__Dt35Pose * rhs)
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
  // valid
  if (lhs->valid != rhs->valid) {
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->reason), &(rhs->reason)))
  {
    return false;
  }
  // yaw_fixed
  if (lhs->yaw_fixed != rhs->yaw_fixed) {
    return false;
  }
  // x
  if (lhs->x != rhs->x) {
    return false;
  }
  // y
  if (lhs->y != rhs->y) {
    return false;
  }
  // yaw_deg
  if (lhs->yaw_deg != rhs->yaw_deg) {
    return false;
  }
  // rms
  if (lhs->rms != rhs->rms) {
    return false;
  }
  // inliers
  if (lhs->inliers != rhs->inliers) {
    return false;
  }
  // lambda_min
  if (lhs->lambda_min != rhs->lambda_min) {
    return false;
  }
  // region
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->region), &(rhs->region)))
  {
    return false;
  }
  return true;
}

bool
tr_dt35_pointlio__msg__Dt35Pose__copy(
  const tr_dt35_pointlio__msg__Dt35Pose * input,
  tr_dt35_pointlio__msg__Dt35Pose * output)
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
  // valid
  output->valid = input->valid;
  // reason
  if (!rosidl_runtime_c__String__copy(
      &(input->reason), &(output->reason)))
  {
    return false;
  }
  // yaw_fixed
  output->yaw_fixed = input->yaw_fixed;
  // x
  output->x = input->x;
  // y
  output->y = input->y;
  // yaw_deg
  output->yaw_deg = input->yaw_deg;
  // rms
  output->rms = input->rms;
  // inliers
  output->inliers = input->inliers;
  // lambda_min
  output->lambda_min = input->lambda_min;
  // region
  if (!rosidl_runtime_c__String__copy(
      &(input->region), &(output->region)))
  {
    return false;
  }
  return true;
}

tr_dt35_pointlio__msg__Dt35Pose *
tr_dt35_pointlio__msg__Dt35Pose__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__Dt35Pose * msg = (tr_dt35_pointlio__msg__Dt35Pose *)allocator.allocate(sizeof(tr_dt35_pointlio__msg__Dt35Pose), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(tr_dt35_pointlio__msg__Dt35Pose));
  bool success = tr_dt35_pointlio__msg__Dt35Pose__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
tr_dt35_pointlio__msg__Dt35Pose__destroy(tr_dt35_pointlio__msg__Dt35Pose * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    tr_dt35_pointlio__msg__Dt35Pose__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__init(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__Dt35Pose * data = NULL;

  if (size) {
    data = (tr_dt35_pointlio__msg__Dt35Pose *)allocator.zero_allocate(size, sizeof(tr_dt35_pointlio__msg__Dt35Pose), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = tr_dt35_pointlio__msg__Dt35Pose__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        tr_dt35_pointlio__msg__Dt35Pose__fini(&data[i - 1]);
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
tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array)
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
      tr_dt35_pointlio__msg__Dt35Pose__fini(&array->data[i]);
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

tr_dt35_pointlio__msg__Dt35Pose__Sequence *
tr_dt35_pointlio__msg__Dt35Pose__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  tr_dt35_pointlio__msg__Dt35Pose__Sequence * array = (tr_dt35_pointlio__msg__Dt35Pose__Sequence *)allocator.allocate(sizeof(tr_dt35_pointlio__msg__Dt35Pose__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = tr_dt35_pointlio__msg__Dt35Pose__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
tr_dt35_pointlio__msg__Dt35Pose__Sequence__destroy(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__are_equal(const tr_dt35_pointlio__msg__Dt35Pose__Sequence * lhs, const tr_dt35_pointlio__msg__Dt35Pose__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!tr_dt35_pointlio__msg__Dt35Pose__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__copy(
  const tr_dt35_pointlio__msg__Dt35Pose__Sequence * input,
  tr_dt35_pointlio__msg__Dt35Pose__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(tr_dt35_pointlio__msg__Dt35Pose);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    tr_dt35_pointlio__msg__Dt35Pose * data =
      (tr_dt35_pointlio__msg__Dt35Pose *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!tr_dt35_pointlio__msg__Dt35Pose__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          tr_dt35_pointlio__msg__Dt35Pose__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!tr_dt35_pointlio__msg__Dt35Pose__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
