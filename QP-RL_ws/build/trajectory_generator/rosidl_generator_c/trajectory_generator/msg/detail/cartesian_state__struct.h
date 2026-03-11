// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_H_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.h"
// Member 'velocity'
#include "geometry_msgs/msg/detail/twist__struct.h"
// Member 'acceleration'
#include "geometry_msgs/msg/detail/accel__struct.h"

/// Struct defined in msg/CartesianState in the package trajectory_generator.
typedef struct trajectory_generator__msg__CartesianState
{
  std_msgs__msg__Header header;
  /// Posizione e Orientamento
  geometry_msgs__msg__Pose pose;
  /// Velocità Lineare e Angolare
  geometry_msgs__msg__Twist velocity;
  /// Accelerazione Lineare e Angolare
  geometry_msgs__msg__Accel acceleration;
} trajectory_generator__msg__CartesianState;

// Struct for a sequence of trajectory_generator__msg__CartesianState.
typedef struct trajectory_generator__msg__CartesianState__Sequence
{
  trajectory_generator__msg__CartesianState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} trajectory_generator__msg__CartesianState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_H_
