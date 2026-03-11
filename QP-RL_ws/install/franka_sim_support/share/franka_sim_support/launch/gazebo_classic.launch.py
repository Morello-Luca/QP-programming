import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import ExecuteProcess, RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch_ros.actions import Node
import xacro

def generate_launch_description():
    pkg_share = get_package_share_directory('franka_sim_support')
    
    # 1. Processa URDF
    xacro_file = os.path.join(pkg_share, 'urdf', 'franka_ros2.urdf.xacro')
    controller_config = os.path.join(pkg_share, 'config', 'franka_controllers.yaml')
    
    robot_description_config = xacro.process_file(
        xacro_file, 
        mappings={'config_file': controller_config}
    )
    robot_description = {'robot_description': robot_description_config.toxml()}

    # 2. Robot State Publisher
    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        parameters=[robot_description]
    )

    # 3. Lancia Gazebo Classic (Mondo vuoto)
    gazebo = ExecuteProcess(
        cmd=['gazebo', '--verbose', '-s', 'libgazebo_ros_init.so', '-s', 'libgazebo_ros_factory.so'],
        output='screen',
    )

    # 4. Spawn Entity
    # Nota: Per Gazebo Classic usiamo il nodo spawn_entity
    spawn_entity = Node(
        package='gazebo_ros',
        executable='spawn_entity.py',
        arguments=['-topic', '/robot_description', '-entity', 'franka'],
        output='screen'
    )

    # 5. Controllers
    joint_state_broadcaster = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['joint_state_broadcaster'],
        parameters=[controller_config],
        output='screen'
    )

    effort_controller = Node(
        package='controller_manager',
        executable='spawner',
        arguments=['effort_controller'],
        parameters=[controller_config],
        output='screen'
    )

    return LaunchDescription([
        robot_state_publisher,
        gazebo,
        spawn_entity,
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=spawn_entity,
                on_exit=[joint_state_broadcaster]
            )
        ),
        RegisterEventHandler(
            event_handler=OnProcessExit(
                target_action=joint_state_broadcaster,
                on_exit=[effort_controller]
            )
        )
    ])
