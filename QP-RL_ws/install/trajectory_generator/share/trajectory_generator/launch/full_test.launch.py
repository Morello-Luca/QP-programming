from launch import LaunchDescription
from launch.actions import ExecuteProcess, TimerAction
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        # 1. Trajectory Generator Node (C++)
        Node(
            package='trajectory_generator',
            executable='traj_node',
            name='trajectory_generator',
            output='screen',
            parameters=[
                {'update_rate': 500},
                {'min_duration': 1.0},
                {'topic_current_state': 'current_state'},
                {'topic_target': 'target_pose'},
                {'topic_output': 'desired_state'}
            ]
        ),

        # 2. Dummy Robot Node (Python)
        Node(
            package='trajectory_generator',
            executable='dummy_robot.py',
            name='dummy_robot',
            output='screen'
        ),

        # 3. Plotter Node (Python)
        Node(
            package='trajectory_generator',
            executable='plotter.py',
            name='plotter',
            output='screen'
        ),

        # 4. Delayed Command to send Target
        TimerAction(
            period=2.0,
            actions=[
                ExecuteProcess(
                    cmd=['ros2', 'topic', 'pub', '--once', 
                         '/target_pose', 
                         'geometry_msgs/msg/PoseStamped',
                         "{header: {frame_id: 'world'}, pose: {position: {x: 0.5, y: 0.2, z: 0.5}, orientation: {w: 1.0}}}"],
                    output='screen'
                )
            ]
        )
    ])
