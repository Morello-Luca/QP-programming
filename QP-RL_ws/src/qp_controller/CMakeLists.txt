cmake_minimum_required(VERSION 3.8)
project(qp_controller)

# Impostazioni C++
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ==========================================
# 1. FETCH CONTENT
# ==========================================
include(FetchContent)

find_package(Eigen3 QUIET)
if(NOT Eigen3_FOUND)
  message(STATUS "Eigen3 non trovato, scaricamento...")
  FetchContent_Declare(eigen GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git GIT_TAG 3.4.0)
  FetchContent_MakeAvailable(eigen)
endif()

find_package(osqp QUIET)
if(NOT osqp_FOUND)
  message(STATUS "OSQP non trovato, scaricamento...")
  FetchContent_Declare(osqp GIT_REPOSITORY https://github.com/osqp/osqp.git GIT_TAG v0.6.3)
  set(OSQP_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(osqp)
  
  # --- FIX DEFINITIVO ---
  # Usiamo BUILD_INTERFACE per includere la cartella header.
  # Questo evita l'errore "prefixed in the build directory" 
  target_include_directories(osqpstatic INTERFACE
    $<BUILD_INTERFACE:${osqp_SOURCE_DIR}/include>
  )
endif()

# ==========================================
# 2. ROS 2 DEPENDENCIES
# ==========================================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)

# ==========================================
# 3. EXECUTABLES
# ==========================================

function(add_my_executable target_name src_file)
  add_executable(${target_name} ${src_file})

  target_include_directories(${target_name} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
    ${EIGEN3_INCLUDE_DIRS}
  )

  ament_target_dependencies(${target_name} "rclcpp")

  target_link_libraries(${target_name} 
    Eigen3::Eigen
    osqpstatic
  )
endfunction()

add_my_executable(qp_RealTimeExampleController src/qp_RealTimeExampleController.cpp)
add_my_executable(qp_test src/qp_test.cpp)

# ==========================================
# 4. INSTALL
# ==========================================
install(TARGETS 
qp_RealTimeExampleController
qp_test DESTINATION lib/${PROJECT_NAME})

ament_package()
