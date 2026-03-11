Trajectory Generator Package (ROS 2 Humble)
1. Overview

This package generates smooth, time-optimal Cartesian trajectories for a robot end-effector. It calculates the path from a Start Pose (current robot state) to a Target Pose using a Quintic Polynomial (Poly5) interpolator.

Key Features:

    Smooth Motion: Guarantees continuous Position, Velocity, and Acceleration (zero velocity/acceleration at start and end).
    Dynamic Timing: Automatically calculates trajectory duration based on Cartesian distance, ensuring feasible speeds.
    Modular Design: Uses parameters for topic names, making it compatible with any robot (Franka, UR, KUKA, etc.) without code changes.
    Synchronized Output: Publishes Pose, Velocity, and Acceleration in a single custom message (CartesianState) for perfect timing.

2. Package Structure

The package contains three main components:

    Core Node (C++): The heavy lifter. It runs at high frequency (e.g., 1000Hz), handles the math (Poly5, SLERP), and publishes the trajectory.
    Dummy Robot (Python): A simulation utility. It pretends to be the robot hardware by echoing "Desired State" back to "Current State". Used only for testing.
    Plotter (Python): A visualization utility. It listens to the trajectory and generates plots (Position, Velocity, Acceleration) to verify smoothness.

3. File Manifest

    msg/CartesianState.msg: Defines the custom message containing Pose, Twist, and Accel.
    src/TrajectoryGeneratorNode.cpp: The main C++ source code.
    scripts/dummy_robot.py: Mock robot node for testing.
    scripts/plotter.py: Data visualizer node.
    launch/full_test.launch.py: Launch file to run the full simulation (Generator + Dummy + Plotter + Auto-Command).
    CMakeLists.txt & package.xml: Build configuration.

4. How to Build

    Navigate to your ROS 2 workspace root:

    cd ~/QP-RL_ws

    Build the package:

    colcon build --packages-select trajectory_generator

    Source the workspace:

    source install/setup.bash

5. How to Operate
A. The "One-Command" Test

This launches the trajectory generator, a fake robot, and a plotter, then automatically sends a target command.

ros2 launch trajectory_generator full_test.launch.py

 

What happens: 

    Nodes start up. 
    After 2 seconds, a target pose is published automatically. 
    The "robot" moves. 
    At the end of the motion, a Matplotlib window pops up showing the trajectory profile. 

B. Using with a Real Robot (or Simulation) 

To use this on a real system, you do not launch the full_test.launch.py. Instead, you create your own launch file or run the node directly, ensuring parameters match your robot's topics. 

Parameters to configure: 

     update_rate: Loop frequency (default: 1000 Hz).
     topic_current_state: The topic where the robot publishes its current Pose (Input).
     topic_target: The topic where you send the desired goal (Input).
     topic_output: The topic where the trajectory is published (Output).
     min_duration: Minimum time allowed for a movement (seconds).
     

Example Manual Launch: 
bash
 
  
ros2 run trajectory_generator traj_node --ros-args \
  -p topic_current_state:=/my_robot/pose \
  -p topic_output:=/my_robot/command_state
 
 
 
6. The Math Logic (For The Curious) 
Trajectory Generation (Poly5) 

The node uses a 5th-order polynomial to interpolate between Start and End. 

     Input: Start Position P0, End Position Pf, Duration T.
     Output: Position s(t), Velocity ds(t), Acceleration dds(t).
     Why Poly5? It ensures that velocity and acceleration are exactly zero at the beginning and end of the motion, preventing mechanical jerks.
     

Dynamic Duration Calculation 

Instead of a fixed time, the node calculates how long the move should take based on distance: 

    Calculate Euclidean distance D between Start and Target. 
    Calculate Duration T = max(min_duration, D * scale_factor).
         Note: In the current C++ code, the scale factor is hardcoded to 5.0 (line 108 of source). You can change this to make the robot faster or slower.
          

Orientation (SLERP) 

Orientation is interpolated using Spherical Linear Interpolation (SLERP). It finds the shortest rotation path between the start and end quaternion. 
7. Modifying the Code 

If you want to change the behavior, here is where to look: 

     

    Change Trajectory Speed:
    Open src/TrajectoryGeneratorNode.cpp. Find line ~108: 
    cpp
     
      

double T = std::max(min_T, dist * 5.0); 
 
 
 

Change 5.0 to a smaller number for faster movement, or larger for slower. 
 

Change Fixed Duration:
If you prefer a fixed time (e.g., always 5 seconds), modify the same line to: 
cpp
 
  

    double T = 5.0; 
     
     
     
     

    Add Custom Duration via Message:
    If you want to define duration in the target message, you can read the header.stamp field in cb_target_pose and use that as T. 
     

8. Dependencies 

Make sure these are installed: 

     ros-humble-rosidl-default-generators (For custom messages)
     libeigen3-dev (For C++ matrix math)
     python3-matplotlib (For the plotter)
     

Install dependencies via: 
sudo apt install ros-humble-rosidl-default-generators libeigen3-dev python3-matplotlib
