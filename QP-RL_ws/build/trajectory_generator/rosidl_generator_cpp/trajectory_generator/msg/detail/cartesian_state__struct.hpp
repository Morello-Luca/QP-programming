// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from trajectory_generator:msg/CartesianState.idl
// generated code does not contain a copyright notice

#ifndef TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_HPP_
#define TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.hpp"
// Member 'velocity'
#include "geometry_msgs/msg/detail/twist__struct.hpp"
// Member 'acceleration'
#include "geometry_msgs/msg/detail/accel__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__trajectory_generator__msg__CartesianState __attribute__((deprecated))
#else
# define DEPRECATED__trajectory_generator__msg__CartesianState __declspec(deprecated)
#endif

namespace trajectory_generator
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct CartesianState_
{
  using Type = CartesianState_<ContainerAllocator>;

  explicit CartesianState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    pose(_init),
    velocity(_init),
    acceleration(_init)
  {
    (void)_init;
  }

  explicit CartesianState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    pose(_alloc, _init),
    velocity(_alloc, _init),
    acceleration(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _pose_type =
    geometry_msgs::msg::Pose_<ContainerAllocator>;
  _pose_type pose;
  using _velocity_type =
    geometry_msgs::msg::Twist_<ContainerAllocator>;
  _velocity_type velocity;
  using _acceleration_type =
    geometry_msgs::msg::Accel_<ContainerAllocator>;
  _acceleration_type acceleration;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__pose(
    const geometry_msgs::msg::Pose_<ContainerAllocator> & _arg)
  {
    this->pose = _arg;
    return *this;
  }
  Type & set__velocity(
    const geometry_msgs::msg::Twist_<ContainerAllocator> & _arg)
  {
    this->velocity = _arg;
    return *this;
  }
  Type & set__acceleration(
    const geometry_msgs::msg::Accel_<ContainerAllocator> & _arg)
  {
    this->acceleration = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    trajectory_generator::msg::CartesianState_<ContainerAllocator> *;
  using ConstRawPtr =
    const trajectory_generator::msg::CartesianState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      trajectory_generator::msg::CartesianState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      trajectory_generator::msg::CartesianState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__trajectory_generator__msg__CartesianState
    std::shared_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__trajectory_generator__msg__CartesianState
    std::shared_ptr<trajectory_generator::msg::CartesianState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const CartesianState_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->pose != other.pose) {
      return false;
    }
    if (this->velocity != other.velocity) {
      return false;
    }
    if (this->acceleration != other.acceleration) {
      return false;
    }
    return true;
  }
  bool operator!=(const CartesianState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct CartesianState_

// alias to use template instance with default allocator
using CartesianState =
  trajectory_generator::msg::CartesianState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace trajectory_generator

#endif  // TRAJECTORY_GENERATOR__MSG__DETAIL__CARTESIAN_STATE__STRUCT_HPP_
