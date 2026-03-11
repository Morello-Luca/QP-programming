#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from geometry_msgs.msg import PoseStamped
from trajectory_generator.msg import CartesianState

class DummyRobot(Node):
    def __init__(self):
        super().__init__('dummy_robot')
        
        # 1. Subscriber: Listens to the trajectory generator output
        self.sub = self.create_subscription(
            CartesianState, 
            'desired_state', 
            self.cmd_callback, 
            10
        )
        
        # 2. Publisher: Publishes back to the trajectory generator as "current state"
        self.pub = self.create_publisher(PoseStamped, 'current_state', 10)
        
        # 3. Initialize a "fake" starting position (0, 0, 0.5)
        self.current_pose = PoseStamped()
        self.current_pose.header.frame_id = "world"
        self.current_pose.pose.position.x = 0.0
        self.current_pose.pose.position.y = 0.0
        self.current_pose.pose.position.z = 0.5
        self.current_pose.pose.orientation.w = 1.0 # No rotation
        
        # Publish initial state once so the generator knows where we are
        self.timer = self.create_timer(0.1, self.initial_publish)

    def initial_publish(self):
        # Keep publishing initial state until we receive a command
        self.pub.publish(self.current_pose)

    def cmd_callback(self, msg: CartesianState):
        # "Move" the robot instantly to the desired state
        self.current_pose.header.stamp = self.get_clock().now().to_msg()
        self.current_pose.pose = msg.pose
        
        # Publish the new state back to the generator
        self.pub.publish(self.current_pose)

def main(args=None):
    rclpy.init(args=args)
    node = DummyRobot()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
