// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice
#include "trajectory_generator/msg/detail/cartesian_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `pose`
#include "geometry_msgs/msg/detail/pose__functions.h"
// Member `velocity`
#include "geometry_msgs/msg/detail/twist__functions.h"
// Member `acceleration`
#include "geometry_msgs/msg/detail/accel__functions.h"

bool
trajectory_generator__msg__CartesianState__init(trajectory_generator__msg__CartesianState * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    trajectory_generator__msg__CartesianState__fini(msg);
    return false;
  }
  // pose
  if (!geometry_msgs__msg__Pose__init(&msg->pose)) {
    trajectory_generator__msg__CartesianState__fini(msg);
    return false;
  }
  // velocity
  if (!geometry_msgs__msg__Twist__init(&msg->velocity)) {
    trajectory_generator__msg__CartesianState__fini(msg);
    return false;
  }
  // acceleration
  if (!geometry_msgs__msg__Accel__init(&msg->acceleration)) {
    trajectory_generator__msg__CartesianState__fini(msg);
    return false;
  }
  return true;
}

void
trajectory_generator__msg__CartesianState__fini(trajectory_generator__msg__CartesianState * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // pose
  geometry_msgs__msg__Pose__fini(&msg->pose);
  // velocity
  geometry_msgs__msg__Twist__fini(&msg->velocity);
  // acceleration
  geometry_msgs__msg__Accel__fini(&msg->acceleration);
}

bool
trajectory_generator__msg__CartesianState__are_equal(const trajectory_generator__msg__CartesianState * lhs, const trajectory_generator__msg__CartesianState * rhs)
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
  // pose
  if (!geometry_msgs__msg__Pose__are_equal(
      &(lhs->pose), &(rhs->pose)))
  {
    return false;
  }
  // velocity
  if (!geometry_msgs__msg__Twist__are_equal(
      &(lhs->velocity), &(rhs->velocity)))
  {
    return false;
  }
  // acceleration
  if (!geometry_msgs__msg__Accel__are_equal(
      &(lhs->acceleration), &(rhs->acceleration)))
  {
    return false;
  }
  return true;
}

bool
trajectory_generator__msg__CartesianState__copy(
  const trajectory_generator__msg__CartesianState * input,
  trajectory_generator__msg__CartesianState * output)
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
  // pose
  if (!geometry_msgs__msg__Pose__copy(
      &(input->pose), &(output->pose)))
  {
    return false;
  }
  // velocity
  if (!geometry_msgs__msg__Twist__copy(
      &(input->velocity), &(output->velocity)))
  {
    return false;
  }
  // acceleration
  if (!geometry_msgs__msg__Accel__copy(
      &(input->acceleration), &(output->acceleration)))
  {
    return false;
  }
  return true;
}

trajectory_generator__msg__CartesianState *
trajectory_generator__msg__CartesianState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  trajectory_generator__msg__CartesianState * msg = (trajectory_generator__msg__CartesianState *)allocator.allocate(sizeof(trajectory_generator__msg__CartesianState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(trajectory_generator__msg__CartesianState));
  bool success = trajectory_generator__msg__CartesianState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
trajectory_generator__msg__CartesianState__destroy(trajectory_generator__msg__CartesianState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    trajectory_generator__msg__CartesianState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
trajectory_generator__msg__CartesianState__Sequence__init(trajectory_generator__msg__CartesianState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  trajectory_generator__msg__CartesianState * data = NULL;

  if (size) {
    data = (trajectory_generator__msg__CartesianState *)allocator.zero_allocate(size, sizeof(trajectory_generator__msg__CartesianState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = trajectory_generator__msg__CartesianState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        trajectory_generator__msg__CartesianState__fini(&data[i - 1]);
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
trajectory_generator__msg__CartesianState__Sequence__fini(trajectory_generator__msg__CartesianState__Sequence * array)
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
      trajectory_generator__msg__CartesianState__fini(&array->data[i]);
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

trajectory_generator__msg__CartesianState__Sequence *
trajectory_generator__msg__CartesianState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  trajectory_generator__msg__CartesianState__Sequence * array = (trajectory_generator__msg__CartesianState__Sequence *)allocator.allocate(sizeof(trajectory_generator__msg__CartesianState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = trajectory_generator__msg__CartesianState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
trajectory_generator__msg__CartesianState__Sequence__destroy(trajectory_generator__msg__CartesianState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    trajectory_generator__msg__CartesianState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
trajectory_generator__msg__CartesianState__Sequence__are_equal(const trajectory_generator__msg__CartesianState__Sequence * lhs, const trajectory_generator__msg__CartesianState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!trajectory_generator__msg__CartesianState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
trajectory_generator__msg__CartesianState__Sequence__copy(
  const trajectory_generator__msg__CartesianState__Sequence * input,
  trajectory_generator__msg__CartesianState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(trajectory_generator__msg__CartesianState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    trajectory_generator__msg__CartesianState * data =
      (trajectory_generator__msg__CartesianState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!trajectory_generator__msg__CartesianState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          trajectory_generator__msg__CartesianState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!trajectory_generator__msg__CartesianState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
