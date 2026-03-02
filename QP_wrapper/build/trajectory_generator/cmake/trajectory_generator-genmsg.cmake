# generated from genmsg/cmake/pkg-genmsg.cmake.em

message(STATUS "trajectory_generator: 1 messages, 0 services")

set(MSG_I_FLAGS "-Itrajectory_generator:/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg;-Istd_msgs:/opt/ros/noetic/share/std_msgs/cmake/../msg;-Igeometry_msgs:/opt/ros/noetic/share/geometry_msgs/cmake/../msg")

# Find all generators
find_package(gencpp REQUIRED)
find_package(geneus REQUIRED)
find_package(genlisp REQUIRED)
find_package(gennodejs REQUIRED)
find_package(genpy REQUIRED)

add_custom_target(trajectory_generator_generate_messages ALL)

# verify that message/service dependencies have not changed since configure



get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_custom_target(_trajectory_generator_generate_messages_check_deps_${_filename}
  COMMAND ${CATKIN_ENV} ${PYTHON_EXECUTABLE} ${GENMSG_CHECK_DEPS_SCRIPT} "trajectory_generator" "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" "geometry_msgs/Point:geometry_msgs/Quaternion:geometry_msgs/Twist:std_msgs/Header:geometry_msgs/Accel:geometry_msgs/Vector3:geometry_msgs/Pose"
)

#
#  langs = gencpp;geneus;genlisp;gennodejs;genpy
#

### Section generating for lang: gencpp
### Generating Messages
_generate_msg_cpp(trajectory_generator
  "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Twist.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Accel.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Vector3.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg"
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/trajectory_generator
)

### Generating Services

### Generating Module File
_generate_module_cpp(trajectory_generator
  ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/trajectory_generator
  "${ALL_GEN_OUTPUT_FILES_cpp}"
)

add_custom_target(trajectory_generator_generate_messages_cpp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_cpp}
)
add_dependencies(trajectory_generator_generate_messages trajectory_generator_generate_messages_cpp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_dependencies(trajectory_generator_generate_messages_cpp _trajectory_generator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(trajectory_generator_gencpp)
add_dependencies(trajectory_generator_gencpp trajectory_generator_generate_messages_cpp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS trajectory_generator_generate_messages_cpp)

### Section generating for lang: geneus
### Generating Messages
_generate_msg_eus(trajectory_generator
  "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Twist.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Accel.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Vector3.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg"
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/trajectory_generator
)

### Generating Services

### Generating Module File
_generate_module_eus(trajectory_generator
  ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/trajectory_generator
  "${ALL_GEN_OUTPUT_FILES_eus}"
)

add_custom_target(trajectory_generator_generate_messages_eus
  DEPENDS ${ALL_GEN_OUTPUT_FILES_eus}
)
add_dependencies(trajectory_generator_generate_messages trajectory_generator_generate_messages_eus)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_dependencies(trajectory_generator_generate_messages_eus _trajectory_generator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(trajectory_generator_geneus)
add_dependencies(trajectory_generator_geneus trajectory_generator_generate_messages_eus)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS trajectory_generator_generate_messages_eus)

### Section generating for lang: genlisp
### Generating Messages
_generate_msg_lisp(trajectory_generator
  "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Twist.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Accel.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Vector3.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg"
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/trajectory_generator
)

### Generating Services

### Generating Module File
_generate_module_lisp(trajectory_generator
  ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/trajectory_generator
  "${ALL_GEN_OUTPUT_FILES_lisp}"
)

add_custom_target(trajectory_generator_generate_messages_lisp
  DEPENDS ${ALL_GEN_OUTPUT_FILES_lisp}
)
add_dependencies(trajectory_generator_generate_messages trajectory_generator_generate_messages_lisp)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_dependencies(trajectory_generator_generate_messages_lisp _trajectory_generator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(trajectory_generator_genlisp)
add_dependencies(trajectory_generator_genlisp trajectory_generator_generate_messages_lisp)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS trajectory_generator_generate_messages_lisp)

### Section generating for lang: gennodejs
### Generating Messages
_generate_msg_nodejs(trajectory_generator
  "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Twist.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Accel.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Vector3.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg"
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/trajectory_generator
)

### Generating Services

### Generating Module File
_generate_module_nodejs(trajectory_generator
  ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/trajectory_generator
  "${ALL_GEN_OUTPUT_FILES_nodejs}"
)

add_custom_target(trajectory_generator_generate_messages_nodejs
  DEPENDS ${ALL_GEN_OUTPUT_FILES_nodejs}
)
add_dependencies(trajectory_generator_generate_messages trajectory_generator_generate_messages_nodejs)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_dependencies(trajectory_generator_generate_messages_nodejs _trajectory_generator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(trajectory_generator_gennodejs)
add_dependencies(trajectory_generator_gennodejs trajectory_generator_generate_messages_nodejs)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS trajectory_generator_generate_messages_nodejs)

### Section generating for lang: genpy
### Generating Messages
_generate_msg_py(trajectory_generator
  "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg"
  "${MSG_I_FLAGS}"
  "/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Point.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Quaternion.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Twist.msg;/opt/ros/noetic/share/std_msgs/cmake/../msg/Header.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Accel.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Vector3.msg;/opt/ros/noetic/share/geometry_msgs/cmake/../msg/Pose.msg"
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/trajectory_generator
)

### Generating Services

### Generating Module File
_generate_module_py(trajectory_generator
  ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/trajectory_generator
  "${ALL_GEN_OUTPUT_FILES_py}"
)

add_custom_target(trajectory_generator_generate_messages_py
  DEPENDS ${ALL_GEN_OUTPUT_FILES_py}
)
add_dependencies(trajectory_generator_generate_messages trajectory_generator_generate_messages_py)

# add dependencies to all check dependencies targets
get_filename_component(_filename "/home/luca/QP-programming/QP_wrapper/src/trajectory_generator/msg/CartesianState.msg" NAME_WE)
add_dependencies(trajectory_generator_generate_messages_py _trajectory_generator_generate_messages_check_deps_${_filename})

# target for backward compatibility
add_custom_target(trajectory_generator_genpy)
add_dependencies(trajectory_generator_genpy trajectory_generator_generate_messages_py)

# register target for catkin_package(EXPORTED_TARGETS)
list(APPEND ${PROJECT_NAME}_EXPORTED_TARGETS trajectory_generator_generate_messages_py)



if(gencpp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/trajectory_generator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gencpp_INSTALL_DIR}/trajectory_generator
    DESTINATION ${gencpp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_cpp)
  add_dependencies(trajectory_generator_generate_messages_cpp std_msgs_generate_messages_cpp)
endif()
if(TARGET geometry_msgs_generate_messages_cpp)
  add_dependencies(trajectory_generator_generate_messages_cpp geometry_msgs_generate_messages_cpp)
endif()

if(geneus_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/trajectory_generator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${geneus_INSTALL_DIR}/trajectory_generator
    DESTINATION ${geneus_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_eus)
  add_dependencies(trajectory_generator_generate_messages_eus std_msgs_generate_messages_eus)
endif()
if(TARGET geometry_msgs_generate_messages_eus)
  add_dependencies(trajectory_generator_generate_messages_eus geometry_msgs_generate_messages_eus)
endif()

if(genlisp_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/trajectory_generator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genlisp_INSTALL_DIR}/trajectory_generator
    DESTINATION ${genlisp_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_lisp)
  add_dependencies(trajectory_generator_generate_messages_lisp std_msgs_generate_messages_lisp)
endif()
if(TARGET geometry_msgs_generate_messages_lisp)
  add_dependencies(trajectory_generator_generate_messages_lisp geometry_msgs_generate_messages_lisp)
endif()

if(gennodejs_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/trajectory_generator)
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${gennodejs_INSTALL_DIR}/trajectory_generator
    DESTINATION ${gennodejs_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_nodejs)
  add_dependencies(trajectory_generator_generate_messages_nodejs std_msgs_generate_messages_nodejs)
endif()
if(TARGET geometry_msgs_generate_messages_nodejs)
  add_dependencies(trajectory_generator_generate_messages_nodejs geometry_msgs_generate_messages_nodejs)
endif()

if(genpy_INSTALL_DIR AND EXISTS ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/trajectory_generator)
  install(CODE "execute_process(COMMAND \"/usr/bin/python3\" -m compileall \"${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/trajectory_generator\")")
  # install generated code
  install(
    DIRECTORY ${CATKIN_DEVEL_PREFIX}/${genpy_INSTALL_DIR}/trajectory_generator
    DESTINATION ${genpy_INSTALL_DIR}
  )
endif()
if(TARGET std_msgs_generate_messages_py)
  add_dependencies(trajectory_generator_generate_messages_py std_msgs_generate_messages_py)
endif()
if(TARGET geometry_msgs_generate_messages_py)
  add_dependencies(trajectory_generator_generate_messages_py geometry_msgs_generate_messages_py)
endif()
