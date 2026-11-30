// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from tr_dt35_pointlio:msg/CalibStatus.idl
// generated code does not contain a copyright notice

#ifndef TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__FUNCTIONS_H_
#define TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "tr_dt35_pointlio/msg/rosidl_generator_c__visibility_control.h"

#include "tr_dt35_pointlio/msg/detail/calib_status__struct.h"

/// Initialize msg/CalibStatus message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * tr_dt35_pointlio__msg__CalibStatus
 * )) before or use
 * tr_dt35_pointlio__msg__CalibStatus__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__CalibStatus__init(tr_dt35_pointlio__msg__CalibStatus * msg);

/// Finalize msg/CalibStatus message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__CalibStatus__fini(tr_dt35_pointlio__msg__CalibStatus * msg);

/// Create msg/CalibStatus message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * tr_dt35_pointlio__msg__CalibStatus__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
tr_dt35_pointlio__msg__CalibStatus *
tr_dt35_pointlio__msg__CalibStatus__create();

/// Destroy msg/CalibStatus message.
/**
 * It calls
 * tr_dt35_pointlio__msg__CalibStatus__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__CalibStatus__destroy(tr_dt35_pointlio__msg__CalibStatus * msg);

/// Check for msg/CalibStatus message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__CalibStatus__are_equal(const tr_dt35_pointlio__msg__CalibStatus * lhs, const tr_dt35_pointlio__msg__CalibStatus * rhs);

/// Copy a msg/CalibStatus message.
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
tr_dt35_pointlio__msg__CalibStatus__copy(
  const tr_dt35_pointlio__msg__CalibStatus * input,
  tr_dt35_pointlio__msg__CalibStatus * output);

/// Initialize array of msg/CalibStatus messages.
/**
 * It allocates the memory for the number of elements and calls
 * tr_dt35_pointlio__msg__CalibStatus__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__CalibStatus__Sequence__init(tr_dt35_pointlio__msg__CalibStatus__Sequence * array, size_t size);

/// Finalize array of msg/CalibStatus messages.
/**
 * It calls
 * tr_dt35_pointlio__msg__CalibStatus__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__CalibStatus__Sequence__fini(tr_dt35_pointlio__msg__CalibStatus__Sequence * array);

/// Create array of msg/CalibStatus messages.
/**
 * It allocates the memory for the array and calls
 * tr_dt35_pointlio__msg__CalibStatus__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
tr_dt35_pointlio__msg__CalibStatus__Sequence *
tr_dt35_pointlio__msg__CalibStatus__Sequence__create(size_t size);

/// Destroy array of msg/CalibStatus messages.
/**
 * It calls
 * tr_dt35_pointlio__msg__CalibStatus__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
void
tr_dt35_pointlio__msg__CalibStatus__Sequence__destroy(tr_dt35_pointlio__msg__CalibStatus__Sequence * array);

/// Check for msg/CalibStatus message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_tr_dt35_pointlio
bool
tr_dt35_pointlio__msg__CalibStatus__Sequence__are_equal(const tr_dt35_pointlio__msg__CalibStatus__Sequence * lhs, const tr_dt35_pointlio__msg__CalibStatus__Sequence * rhs);

/// Copy an array of msg/CalibStatus messages.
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
tr_dt35_pointlio__msg__CalibStatus__Sequence__copy(
  const tr_dt35_pointlio__msg__CalibStatus__Sequence * input,
  tr_dt35_pointlio__msg__CalibStatus__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // TR_DT35_POINTLIO__MSG__DETAIL__CALIB_STATUS__FUNCTIONS_H_
