#ifndef QP_MANAGER_HPP
#define QP_MANAGER_HPP

#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <osqp/osqp.h>

class QPManager {
public:
    QPManager(int n, int m) : n_(n), m_(m) {
        settings = (OSQPSettings*)c_malloc(sizeof(OSQPSettings));
        data = (OSQPData*)c_malloc(sizeof(OSQPData));
        if (settings) osqp_set_default_settings(settings);
        settings->verbose = 0;
        settings->warm_start = 1;
    }

    ~QPManager() {
        if (work) osqp_cleanup(work);
        if (data) {
            if (data->A) c_free(data->A);
            if (data->P) c_free(data->P);
            c_free(data);
        }
        if (settings) c_free(settings);
    }

    bool solve(const Eigen::MatrixXd& P_dense, const Eigen::VectorXd& q_vec,
               const Eigen::MatrixXd& A_dense, const Eigen::VectorXd& l_vec, 
               const Eigen::VectorXd& u_vec) {
        
        Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> P_sparse = P_dense.sparseView();
Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> A_sparse = A_dense.sparseView();

        if (!work) {
            data->n = n_; data->m = m_;
            data->P = eigenToCsc(P_sparse);
            data->A = eigenToCsc(A_sparse);
            data->q = const_cast<double*>(q_vec.data());
            data->l = const_cast<double*>(l_vec.data());
            data->u = const_cast<double*>(u_vec.data());
            osqp_setup(&work, data, settings);
        } else {
            osqp_update_lin_cost(work, q_vec.data());
            osqp_update_lower_bound(work, l_vec.data());
            osqp_update_upper_bound(work, u_vec.data());
            osqp_update_P(work, P_sparse.valuePtr(), NULL, P_sparse.nonZeros());
            osqp_update_A(work, A_sparse.valuePtr(), NULL, A_sparse.nonZeros());
        }
        return osqp_solve(work) == 0;
    }

    Eigen::VectorXd getSolution() {
        return Eigen::Map<Eigen::VectorXd>(work->solution->x, n_);
    }

private:
    int n_, m_;
    OSQPWorkspace* work = nullptr;
    OSQPSettings* settings = nullptr;
    OSQPData* data = nullptr;

    csc* eigenToCsc(const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& mat) {
    return csc_matrix(mat.rows(), mat.cols(), mat.nonZeros(),
                      const_cast<c_float*>(mat.valuePtr()),
                      const_cast<c_int*>(mat.innerIndexPtr()),
                      const_cast<c_int*>(mat.outerIndexPtr()));
}
};

#endif
