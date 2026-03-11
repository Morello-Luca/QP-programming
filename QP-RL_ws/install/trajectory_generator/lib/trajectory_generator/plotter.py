#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from trajectory_generator.msg import CartesianState
import matplotlib.pyplot as plt
import numpy as np

class Plotter(Node):
    def __init__(self):
        super().__init__('plotter')
        self.subscription = self.create_subscription(
            CartesianState, 'desired_state', self.listener_callback, 10)
        
        self.times = []
        
        # Position Storage
        self.pos_x, self.pos_y, self.pos_z = [], [], []
        
        # Velocity Magnitude
        self.vel_mag = []
        
        # Acceleration Magnitude
        self.acc_mag = []
        
        self.start_time = None
        self.finished = False
        
        self.get_logger().info("Plotter ready. Waiting for 3D movement...")

    def listener_callback(self, msg):
        if self.finished:
            return

        t = self.get_clock().now().nanoseconds / 1e9
        if self.start_time is None:
            self.start_time = t

        self.times.append(t - self.start_time)
        
        # Store Position
        self.pos_x.append(msg.pose.position.x)
        self.pos_y.append(msg.pose.position.y)
        self.pos_z.append(msg.pose.position.z)
        
        # Calculate Velocity Magnitude
        vx = msg.velocity.linear.x
        vy = msg.velocity.linear.y
        vz = msg.velocity.linear.z
        self.vel_mag.append(np.sqrt(vx**2 + vy**2 + vz**2))
        
        # Calculate Acceleration Magnitude
        ax = msg.acceleration.linear.x
        ay = msg.acceleration.linear.y
        az = msg.acceleration.linear.z
        self.acc_mag.append(np.sqrt(ax**2 + ay**2 + az**2))

        # Check if finished (velocity near zero and some time passed)
        if self.vel_mag[-1] < 0.001 and self.times[-1] > 0.5:
            self.get_logger().info("Movement finished. Generating plots...")
            self.finished = True
            self.generate_plot()

    def generate_plot(self):
        fig, axs = plt.subplots(2, 2, figsize=(12, 10))
        
        # 1. 3D Trajectory Path
        ax1 = fig.add_subplot(2, 2, 1, projection='3d')
        ax1.plot(self.pos_x, self.pos_y, self.pos_z, label='Path')
        ax1.scatter(self.pos_x[0], self.pos_y[0], self.pos_z[0], color='green', label='Start')
        ax1.scatter(self.pos_x[-1], self.pos_y[-1], self.pos_z[-1], color='red', label='End')
        ax1.set_title('3D Trajectory Path')
        ax1.set_xlabel('X [m]'); ax1.set_ylabel('Y [m]'); ax1.set_zlabel('Z [m]')
        ax1.legend()

        # 2. XYZ Position vs Time
        axs[0, 1].plot(self.times, self.pos_x, label='X')
        axs[0, 1].plot(self.times, self.pos_y, label='Y')
        axs[0, 1].plot(self.times, self.pos_z, label='Z')
        axs[0, 1].set_title('Position vs Time')
        axs[0, 1].set_xlabel('Time [s]'); axs[0, 1].set_ylabel('Position [m]')
        axs[0, 1].legend(); axs[0, 1].grid(True)

        # 3. Velocity Magnitude vs Time
        axs[1, 0].plot(self.times, self.vel_mag, color='orange')
        axs[1, 0].set_title('Linear Velocity Magnitude')
        axs[1, 0].set_xlabel('Time [s]'); axs[1, 0].set_ylabel('Speed [m/s]')
        axs[1, 0].grid(True)

        # 4. Acceleration Magnitude vs Time
        axs[1, 1].plot(self.times, self.acc_mag, color='red')
        axs[1, 1].set_title('Linear Acceleration Magnitude')
        axs[1, 1].set_xlabel('Time [s]'); axs[1, 1].set_ylabel('Accel [m/s^2]')
        axs[1, 1].grid(True)

        plt.tight_layout()
        plt.show()
        raise SystemExit(0)

def main(args=None):
    rclpy.init(args=args)
    node = Plotter()
    try:
        rclpy.spin(node)
    except SystemExit:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()
