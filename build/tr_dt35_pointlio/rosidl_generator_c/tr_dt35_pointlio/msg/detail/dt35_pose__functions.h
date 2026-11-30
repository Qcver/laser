// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from tr_dt35_pointlio:msg/Dt35Pose.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__FUNCTIONS_H_
#define TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "tr_dt35_pointlio/msg/rosidl_generator_c__visibility_control.h"

#include "tr_dt35_pointlio/msg/detail/dt35_pose__struct.h"

/// Initialize msg/Dt35Pose message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * tr_dt35_pointlio__msg__Dt35Pose
 * )) before or use
 * tr_dt35_pointlio__msg__Dt35Pose__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__init(tr_dt35_pointlio__msg__Dt35Pose * msg);

/// Finalize msg/Dt35Pose message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__Dt35Pose__fini(tr_dt35_pointlio__msg__Dt35Pose * msg);

/// Create msg/Dt35Pose message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * tr_dt35_pointlio__msg__Dt35Pose__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
tr_dt35_pointlio__msg__Dt35Pose *
tr_dt35_pointlio__msg__Dt35Pose__create();

/// Destroy msg/Dt35Pose message.
/**
 * It calls
 * tr_dt35_pointlio__msg__Dt35Pose__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__Dt35Pose__destroy(tr_dt35_pointlio__msg__Dt35Pose * msg);

/// Check for msg/Dt35Pose message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__are_equal(const tr_dt35_pointlio__msg__Dt35Pose * lhs, const tr_dt35_pointlio__msg__Dt35Pose * rhs);

/// Copy a msg/Dt35Pose message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__copy(
  const tr_dt35_pointlio__msg__Dt35Pose * input,
  tr_dt35_pointlio__msg__Dt35Pose * output);

/// Initialize array of msg/Dt35Pose messages.
/**
 * It allocates the memory for the number of elements and calls
 * tr_dt35_pointlio__msg__Dt35Pose__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__init(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array, size_t size);

/// Finalize array of msg/Dt35Pose messages.
/**
 * It calls
 * tr_dt35_pointlio__msg__Dt35Pose__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array);

/// Create array of msg/Dt35Pose messages.
/**
 * It allocates the memory for the array and calls
 * tr_dt35_pointlio__msg__Dt35Pose__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
tr_dt35_pointlio__msg__Dt35Pose__Sequence *
tr_dt35_pointlio__msg__Dt35Pose__Sequence__create(size_t size);

/// Destroy array of msg/Dt35Pose messages.
/**
 * It calls
 * tr_dt35_pointlio__msg__Dt35Pose__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__Dt35Pose__Sequence__destroy(tr_dt35_pointlio__msg__Dt35Pose__Sequence * array);

/// Check for msg/Dt35Pose message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__are_equal(const tr_dt35_pointlio__msg__Dt35Pose__Sequence * lhs, const tr_dt35_pointlio__msg__Dt35Pose__Sequence * rhs);

/// Copy an array of msg/Dt35Pose messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__Dt35Pose__Sequence__copy(
  const tr_dt35_pointlio__msg__Dt35Pose__Sequence * input,
  tr_dt35_pointlio__msg__Dt35Pose__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__DT35_POSE__FUNCTIONS_H_
