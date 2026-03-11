cmake_minimum_required(VERSION 3.8)
project(trajectory_generator)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ==================================================
# 1. DEPENDENCIES
# ==================================================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(Eigen3 REQUIRED)

# --- Message Generation Dependencies ---
find_package(rosidl_default_generators REQUIRED)

# ==================================================
# 2. MESSAGE GENERATION
# ==================================================
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/CartesianState.msg"
  DEPENDENCIES std_msgs geometry_msgs
)

# ==================================================
# 3. C++ NODE EXECUTABLE
# ==================================================
add_executable(traj_node src/TrajectoryGeneratorNode.cpp)

target_include_directories(traj_node PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  ${EIGEN3_INCLUDE_DIRS}
)

ament_target_dependencies(traj_node
  rclcpp
  std_msgs
  geometry_msgs
)

# Install Python scripts
install(PROGRAMS
  scripts/dummy_robot.py
    scripts/plotter.py        # <--- AGGIUNGI QUESTO

  DESTINATION lib/${PROJECT_NAME}
)

# Install Launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

# ==================================================
# 4. CRITICAL FIX: DEPENDENCIES & INTERFACES
# ==================================================
# A. Wait for messages to be generated before compiling the node
add_dependencies(traj_node ${PROJECT_NAME})

# B. Link the generated C++ message code to the node executable
rosidl_target_interfaces(traj_node
  ${PROJECT_NAME} "rosidl_typesupport_cpp"
)

# ==================================================
# 5. INSTALL
# ==================================================
install(TARGETS traj_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
