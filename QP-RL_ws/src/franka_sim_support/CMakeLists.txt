cmake_minimum_required(VERSION 3.8)
project(franka_sim_support)

find_package(ament_cmake REQUIRED)

# Installa solo launch e config.
# franka_description viene installato dal suo CMakeLists.txt separato.
# Installa i file URDF e Config
install(DIRECTORY urdf
  DESTINATION share/${PROJECT_NAME}
)

install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME}
)
install(DIRECTORY meshes
  DESTINATION share/${PROJECT_NAME}
)

install(DIRECTORY launch config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
