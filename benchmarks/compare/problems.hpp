#pragma once

// Problem definitions shared by every implementation in the comparison suite.
// Each problem owns its input, an INDEPENDENT reference result (plain
// textbook loops written here, not Atlas kernels), and a verify() that every
// implementation's output must pass. An implementation that computes a wrong
// answer is reported as verified=false and its timing must not be used.

#include <algorithm>
#include <cmath>
#include <vector>

#include "compare.hpp"

namespace atlasbench::compare {

using Vec = atlas::compute::Vector;  // 64-byte aligned for every implementation

struct ReduceProblem {
  Vec x;
  double reference = 0.0;
  double result = 0.0;
  void setup(std::size_t n) {
    x.resize(n);
    for (std::size_t i = 0; i < n; ++i)
      x[i] = 1.0 / static_cast<double>(i + 1);
    reference = reference_sum(x);
  }
  // Different summation orders differ by rounding only: 1e-11 relative.
  [[nodiscard]] bool verify() const { return relative_error(result, reference) <= 1e-11; }
};

struct AxpyProblem {
  static constexpr double a = 2.5;
  Vec x, y, z;
  void setup(std::size_t n) {
    x = atlas::compute::random_vector(n, 1);
    y = atlas::compute::random_vector(n, 2);
    z.assign(n, 0.0);
  }
  // z = a*x + y; a fused multiply-add may differ from separate operations by one ulp.
  [[nodiscard]] bool verify() const {
    const double eps = 4.0 * std::numeric_limits<double>::epsilon();
    for (std::size_t i = 0; i < x.size(); ++i) {
      const double want = a * x[i] + y[i];
      if (!(std::abs(z[i] - want) <= eps * std::max(std::abs(want), 1.0)))
        return false;
    }
    return true;
  }
};

struct IrregularProblem {
  std::vector<std::uint32_t> cost;
  std::vector<double> out;
  void setup(const std::string& distribution, std::size_t n) {
    cost = irregular_costs(distribution, n);
    out.assign(n, 0.0);
  }
  [[nodiscard]] double total_cost() const {
    double t = 0;
    for (const auto c : cost)
      t += c;
    return t;
  }
  // Checks a stride of iterations against the sequential definition.
  [[nodiscard]] bool verify() const {
    const std::size_t stride = std::max<std::size_t>(1, cost.size() / 2000);
    for (std::size_t i = 0; i < cost.size(); i += stride) {
      const double want = irregular_iteration(cost[i], i);
      if (!(std::abs(out[i] - want) <= 1e-9 * std::abs(want)))
        return false;
    }
    return true;
  }
};

/// y = A x for the CSR arrays of A, by the textbook row loop.
template <class Index>
void reference_csr_multiply(const Index* row_ptr, const Index* col_idx, const double* values,
                            std::size_t rows, const double* x, double* y) {
  for (std::size_t i = 0; i < rows; ++i) {
    double acc = 0.0;
    for (Index k = row_ptr[i]; k < row_ptr[i + 1]; ++k)
      acc += values[k] * x[col_idx[k]];
    y[i] = acc;
  }
}

struct SpmvProblem {
  atlas::compute::CsrMatrix a;
  Vec x, y;
  std::vector<double> reference;
  void setup(std::size_t n) {
    const std::size_t side = grid_side(n);
    a = atlas::compute::poisson_2d(side, side);
    x = atlas::compute::random_vector(a.cols(), 3);
    y.assign(a.rows(), 0.0);
    reference.assign(a.rows(), 0.0);
    reference_csr_multiply(a.row_ptr().data(), a.col_idx().data(), a.values().data(), a.rows(),
                           x.data(), reference.data());
  }
  [[nodiscard]] double flops() const { return 2.0 * static_cast<double>(a.nnz()); }
  [[nodiscard]] bool verify() const {
    for (std::size_t i = 0; i < y.size(); ++i) {
      if (!(std::abs(y[i] - reference[i]) <= 1e-12 * (std::abs(reference[i]) + 1.0)))
        return false;
    }
    return true;
  }
};

/// Textbook (unpreconditioned) conjugate gradient for `iterations` steps from
/// x = 0, written independently of Atlas and of Eigen.
inline std::vector<double> reference_cg(const atlas::compute::CsrMatrix& a, const Vec& b,
                                        std::size_t iterations) {
  const std::size_t n = a.rows();
  std::vector<double> x(n, 0.0), r(b.begin(), b.end()), p = r, ap(n);
  double rr = 0.0;
  for (const double v : r)
    rr += v * v;
  for (std::size_t it = 0; it < iterations; ++it) {
    reference_csr_multiply(a.row_ptr().data(), a.col_idx().data(), a.values().data(), n, p.data(),
                           ap.data());
    double pap = 0.0;
    for (std::size_t i = 0; i < n; ++i)
      pap += p[i] * ap[i];
    const double alpha = rr / pap;
    double rr_new = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
      x[i] += alpha * p[i];
      r[i] -= alpha * ap[i];
      rr_new += r[i] * r[i];
    }
    const double beta = rr_new / rr;
    rr = rr_new;
    for (std::size_t i = 0; i < n; ++i)
      p[i] = r[i] + beta * p[i];
  }
  return x;
}

struct CgProblem {
  atlas::compute::CsrMatrix a;
  Vec b, x;
  std::vector<double> reference;
  void setup(std::size_t n) {
    const std::size_t side = grid_side(n);
    a = atlas::compute::poisson_2d(side, side);
    b.assign(a.rows(), 1.0);
    x.assign(a.rows(), 0.0);
    reference = reference_cg(a, b, cg_iterations);
  }
  // Fixed iteration count, so implementations must agree to rounding error
  // accumulated over the iterations.
  [[nodiscard]] bool verify() const {
    double diff = 0.0, norm = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
      diff += (x[i] - reference[i]) * (x[i] - reference[i]);
      norm += reference[i] * reference[i];
    }
    return std::sqrt(diff) <= 1e-8 * std::sqrt(norm);
  }
  /// Approximate flops: per iteration one SpMV and ~10n for dots and updates.
  [[nodiscard]] double flops() const {
    return static_cast<double>(cg_iterations) *
           (2.0 * static_cast<double>(a.nnz()) + 10.0 * static_cast<double>(a.rows()));
  }
};

struct GemmProblem {
  std::size_t n = 0;
  atlas::compute::Matrix a, b, c, reference;
  void setup(std::size_t size) {
    n = size;
    a = atlas::compute::random_dense(n, n, 1);
    b = atlas::compute::random_dense(n, n, 2);
    c = atlas::compute::Matrix(n, n);
    reference = atlas::compute::Matrix(n, n);
    // Independent i-k-j reference.
    for (std::size_t i = 0; i < n; ++i) {
      for (std::size_t k = 0; k < n; ++k) {
        const double aik = a(i, k);
        for (std::size_t j = 0; j < n; ++j)
          reference(i, j) += aik * b(k, j);
      }
    }
  }
  [[nodiscard]] double flops() const {
    return 2.0 * static_cast<double>(n) * static_cast<double>(n) * static_cast<double>(n);
  }
  [[nodiscard]] bool verify() const {
    return atlas::compute::max_abs_diff(c, reference) <= 1e-12 * static_cast<double>(n);
  }
};

/// Cache-line padded counter slots (no false sharing in fork/join tests).
struct alignas(64) Slot {
  std::size_t value = 0;
};

}  // namespace atlasbench::compare
