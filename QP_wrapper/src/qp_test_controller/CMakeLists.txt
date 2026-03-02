cmake_minimum_required(VERSION 3.0.2)
project(qp_test_controller)

find_package(catkin REQUIRED COMPONENTS roscpp std_msgs)
find_package(Eigen3 REQUIRED)

# Se hai installato osqp tramite apt (ros-noetic-osqp) o sorgenti
find_path(OSQP_INCLUDE_DIR osqp.h PATH_SUFFIXES osqp)
find_library(OSQP_LIBRARY NAMES osqp)

## FONDAMENTALE: Registra il pacchetto catkin
catkin_package(
  INCLUDE_DIRS include
  LIBRARIES qp_test_controller
  CATKIN_DEPENDS roscpp std_msgs
)

## Include i path
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${EIGEN3_INCLUDE_DIRS}
  ${OSQP_INCLUDE_DIR}
)

## Crea l'eseguibile
add_executable(qp_node src/qp_node.cpp)
target_link_libraries(qp_node ${catkin_LIBRARIES} ${OSQP_LIBRARY})

add_executable(qp_test src/qp_test.cpp)
target_link_libraries(qp_test ${catkin_LIBRARIES} ${OSQP_LIBRARY})
