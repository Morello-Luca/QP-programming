import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, RegisterEventHandler, SetEnvironmentVariable
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
import xacro

def generate_launch_description():
    pkg_share = get_package_share_directory('franka_sim_support')
    
    # --- FIX 1: Percorsi Assoluti e Variabili d'ambiente ---
    # Percorso assoluto al file di configurazione controller
    controller_config = os.path.join(pkg_share, 'config', 'franka_controllers.yaml')
    
    # Imposta la variabile d'ambiente per aiutare Gazebo a trovare i plugin
    # Aggiunge il path di installazione di ROS al path dei plugin di Gazebo
    gazebo_plugin_path = SetEnvironmentVariable(
        'IGN_GAZEBO_SYSTEM_PLUGIN_PATH',
        '/opt/ros/humble/lib:' + os.environ.get('IGN_GAZEBO_SYSTEM_PLUGIN_PATH', '')
    )
    
    # Imposta la variabile d'ambiente per aiutare Gazebo a trovare le mesh (risolve model://)
    ign_resource_path = SetEnvironmentVariable(
        'IGN_GAZEBO_RESOURCE_PATH',
        pkg_share + ':' + os.environ.get('IGN_GAZEBO_RESOURCE_PATH', '')
    )

    # 1. Processa URDF
    xacro_file = os.path.join(pkg_share, 'urdf', 'franka_ros2.urdf.xacro')
    
    # Passiamo il percorso del config come argomento al xacro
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

    # 3. Gazebo Server
    pkg_ros_gz_sim = get_package_share_directory('ros_gz_sim')
    gz_sim = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(os.path.join(pkg_ros_gz_sim, 'launch', 'gz_sim.launch.py')),
        launch_arguments={'gz_args': 'empty.sdf -r'}.items(),
    )

    # 4. Spawn Entity
    spawn_entity = Node(
        package='ros_gz_sim',
        executable='create',
        arguments=['-topic', '/robot_description', '-name', 'franka'],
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
        # Applichiamo le variabili d'ambiente prima di lanciare Gazebo
        gazebo_plugin_path,
        ign_resource_path,
        robot_state_publisher,
        gz_sim,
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
