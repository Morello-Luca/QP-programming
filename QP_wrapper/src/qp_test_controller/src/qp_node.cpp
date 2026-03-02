#include <ros/ros.h>
#include "qp_test_controller/QPManager.hpp"
#include <chrono>

int main(int argc, char** argv) {
    ros::init(argc, argv, "qp_test_node");
    ros::NodeHandle nh;

    // Simuliamo il Franka: 7 variabili (coppie), 7 vincoli (limiti hardware)
    QPManager qp(7, 7);

    Eigen::MatrixXd P = Eigen::MatrixXd::Identity(7, 7);
    Eigen::VectorXd q_grad = Eigen::VectorXd::Zero(7);
    Eigen::MatrixXd A = Eigen::MatrixXd::Identity(7, 7);
    Eigen::VectorXd l = Eigen::VectorXd::Constant(7, -80.0);
    Eigen::VectorXd u = Eigen::VectorXd::Constant(7, 80.0);

    ros::Rate rate(1000); // 1 kHz
    while (ros::ok()) {
        auto start = std::chrono::high_resolution_clock::now();

        // Simuliamo un cambio di gradiente (obiettivo che si muove)
        q_grad.setRandom(); 

        if (qp.solve(P, q_grad, A, l, u)) {
            Eigen::VectorXd sol = qp.getSolution();
            auto end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> elapsed = end - start;

            ROS_INFO_THROTTLE(1, "Soluzione trovata in %.3f ms. Primo valore: %.2f", elapsed.count(), sol(0));
        } else {
            ROS_ERROR("Errore nel solver QP!");
        }

        rate.sleep();
    }
    return 0;
}
