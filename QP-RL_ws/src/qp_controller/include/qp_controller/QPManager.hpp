#ifndef QP_MANAGER_HPP
#define QP_MANAGER_HPP

#include <Eigen/Dense>
#include <Eigen/Sparse>
#include <osqp.h>
#include <cstring> 

class QPManager {
public:
    // Constructor: Allow enabling/disabling regularization
    QPManager(int n, int m, bool enable_regularization = true) 
        : n_(n), m_(m), enable_regularization_(enable_regularization) {
        
        settings = (OSQPSettings*)c_malloc(sizeof(OSQPSettings));
        data = (OSQPData*)c_malloc(sizeof(OSQPData));
        
        // Allocate memory for vectors (OSQP needs to own this memory)
        data->q = (c_float*)c_malloc(n_ * sizeof(c_float));
        data->l = (c_float*)c_malloc(m_ * sizeof(c_float));
        data->u = (c_float*)c_malloc(m_ * sizeof(c_float));
        
        if (settings) osqp_set_default_settings(settings);
        settings->verbose = 0;
        settings->warm_start = 1;
        settings->polish = 1; // Improves solution accuracy
    }

    ~QPManager() {
        if (work) osqp_cleanup(work);
        if (data) {
            if (data->q) c_free(data->q);
            if (data->l) c_free(data->l);
            if (data->u) c_free(data->u);
            c_free(data);
        }
        if (settings) c_free(settings);
    }

    // --- MAIN SOLVE FUNCTION (Dense Input) ---
    // Ideally used for initialization or small problems.
    // Handles Regularization + Triangular extraction automatically.
    bool solve(const Eigen::MatrixXd& P_dense_input, const Eigen::VectorXd& q_vec,
               const Eigen::MatrixXd& A_dense_input, const Eigen::VectorXd& l_vec, 
               const Eigen::VectorXd& u_vec) {
        
        // 1. Create a working copy of P
        Eigen::MatrixXd P_work = P_dense_input;

        // 2. Apply Regularization (Helper Logic)
        if (enable_regularization_) {
            P_work += 1e-6 * Eigen::MatrixXd::Identity(n_, n_);
        }

        // 3. Extract Upper Triangular Part (OSQP Requirement)
        // We only keep the upper triangle for the sparse conversion
        Eigen::MatrixXd P_upper = P_work.triangularView<Eigen::Upper>();
        
        // 4. Convert to Sparse
        P_sparse_cached_ = P_upper.sparseView();
        A_sparse_cached_ = A_dense_input.sparseView();

        // 5. Call the internal sparse solver
        return solveInternal(P_sparse_cached_, q_vec, A_sparse_cached_, l_vec, u_vec);
    }

    // --- EFFICIENT SOLVE FUNCTION (Sparse Input) ---
    // Use this in loops. Still handles Regularization + Triangular extraction.
    bool solve(const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& P_sparse_input, 
               const Eigen::VectorXd& q_vec,
               const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& A_sparse_input, 
               const Eigen::VectorXd& l_vec, 
               const Eigen::VectorXd& u_vec) {
        
        // 1. Convert Sparse to Dense for manipulation (Regularization/Triangular)
        // Note: For very large systems, this is expensive. But for 7-20 DoF robots, it's negligible.
        Eigen::MatrixXd P_dense_work = Eigen::MatrixXd(P_sparse_input);

        // 2. Apply Regularization
        if (enable_regularization_) {
            P_dense_work.diagonal().array() += 1e-6;
        }

        // 3. Extract Upper Triangular
        Eigen::MatrixXd P_upper = P_dense_work.triangularView<Eigen::Upper>();

        // 4. Update Cached Sparse Matrix
        P_sparse_cached_ = P_upper.sparseView();

        // 5. Call internal solver
        return solveInternal(P_sparse_cached_, q_vec, A_sparse_input, l_vec, u_vec);
    }

    Eigen::VectorXd getSolution() {
        if (!work) return Eigen::VectorXd::Zero(n_);
        return Eigen::Map<Eigen::VectorXd>(work->solution->x, n_);
    }

private:
    int n_, m_;
    bool enable_regularization_;
    
    OSQPWorkspace* work = nullptr;
    OSQPSettings* settings = nullptr;
    OSQPData* data = nullptr;

    // Cached sparse matrices to keep memory alive for OSQP pointers
    Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> P_sparse_cached_;
    Eigen::SparseMatrix<double, Eigen::ColMajor, c_int> A_sparse_cached_;

    // --- INTERNAL SOLVER CORE ---
    bool solveInternal(const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& P_sparse, 
                       const Eigen::VectorXd& q_vec,
                       const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& A_sparse, 
                       const Eigen::VectorXd& l_vec, 
                       const Eigen::VectorXd& u_vec) {
        
        if (!work) {
            // --- FIRST TIME SETUP ---
            data->n = n_; 
            data->m = m_;
            
            data->P = eigenToCsc(P_sparse);
            data->A = eigenToCsc(A_sparse);

            memcpy(data->q, q_vec.data(), n_ * sizeof(c_float));
            memcpy(data->l, l_vec.data(), m_ * sizeof(c_float));
            memcpy(data->u, u_vec.data(), m_ * sizeof(c_float));

            if (osqp_setup(&work, data, settings) != 0) {
                return false;
            }
        } else {
            // --- UPDATE ---
            memcpy(data->q, q_vec.data(), n_ * sizeof(c_float));
            memcpy(data->l, l_vec.data(), m_ * sizeof(c_float));
            memcpy(data->u, u_vec.data(), m_ * sizeof(c_float));
            
            // Update Matrices
            // Note: P_sparse must be kept in memory (cached) because OSQP points to it
            osqp_update_P(work, P_sparse.valuePtr(), NULL, P_sparse.nonZeros());
            osqp_update_A(work, A_sparse.valuePtr(), NULL, A_sparse.nonZeros());
        }

        return osqp_solve(work) == 0;
    }

    csc* eigenToCsc(const Eigen::SparseMatrix<double, Eigen::ColMajor, c_int>& mat) {
        return csc_matrix(mat.rows(), mat.cols(), mat.nonZeros(),
                          const_cast<c_float*>(mat.valuePtr()),
                          const_cast<c_int*>(mat.innerIndexPtr()),
                          const_cast<c_int*>(mat.outerIndexPtr()));
    }
};

#endif
