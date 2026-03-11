// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__BUILDER_HPP_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "trajectory_generator/msg/detail/cartesian_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace trajectory_generator
{

namespace msg
{

namespace builder
{

class Init_CartesianState_acceleration
{
public:
  explicit Init_CartesianState_acceleration(::trajectory_generator::msg::CartesianState & msg)
  : msg_(msg)
  {}
  ::trajectory_generator::msg::CartesianState acceleration(::trajectory_generator::msg::CartesianState::_acceleration_type arg)
  {
    msg_.acceleration = std::move(arg);
    return std::move(msg_);
  }

private:
  ::trajectory_generator::msg::CartesianState msg_;
};

class Init_CartesianState_velocity
{
public:
  explicit Init_CartesianState_velocity(::trajectory_generator::msg::CartesianState & msg)
  : msg_(msg)
  {}
  Init_CartesianState_acceleration velocity(::trajectory_generator::msg::CartesianState::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return Init_CartesianState_acceleration(msg_);
  }

private:
  ::trajectory_generator::msg::CartesianState msg_;
};

class Init_CartesianState_pose
{
public:
  explicit Init_CartesianState_pose(::trajectory_generator::msg::CartesianState & msg)
  : msg_(msg)
  {}
  Init_CartesianState_velocity pose(::trajectory_generator::msg::CartesianState::_pose_type arg)
  {
    msg_.pose = std::move(arg);
    return Init_CartesianState_velocity(msg_);
  }

private:
  ::trajectory_generator::msg::CartesianState msg_;
};

class Init_CartesianState_header
{
public:
  Init_CartesianState_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_CartesianState_pose header(::trajectory_generator::msg::CartesianState::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_CartesianState_pose(msg_);
  }

private:
  ::trajectory_generator::msg::CartesianState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::trajectory_generator::msg::CartesianState>()
{
  return trajectory_generator::msg::builder::Init_CartesianState_header();
}

}  // namespace trajectory_generator

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__BUILDER_HPP_
