from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        # 1. The Trajectory Generator Node
        Node(
            package='trajectory_generator',
            executable='traj_node',
            name='trajectory_generator',
            output='screen',
            parameters=[
                {'update_rate': 100},
                {'min_duration': 1.0},
                # Remap "topic_current_state" to "current_state" where DummyRobot publishes
                {'topic_current_state': 'current_state'},
                {'topic_target': 'target_pose'},
                {'topic_output': 'desired_state'}
            ]
        ),

        # 2. The Dummy Robot Node (Python)
        Node(
            package='trajectory_generator',
            executable='dummy_robot.py',
            name='dummy_robot',
            output='screen'
        )
    ])
