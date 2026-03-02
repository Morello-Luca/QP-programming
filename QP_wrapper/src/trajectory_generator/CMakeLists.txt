cmake_minimum_required(VERSION 3.0.2)
project(trajectory_generator)

# 1. Aggiungi message_generation
find_package(catkin REQUIRED COMPONENTS
  rospy
  std_msgs
  geometry_msgs
  nav_msgs
  franka_msgs        # Necessario per leggere i messaggi Franka
  message_generation # Aggiunto per messaggi custom
)

# 2. Definisci i messaggi
add_message_files(
  FILES
  CartesianState.msg
)

# 3. Genera i messaggi (dipendenze)
generate_messages(
  DEPENDENCIES
  std_msgs
  geometry_msgs
)

# 4. Catkin package
catkin_package(
  CATKIN_DEPENDS rospy std_msgs geometry_msgs nav_msgs franka_msgs message_runtime
)

# 5. Installa gli script Python
catkin_install_python(PROGRAMS
  scripts/trajectory_node.py
  DESTINATION ${CATKIN_PACKAGE_BIN_DESTINATION}
)

# 6. Installa i file launch
install(DIRECTORY launch/
  DESTINATION ${CATKIN_PACKAGE_SHARE_DESTINATION}/launch
)