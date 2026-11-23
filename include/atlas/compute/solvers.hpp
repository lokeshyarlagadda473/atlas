#pragma once

/// @file solvers.hpp
/// Iterative Krylov solvers for A x = b: Conjugate Gradient (symmetric
/// positive definite A) and restarted GMRES(m) (general nonsingular A).
///
/// Convergence: a solver stops when ||b - A x||_2 <= max(relative_tolerance
/// * ||b||_2, absolute_tolerance). If b == 0 the solution x = 0 is returned
/// immediately. Non-convergence is reported in SolverReport::status, not by
/// an exception; dimension errors throw AtlasError.

#include <cstddef>
#include <functional>
#include <span>
#include <string_view>
#include <vector>

#include "atlas/compute/dense.hpp"
#include "atlas/compute/sparse.hpp"

namespace atlas::compute {

/// Abstract square or rectangular linear operator y = A x.
class LinearOperator {
 public:
  virtual ~LinearOperator() = default;
  [[nodiscard]] virtual std::size_t rows() const = 0;
  [[nodiscard]] virtual std::size_t cols() const = 0;
  virtual void apply(const ExecutionPolicy& policy, std::span<const double> x,
                     std::span<double> y) const = 0;
};

/// Non-owning operator view of a CSR matrix (the matrix must outlive it).
class CsrOperator final : public LinearOperator {
 public:
  explicit CsrOperator(const CsrMatrix& a) : a_(&a) {}
  [[nodiscard]] std::size_t rows() const override { return a_->rows(); }
  [[nodiscard]] std::size_t cols() const override { return a_->cols(); }
  void apply(const ExecutionPolicy& policy, std::span<const double> x,
             std::span<double> y) const override {
    spmv(policy, *a_, x, y);
  }

 private:
  const CsrMatrix* a_;
};

/// Non-owning operator view of a dense matrix.
class DenseOperator final : public LinearOperator {
 public:
  explicit DenseOperator(const Matrix& a) : a_(&a) {}
  [[nodiscard]] std::size_t rows() const override { return a_->rows(); }
  [[nodiscard]] std::size_t cols() const override { return a_->cols(); }
  void apply(const ExecutionPolicy& policy, std::span<const double> x,
             std::span<double> y) const override {
    gemv(policy, *a_, x, y);
  }

 private:
  const Matrix* a_;
};

/// z = M^{-1} r.
class Preconditioner {
 public:
  virtual ~Preconditioner() = default;
  virtual void apply(const ExecutionPolicy& policy, std::span<const double> r,
                     std::span<double> z) const = 0;
};

/// Diagonal (Jacobi) preconditioner M = diag(A). Throws
/// AtlasError(invalid_argument) if any diagonal entry is zero.
class JacobiPreconditioner final : public Preconditioner {
 public:
  explicit JacobiPreconditioner(const CsrMatrix& a);
  void apply(const ExecutionPolicy& policy, std::span<const double> r,
             std::span<double> z) const override;

 private:
  std::vector<double> inverse_diagonal_;
};

struct SolverOptions {
  double relative_tolerance = 1e-8;
  double absolute_tolerance = 0.0;
  std::size_t max_iterations = 1000;
  /// GMRES restart length m (Krylov subspace dimension per cycle).
  std::size_t restart = 30;
  /// Store the residual norm after every iteration in SolverReport::history.
  bool record_history = true;
  /// Optional per-iteration callback: (iteration, residual norm estimate).
  std::function<void(std::size_t, double)> monitor;
};

enum class SolverStatus {
  converged,
  max_iterations_reached,
  /// The method cannot continue (e.g. CG on a matrix that is not positive
  /// definite, or a zero pivot in GMRES's Givens rotation).
  breakdown,
};

[[nodiscard]] std::string_view to_string(SolverStatus status) noexcept;

struct SolverReport {
  SolverStatus status = SolverStatus::max_iterations_reached;
  std::size_t iterations = 0;
  double initial_residual_norm = 0.0;
  /// True residual ||b - A x|| recomputed at exit.
  double residual_norm = 0.0;
  double rhs_norm = 0.0;
  std::vector<double> history;

  [[nodiscard]] bool converged() const noexcept { return status == SolverStatus::converged; }
  /// residual_norm / ||b|| (or residual_norm if b == 0).
  [[nodiscard]] double relative_residual() const noexcept {
    return rhs_norm > 0.0 ? residual_norm / rhs_norm : residual_norm;
  }
};

/// Preconditioned Conjugate Gradient. A must be symmetric positive definite
/// (and M, if given). x holds the initial guess on entry and the solution on
/// exit. Cost per iteration: one A-apply, one M-apply, 2 dots, 3 axpy-like.
SolverReport conjugate_gradient(const ExecutionPolicy& policy, const LinearOperator& a,
                                std::span<const double> b, std::span<double> x,
                                const SolverOptions& options = {},
                                const Preconditioner* preconditioner = nullptr);

/// Restarted GMRES(m) with modified Gram-Schmidt orthogonalization, Givens
/// rotations, and right preconditioning (so the monitored residual is the
/// true unpreconditioned residual in exact arithmetic). Memory: (m+1)
/// vectors of length n.
SolverReport gmres(const ExecutionPolicy& policy, const LinearOperator& a,
                   std::span<const double> b, std::span<double> x,
                   const SolverOptions& options = {},
                   const Preconditioner* preconditioner = nullptr);

/// ||b - A x||_2
[[nodiscard]] double residual_norm(const ExecutionPolicy& policy, const LinearOperator& a,
                                   std::span<const double> b, std::span<const double> x);

}  // namespace atlas::compute
