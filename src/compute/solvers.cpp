#include "atlas/compute/solvers.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

#include "atlas/core/error.hpp"

namespace atlas::compute {

std::string_view to_string(SolverStatus status) noexcept {
  switch (status) {
    case SolverStatus::converged:
      return "converged";
    case SolverStatus::max_iterations_reached:
      return "max_iterations_reached";
    case SolverStatus::breakdown:
      return "breakdown";
  }
  return "unknown";
}

JacobiPreconditioner::JacobiPreconditioner(const CsrMatrix& a) {
  require(a.rows() == a.cols(), ErrorCode::invalid_argument, "Jacobi: matrix must be square");
  inverse_diagonal_ = a.diagonal();
  for (double& d : inverse_diagonal_) {
    require(d != 0.0, ErrorCode::invalid_argument, "Jacobi: zero diagonal entry");
    d = 1.0 / d;
  }
}

void JacobiPreconditioner::apply(const ExecutionPolicy& policy, std::span<const double> r,
                                 std::span<double> z) const {
  require(r.size() == inverse_diagonal_.size() && z.size() == r.size(),
          ErrorCode::dimension_mismatch, "Jacobi: vector length mismatch");
  runtime::parallel_for_range(policy, 0, r.size(), [&](std::size_t b, std::size_t e) {
    for (std::size_t i = b; i < e; ++i) {
      z[i] = inverse_diagonal_[i] * r[i];
    }
  });
}

namespace {

void check_system(const LinearOperator& a, std::span<const double> b, std::span<double> x,
                  const SolverOptions& options) {
  require(a.rows() == a.cols(), ErrorCode::invalid_argument, "solver: operator must be square");
  require(b.size() == a.rows() && x.size() == a.cols(), ErrorCode::dimension_mismatch,
          "solver: b and x must match the operator dimension");
  require(options.relative_tolerance >= 0.0 && options.absolute_tolerance >= 0.0,
          ErrorCode::invalid_argument, "solver: tolerances must be non-negative");
}

void record(SolverReport& report, const SolverOptions& options, std::size_t iteration,
            double residual) {
  if (options.record_history) {
    report.history.push_back(residual);
  }
  if (options.monitor) {
    options.monitor(iteration, residual);
  }
}

}  // namespace

double residual_norm(const ExecutionPolicy& policy, const LinearOperator& a,
                     std::span<const double> b, std::span<const double> x) {
  Vector r(b.size());
  a.apply(policy, x, r);
  runtime::parallel_for_range(policy, 0, r.size(), [&](std::size_t lo, std::size_t hi) {
    for (std::size_t i = lo; i < hi; ++i) {
      r[i] = b[i] - r[i];
    }
  });
  return norm2(policy, r);
}

SolverReport conjugate_gradient(const ExecutionPolicy& policy, const LinearOperator& a,
                                std::span<const double> b, std::span<double> x,
                                const SolverOptions& options, const Preconditioner* m) {
  check_system(a, b, x, options);
  const std::size_t n = b.size();
  SolverReport report;
  report.rhs_norm = norm2(policy, b);
  if (!std::isfinite(report.rhs_norm)) {
    report.status = SolverStatus::breakdown;  // NaN/Inf in the right-hand side
    report.residual_norm = report.rhs_norm;
    return report;
  }
  if (report.rhs_norm == 0.0) {
    fill(policy, x, 0.0);
    report.status = SolverStatus::converged;
    return report;
  }
  const double target =
      std::max(options.relative_tolerance * report.rhs_norm, options.absolute_tolerance);

  Vector r(n), z(n), p(n), ap(n);
  a.apply(policy, x, r);
  runtime::parallel_for_range(policy, 0, n, [&](std::size_t lo, std::size_t hi) {
    for (std::size_t i = lo; i < hi; ++i) {
      r[i] = b[i] - r[i];
    }
  });
  double rnorm = norm2(policy, r);
  report.initial_residual_norm = rnorm;
  record(report, options, 0, rnorm);
  if (!std::isfinite(rnorm)) {
    report.status = SolverStatus::breakdown;  // non-finite operator output or initial guess
    report.residual_norm = rnorm;
    return report;
  }
  if (rnorm <= target) {
    report.status = SolverStatus::converged;
    report.residual_norm = rnorm;
    return report;
  }

  if (m != nullptr) {
    m->apply(policy, r, z);
  } else {
    copy(policy, r, z);
  }
  copy(policy, z, p);
  double rz = dot(policy, r, z);

  report.status = SolverStatus::max_iterations_reached;
  for (std::size_t k = 1; k <= options.max_iterations; ++k) {
    a.apply(policy, p, ap);
    const double pap = dot(policy, p, ap);
    if (!(pap > 0.0) || !std::isfinite(pap)) {
      report.status = SolverStatus::breakdown;  // A not SPD (or NaN)
      break;
    }
    const double alpha = rz / pap;
    axpy(policy, alpha, p, x);
    axpy(policy, -alpha, ap, r);
    rnorm = norm2(policy, r);
    report.iterations = k;
    record(report, options, k, rnorm);
    if (rnorm <= target) {
      report.status = SolverStatus::converged;
      break;
    }
    if (m != nullptr) {
      m->apply(policy, r, z);
    } else {
      copy(policy, r, z);
    }
    const double rz_new = dot(policy, r, z);
    if (rz == 0.0) {
      report.status = SolverStatus::breakdown;
      break;
    }
    const double beta = rz_new / rz;
    rz = rz_new;
    xpby(policy, z, beta, p);  // p = z + beta p
  }
  // Report the true residual, not the recursively updated one.
  report.residual_norm = residual_norm(policy, a, b, x);
  if (report.status == SolverStatus::converged && report.residual_norm > target) {
    // Recurrence drift: the updated residual met the target but the true one
    // did not. Report honestly.
    report.status = SolverStatus::max_iterations_reached;
  }
  return report;
}

SolverReport gmres(const ExecutionPolicy& policy, const LinearOperator& a,
                   std::span<const double> b, std::span<double> x, const SolverOptions& options,
                   const Preconditioner* m) {
  check_system(a, b, x, options);
  require(options.restart > 0, ErrorCode::invalid_argument, "gmres: restart must be positive");
  const std::size_t n = b.size();
  const std::size_t restart = std::min(options.restart, std::max<std::size_t>(n, 1));
  SolverReport report;
  report.rhs_norm = norm2(policy, b);
  if (!std::isfinite(report.rhs_norm)) {
    report.status = SolverStatus::breakdown;  // NaN/Inf in the right-hand side
    report.residual_norm = report.rhs_norm;
    return report;
  }
  if (report.rhs_norm == 0.0) {
    fill(policy, x, 0.0);
    report.status = SolverStatus::converged;
    return report;
  }
  const double target =
      std::max(options.relative_tolerance * report.rhs_norm, options.absolute_tolerance);

  std::vector<Vector> v(restart + 1, Vector(n));
  // h is (restart+1) x restart, column-major by Arnoldi step: h[j][i].
  std::vector<std::vector<double>> h(restart, std::vector<double>(restart + 1, 0.0));
  std::vector<double> cs(restart), sn(restart), g(restart + 1), y(restart);
  Vector w(n), z(n), r(n);

  auto compute_residual = [&]() {
    a.apply(policy, x, r);
    runtime::parallel_for_range(policy, 0, n, [&](std::size_t lo, std::size_t hi) {
      for (std::size_t i = lo; i < hi; ++i) {
        r[i] = b[i] - r[i];
      }
    });
    return norm2(policy, r);
  };

  double beta = compute_residual();
  report.initial_residual_norm = beta;
  record(report, options, 0, beta);
  if (!std::isfinite(beta)) {
    report.status = SolverStatus::breakdown;  // non-finite operator output or initial guess
    report.residual_norm = beta;
    return report;
  }
  report.status = SolverStatus::max_iterations_reached;
  if (beta <= target) {
    report.status = SolverStatus::converged;
  }

  std::size_t total = 0;
  while (report.status != SolverStatus::converged && total < options.max_iterations) {
    // v0 = r / beta
    for (std::size_t i = 0; i < n; ++i) {
      v[0][i] = r[i] / beta;
    }
    std::fill(g.begin(), g.end(), 0.0);
    g[0] = beta;
    std::size_t k = 0;  // number of Arnoldi steps completed this cycle
    bool breakdown = false;
    bool happy = false;
    for (std::size_t j = 0; j < restart && total < options.max_iterations; ++j) {
      // w = A M^{-1} v_j
      if (m != nullptr) {
        m->apply(policy, v[j], z);
        a.apply(policy, z, w);
      } else {
        a.apply(policy, v[j], w);
      }
      // Modified Gram-Schmidt.
      for (std::size_t i = 0; i <= j; ++i) {
        h[j][i] = dot(policy, w, v[i]);
        axpy(policy, -h[j][i], v[i], w);
      }
      h[j][j + 1] = norm2(policy, w);
      const double hnorm_tol = 1e-14 * std::max(1.0, std::abs(h[j][j]));
      happy = h[j][j + 1] <= hnorm_tol;
      if (!happy) {
        for (std::size_t i = 0; i < n; ++i) {
          v[j + 1][i] = w[i] / h[j][j + 1];
        }
      }
      // Apply previous Givens rotations to the new column.
      for (std::size_t i = 0; i < j; ++i) {
        const double t = cs[i] * h[j][i] + sn[i] * h[j][i + 1];
        h[j][i + 1] = -sn[i] * h[j][i] + cs[i] * h[j][i + 1];
        h[j][i] = t;
      }
      const double denom = std::hypot(h[j][j], h[j][j + 1]);
      if (denom == 0.0 || !std::isfinite(denom)) {
        breakdown = true;
        break;
      }
      cs[j] = h[j][j] / denom;
      sn[j] = h[j][j + 1] / denom;
      h[j][j] = denom;
      h[j][j + 1] = 0.0;
      g[j + 1] = -sn[j] * g[j];
      g[j] = cs[j] * g[j];
      ++total;
      k = j + 1;
      const double estimate = std::abs(g[j + 1]);
      record(report, options, total, estimate);
      if (estimate <= target || happy) {
        break;
      }
    }
    // Solve the k x k upper-triangular system H y = g.
    for (std::size_t i = k; i-- > 0;) {
      double acc = g[i];
      for (std::size_t c = i + 1; c < k; ++c) {
        acc -= h[c][i] * y[c];
      }
      y[i] = acc / h[i][i];
    }
    // u = V y ; x += M^{-1} u
    std::fill(w.begin(), w.end(), 0.0);
    for (std::size_t i = 0; i < k; ++i) {
      axpy(policy, y[i], v[i], w);
    }
    if (m != nullptr) {
      m->apply(policy, w, z);
      axpy(policy, 1.0, z, x);
    } else {
      axpy(policy, 1.0, w, x);
    }
    beta = compute_residual();
    if (beta <= target) {
      report.status = SolverStatus::converged;
    } else if (breakdown || (happy && k == 0)) {
      report.status = SolverStatus::breakdown;
      break;
    }
  }
  report.iterations = total;
  report.residual_norm = beta;
  return report;
}

}  // namespace atlas::compute
