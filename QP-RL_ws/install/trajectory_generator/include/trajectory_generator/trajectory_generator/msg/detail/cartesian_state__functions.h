// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__FUNCTIONS_H_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "trajectory_generator/msg/rosidl_generator_c__visibility_control.h"

#include "trajectory_generator/msg/detail/cartesian_state__struct.h"

/// Initialize msg/CartesianState message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * trajectory_generator__msg__CartesianState
 * )) before or use
 * trajectory_generator__msg__CartesianState__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__init(trajectory_generator__msg__CartesianState * msg);

/// Finalize msg/CartesianState message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
void
trajectory_generator__msg__CartesianState__fini(trajectory_generator__msg__CartesianState * msg);

/// Create msg/CartesianState message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * trajectory_generator__msg__CartesianState__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
trajectory_generator__msg__CartesianState *
trajectory_generator__msg__CartesianState__create();

/// Destroy msg/CartesianState message.
/**
 * It calls
 * trajectory_generator__msg__CartesianState__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
void
trajectory_generator__msg__CartesianState__destroy(trajectory_generator__msg__CartesianState * msg);

/// Check for msg/CartesianState message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__are_equal(const trajectory_generator__msg__CartesianState * lhs, const trajectory_generator__msg__CartesianState * rhs);

/// Copy a msg/CartesianState message.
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
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__copy(
  const trajectory_generator__msg__CartesianState * input,
  trajectory_generator__msg__CartesianState * output);

/// Initialize array of msg/CartesianState messages.
/**
 * It allocates the memory for the number of elements and calls
 * trajectory_generator__msg__CartesianState__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__Sequence__init(trajectory_generator__msg__CartesianState__Sequence * array, size_t size);

/// Finalize array of msg/CartesianState messages.
/**
 * It calls
 * trajectory_generator__msg__CartesianState__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
void
trajectory_generator__msg__CartesianState__Sequence__fini(trajectory_generator__msg__CartesianState__Sequence * array);

/// Create array of msg/CartesianState messages.
/**
 * It allocates the memory for the array and calls
 * trajectory_generator__msg__CartesianState__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
trajectory_generator__msg__CartesianState__Sequence *
trajectory_generator__msg__CartesianState__Sequence__create(size_t size);

/// Destroy array of msg/CartesianState messages.
/**
 * It calls
 * trajectory_generator__msg__CartesianState__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
void
trajectory_generator__msg__CartesianState__Sequence__destroy(trajectory_generator__msg__CartesianState__Sequence * array);

/// Check for msg/CartesianState message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__Sequence__are_equal(const trajectory_generator__msg__CartesianState__Sequence * lhs, const trajectory_generator__msg__CartesianState__Sequence * rhs);

/// Copy an array of msg/CartesianState messages.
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
ROSIDL_GENERATOR_C_PUBLIC_trajectory_generator
bool
trajectory_generator__msg__CartesianState__Sequence__copy(
  const trajectory_generator__msg__CartesianState__Sequence * input,
  trajectory_generator__msg__CartesianState__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__FUNCTIONS_H_
