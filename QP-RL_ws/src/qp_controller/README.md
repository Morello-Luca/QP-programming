QP Controller

A lightweight, high-performance ROS 2 package for solving Quadratic Programming (QP) problems, specifically designed for real-time robotic control. It wraps the OSQP solver with an Eigen interface and handles dependency management automatically.
Features

    ROS 2 Native: Compatible with Humble, Iron, and Jazzy.
    Automatic Dependencies: Uses CMake FetchContent to automatically download and build OSQP and Eigen. No manual apt install required.
    Real-Time Safe: Includes efficient sparse matrix handling to minimize latency in control loops.
    Memory Safe: Properly manages memory allocation for input vectors, preventing crashes common in simple C-wrapper implementations.

Directory Structure
 

qp_controller/
├── CMakeLists.txt          # Build logic (auto-downloads OSQP/Eigen)
├── package.xml             # Package metadata
├── README.md               # This documentation file
├── include/
│   └── qp_controller/
│       └── QPManager.hpp   # Core solver wrapper class
└── src/
    ├── qp_node.cpp         # Template for a real-time control node
    └── qp_test.cpp         # Offline test script 
text
 
  

---

## Installation

1.  **Navigate to your workspace source folder:**
    ```bash
    cd ~/your_workspace/src
    ```

2.  **Clone or place the package folder there.**

3.  **Build the package:**
    ```bash
    cd ..
    colcon build --packages-select qp_controller
    ```
    *(Note: The first build may take a minute to download OSQP and Eigen.)*

4.  **Source the workspace:**
    ```bash
    source install/setup.bash
    ```

---

## Technical Explanation

### 1. The `QPManager` Class
This class wraps the C-library OSQP into a modern C++ object.

*   **Safety**: It allocates its own memory for constraint vectors (`l`, `u`) and cost vectors (`q`). This prevents segmentation faults that occur when passing temporary `const` Eigen vectors to the solver.
*   **Efficiency**: It supports `Eigen::SparseMatrix`. For real-time control, you should define your matrices as sparse once and update them, rather than converting dense matrices every loop iteration.

### 2. CMake `FetchContent`
The `CMakeLists.txt` automatically downloads the OSQP and Eigen libraries if they are not found on your system. This ensures the code compiles identically across different machines without requiring users to install system dependencies manually.

---

## Usage

### A. Basic Testing (Dense Matrices)
For simple tests or offline scripts, you can use dense matrices. Note that this performs a conversion to sparse internally, which is slower.

```cpp
#include "qp_controller/QPManager.hpp"

int main() {
    // 1. Initialize solver (7 variables, 7 constraints)
    QPManager qp(7, 7);

    // 2. Define problem
    Eigen::MatrixXd P = Eigen::MatrixXd::Identity(7, 7);
    Eigen::VectorXd q = Eigen::VectorXd::Constant(7, -1.0);
    Eigen::MatrixXd A = Eigen::MatrixXd::Identity(7, 7);
    Eigen::VectorXd l = Eigen::VectorXd::Constant(7, -10.0);
    Eigen::VectorXd u = Eigen::VectorXd::Constant(7, 10.0);

    // 3. Solve
    if (qp.solve(P, q, A, l, u)) {
        std::cout << "Solution: " << qp.getSolution().transpose() << std::endl;
    }
    return 0;
}
 
 
 
B. Real-Time Control (Recommended for Robots) 

For control loops running at high frequencies (e.g., 500Hz - 1kHz), you must use sparse matrices to avoid conversion overhead. 

Best Practice Implementation: 
cpp
 
  
#include <rclcpp/rclcpp.hpp>
#include "qp_controller/QPManager.hpp"

class RobotController : public rclcpp::Node {
public:
    RobotController() : Node("robot_controller"), qp_(7, 7) {
        // 1. Initialize Sparse Matrices ONCE during setup
        P_sparse_.resize(7, 7);
        P_sparse_.setIdentity();
        P_sparse_.makeCompressed(); // Critical for performance

        A_sparse_.resize(7, 7);
        A_sparse_.setIdentity();
        A_sparse_.makeCompressed();

        // 2. Create a timer (e.g., 100Hz control loop)
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(10),
            std::bind(&RobotController::controlLoop, this));
    }

private:
    void controlLoop() {
        // 1. Update vectors (costs and bounds) based on robot state
        Eigen::VectorXd q_vec = calculateCostVector(); 
        Eigen::VectorXd l_vec = calculateLowerBounds();
        Eigen::VectorXd u_vec = calculateUpperBounds();

        // 2. Solve using SPARSE overload (Fastest method)
        if (qp_.solve(P_sparse_, q_vec, A_sparse_, l_vec, u_vec)) {
            Eigen::VectorXd cmd = qp_.getSolution();
            // sendCommandToRobot(cmd);
        }
    }

    // Class Members
    QPManager qp_;
    Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> P_sparse_;
    Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> A_sparse_;
    rclcpp::TimerBase::SharedPtr timer_;
};
 
 
 
Running the Tests 

To verify the installation and functionality: 
bash
 
  
ros2 run qp_controller qp_test
 
 
 

This will generate a dati_test_qp.txt file in your current directory containing the solver output. 
Dependencies 

     ROS 2 (Humble or newer)
     C++17
     Git (required for CMake to fetch dependencies)
     
