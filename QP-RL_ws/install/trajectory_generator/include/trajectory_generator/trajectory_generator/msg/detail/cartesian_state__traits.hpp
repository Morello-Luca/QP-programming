// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__TRAITS_HPP_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "trajectory_generator/msg/detail/cartesian_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__traits.hpp"
// Member 'velocity'
#include "geometry_msgs/msg/detail/twist__traits.hpp"
// Member 'acceleration'
#include "geometry_msgs/msg/detail/accel__traits.hpp"

namespace trajectory_generator
{

namespace msg
{

inline void to_flow_style_yaml(
  const CartesianState & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: pose
  {
    out << "pose: ";
    to_flow_style_yaml(msg.pose, out);
    out << ", ";
  }

  // member: velocity
  {
    out << "velocity: ";
    to_flow_style_yaml(msg.velocity, out);
    out << ", ";
  }

  // member: acceleration
  {
    out << "acceleration: ";
    to_flow_style_yaml(msg.acceleration, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const CartesianState & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: pose
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pose:\n";
    to_block_style_yaml(msg.pose, out, indentation + 2);
  }

  // member: velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "velocity:\n";
    to_block_style_yaml(msg.velocity, out, indentation + 2);
  }

  // member: acceleration
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "acceleration:\n";
    to_block_style_yaml(msg.acceleration, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const CartesianState & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace trajectory_generator

namespace rosidl_generator_traits
{

[[deprecated("use trajectory_generator::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const trajectory_generator::msg::CartesianState & msg,
  std::ostream & out, size_t indentation = 0)
{
  trajectory_generator::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use trajectory_generator::msg::to_yaml() instead")]]
inline std::string to_yaml(const trajectory_generator::msg::CartesianState & msg)
{
  return trajectory_generator::msg::to_yaml(msg);
}

template<>
inline const char * data_type<trajectory_generator::msg::CartesianState>()
{
  return "trajectory_generator::msg::CartesianState";
}

template<>
inline const char * name<trajectory_generator::msg::CartesianState>()
{
  return "trajectory_generator/msg/CartesianState";
}

template<>
struct has_fixed_size<trajectory_generator::msg::CartesianState>
  : std::integral_constant<bool, has_fixed_size<geometry_msgs::msg::Accel>::value && has_fixed_size<geometry_msgs::msg::Pose>::value && has_fixed_size<geometry_msgs::msg::Twist>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<trajectory_generator::msg::CartesianState>
  : std::integral_constant<bool, has_bounded_size<geometry_msgs::msg::Accel>::value && has_bounded_size<geometry_msgs::msg::Pose>::value && has_bounded_size<geometry_msgs::msg::Twist>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<trajectory_generator::msg::CartesianState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__TRAITS_HPP_
