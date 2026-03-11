// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "trajectory_generator/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "trajectory_generator/msg/detail/cartesian_state__struct.hpp"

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

#include "fastcdr/Cdr.h"

namespace trajectory_generator
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_trajectory_generator
cdr_serialize(
  const trajectory_generator::msg::CartesianState & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_trajectory_generator
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  trajectory_generator::msg::CartesianState & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_trajectory_generator
get_serialized_size(
  const trajectory_generator::msg::CartesianState & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_trajectory_generator
max_serialized_size_CartesianState(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace trajectory_generator

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_trajectory_generator
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, trajectory_generator, msg, CartesianState)();

#ifdef __cplusplus
}
#endif

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
