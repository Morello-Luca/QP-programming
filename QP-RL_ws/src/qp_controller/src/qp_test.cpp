#include <rclcpp/rclcpp.hpp>
#include "qp_controller/QPManager.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    // 1. Inizializzazione ROS 2
    rclcpp::init(argc, argv);
    
    // 2. Creazione nodo (ROS 2 usa shared_ptr)
    auto node = rclcpp::Node::make_shared("qp_test_node");

    // Inizializziamo il manager (7 variabili, 7 vincoli)
    QPManager qp(7, 7);

    // Configurazione matrici
    Eigen::MatrixXd P = Eigen::MatrixXd::Identity(7, 7); 
    Eigen::VectorXd q = Eigen::VectorXd::Constant(7, -100.0); // Spinta verso +100
    Eigen::MatrixXd A = Eigen::MatrixXd::Identity(7, 7);
    Eigen::VectorXd l = Eigen::VectorXd::Constant(7, -80.0);
    Eigen::VectorXd u = Eigen::VectorXd::Constant(7, 2.0);   // Muro a 2.0

    // Apertura file per salvataggio dati
    std::ofstream outfile;
    // Nota: Il file verrà salvato nella cartella dove lanci il nodo (di solito root del workspace)
    outfile.open("dati_test_qp.txt");
    
    if (!outfile.is_open()) {
        RCLCPP_ERROR(node->get_logger(), "Impossibile aprire il file per scrivere i dati!");
        return -1;
    }

    RCLCPP_INFO(node->get_logger(), "Inizio test di coerenza... Dati salvati in dati_test_qp.txt");

    // ROS 2 usa rclcpp::Rate
    rclcpp::Rate rate(10); // 10 Hz
    double t = 0.0;
    int campioni = 100; 

    for (int i = 0; i < campioni && rclcpp::ok(); ++i) {
        if (qp.solve(P, q, A, l, u)) {
            Eigen::VectorXd sol = qp.getSolution();
            
            // Salva nel file
            outfile << t << " " << sol(0) << " " << 2.0 << " " << 100.0 << std::endl;
            
            // Logging periodico (ogni 10 cicli)
            if(i % 10 == 0) {
                RCLCPP_INFO(node->get_logger(), "Tempo: %.1f s | Soluzione: %.4f", t, sol(0));
            }
        }
        
        t += 0.1;
        rate.sleep();
    }

    outfile.close();
    RCLCPP_INFO(node->get_logger(), "Test completato. File dati_test_qp.txt generato.");
    
    // Shutdown pulito
    rclcpp::shutdown();
    return 0;
}
