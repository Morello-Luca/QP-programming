#include <ros/ros.h>
#include "qp_test_controller/QPManager.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    ros::init(argc, argv, "qp_test_node");
    ros::NodeHandle nh;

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
    outfile.open("dati_test_qp.txt");
    
    if (!outfile.is_open()) {
        ROS_ERROR("Impossibile aprire il file per scrivere i dati!");
        return -1;
    }

    ROS_INFO("Inizio test di coerenza... Dati salvati in dati_test_qp.txt");

    ros::Rate rate(10); // 10 Hz per avere abbastanza punti nel grafico
    double t = 0.0;
    int campioni = 100; // Registriamo 10 secondi di dati

    for (int i = 0; i < campioni && ros::ok(); ++i) {
        if (qp.solve(P, q, A, l, u)) {
            Eigen::VectorXd sol = qp.getSolution();
            
            // Salva nel file: tempo | soluzione | limite | target_teorico
            // Scriviamo solo il primo giunto (sol(0)) perché gli altri sono identici
            outfile << t << " " << sol(0) << " " << 2.0 << " " << 100.0 << std::endl;
            
            if(i % 10 == 0) ROS_INFO("Tempo: %.1f s | Soluzione: %.4f", t, sol(0));
        }
        
        t += 0.1;
        rate.sleep();
    }

    outfile.close();
    ROS_INFO("Test completato. File dati_test_qp.txt generato.");
    return 0;
}