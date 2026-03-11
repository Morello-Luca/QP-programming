#include <rclcpp/rclcpp.hpp>
#include "qp_controller/QPManager.hpp"
#include <Eigen/Dense>
#include <Eigen/Sparse>

class RealTimeQPController : public rclcpp::Node {
public:
    RealTimeQPController() : Node("realtime_qp_controller"), qp_solver_(N_DOFS, M_CONSTRAINTS) {
        // 1. Initialize Parameters (Stiffness, Damping, Limits)
        // Impedance Stiffness (Diagonal matrix)
        K_impedance_.setIdentity(6, 6);
        K_impedance_.diagonal() << 200.0, 200.0, 200.0, 50.0, 50.0, 50.0; // Translational/Rotational stiffness

        // Joint Limits (Example for 7-DOF robot)
        q_min_.resize(N_DOFS); q_max_.resize(N_DOFS);
        q_min_ << -2.8973, -1.7628, -2.8973, -3.0718, -2.8973, -0.0175, -2.8973;
        q_max_ <<  2.8973,  1.7628,  2.8973, -0.0698,  2.8973,  3.7525,  2.8973;

        // 2. Initialize Sparse Matrices Structure
        // A is Identity for joint limits (x == q)
        A_sparse_.resize(N_DOFS, N_DOFS);
        A_sparse_.setIdentity();
        A_sparse_.makeCompressed(); 

        // 3. Setup Timer (1kHz control loop)
        timer_ = this->create_wall_timer(
            std::chrono::microseconds(1000), 
            std::bind(&RealTimeQPController::controlLoop, this));
            
        RCLCPP_INFO(this->get_logger(), "Real-Time QP Controller Initialized.");
    }

private:
    void controlLoop() {
        // --- STEP 1: Get Robot State (Simulated) ---
        Eigen::VectorXd q_current = Eigen::VectorXd::Random(N_DOFS); 
        Eigen::MatrixXd J = getJacobian(q_current); // 6x7 Matrix
        
        // Calculate Task Error
        Eigen::VectorXd error_task = Eigen::VectorXd::Random(6); 
        
        // --- STEP 2: Formulate QP Matrices ---
        
        // Cost Matrix P = J^T * K * J
        // The QPManager wrapper handles regularization and triangular extraction automatically!
        Eigen::MatrixXd P = J.transpose() * K_impedance_ * J;
        
        // Cost Vector q = -J^T * K * error
        Eigen::VectorXd q_vec = -J.transpose() * K_impedance_ * error_task;

        // Constraint Vectors (Joint Limits)
        Eigen::VectorXd l_vec = q_min_;
        Eigen::VectorXd u_vec = q_max_;

        // --- STEP 3: Solve QP ---
        // Pass Dense P directly. The wrapper handles the conversion to Sparse.
        bool success = qp_solver_.solve(P, q_vec, A_sparse_, l_vec, u_vec);

        if (success) {
            Eigen::VectorXd joint_velocities = qp_solver_.getSolution();
            // Send command to robot...
            RCLCPP_INFO(this->get_logger(), "Solution norm: %.4f", joint_velocities.norm());
        } else {
            RCLCPP_WARN(this->get_logger(), "QP Solver failed!");
        }
    }

    // Mock function to simulate a Jacobian calculation
    Eigen::MatrixXd getJacobian(const Eigen::VectorXd& /*q*/) {
        // Returns a 6x7 random Jacobian for demonstration
        return Eigen::MatrixXd::Random(6, N_DOFS);
    }

    // --- MEMBERS ---
    const int N_DOFS = 7;   // Robot Joints
    const int M_CONSTRAINTS = 7; // Constraints (usually Joint Limits)

    QPManager qp_solver_;
    Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> A_sparse_;
    
    Eigen::MatrixXd K_impedance_;
    Eigen::VectorXd q_min_, q_max_;
    
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<RealTimeQPController>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
