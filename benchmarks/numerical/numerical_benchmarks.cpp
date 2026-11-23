// Numerical workloads: GEMM, SpMV, Conjugate Gradient.

#include <cmath>
#include <memory>

#include "atlas/compute.hpp"
#include "atlasbench/benchmark.hpp"

namespace atlasbench {
namespace {

using namespace atlas::compute;

class GemmCase final : public Case {
 public:
  GemmCase(const Instance& in, bool reference) : in_(in), reference_(reference) {}
  void setup() override {
    a_ = random_dense(in_.n, in_.n, 1);
    b_ = random_dense(in_.n, in_.n, 2);
    c_ = Matrix(in_.n, in_.n);
    items_per_run = 2.0 * std::pow(static_cast<double>(in_.n), 3.0);
    items_unit = "flop";
  }
  void run() override {
    if (reference_) {
      gemm_reference(a_, b_, c_);
    } else {
      gemm(in_.policy(), a_, b_, c_);
    }
  }
  bool verify() override {
    // Check a sample of entries against dot products computed directly.
    for (std::size_t i = 0; i < in_.n; i += std::max<std::size_t>(1, in_.n / 7)) {
      for (std::size_t j = 0; j < in_.n; j += std::max<std::size_t>(1, in_.n / 5)) {
        double acc = 0.0;
        for (std::size_t k = 0; k < in_.n; ++k)
          acc += a_(i, k) * b_(k, j);
        if (std::abs(acc - c_(i, j)) > 1e-10 * static_cast<double>(in_.n))
          return false;
      }
    }
    return true;
  }

 private:
  Instance in_;
  bool reference_;
  Matrix a_, b_, c_;
};

class SpmvCase final : public Case {
 public:
  explicit SpmvCase(const Instance& in) : in_(in) {}
  void setup() override {
    const auto side = static_cast<std::size_t>(std::sqrt(static_cast<double>(in_.n)));
    a_ = poisson_2d(side, side);
    x_ = random_vector(a_.cols(), 3);
    y_.assign(a_.rows(), 0.0);
    items_per_run = 2.0 * static_cast<double>(a_.nnz());
    items_unit = "flop";
  }
  void run() override { spmv(in_.policy(), a_, x_, y_); }
  bool verify() override {
    Vector ref(a_.rows());
    spmv(seq, a_, x_, ref);
    return ref == y_;  // identical per-row summation order
  }

 private:
  Instance in_;
  CsrMatrix a_;
  Vector x_, y_;
};

class CgCase final : public Case {
 public:
  explicit CgCase(const Instance& in) : in_(in) {}
  void setup() override {
    const auto side = static_cast<std::size_t>(std::sqrt(static_cast<double>(in_.n)));
    a_ = poisson_2d(side, side);
    b_.assign(a_.rows(), 1.0);
    x_.assign(a_.rows(), 0.0);
    // Per iteration: SpMV (2 nnz) + 2 dots (4n) + 3 vector updates (6n).
    items_per_run = static_cast<double>(iterations) *
                    (2.0 * static_cast<double>(a_.nnz()) + 10.0 * static_cast<double>(a_.rows()));
    items_unit = "flop";
  }
  void run() override {
    std::fill(x_.begin(), x_.end(), 0.0);
    // Fixed iteration count (tolerance 0) so every run does identical work.
    report_ = conjugate_gradient(
        in_.policy(), CsrOperator(a_), b_, x_,
        {.relative_tolerance = 0.0, .max_iterations = iterations, .record_history = false});
  }
  bool verify() override {
    // CG minimizes the A-norm of the error, so the residual 2-norm need not
    // decrease within 50 iterations. Instead require that the parallel
    // iterate is bitwise identical to a sequential run (reductions in Atlas
    // are deterministic), and that the iteration count is exact.
    Vector reference(a_.rows(), 0.0);
    const auto seq_report = conjugate_gradient(
        seq, CsrOperator(a_), b_, reference,
        {.relative_tolerance = 0.0, .max_iterations = iterations, .record_history = false});
    return report_.iterations == iterations && seq_report.iterations == iterations &&
           reference == x_ && std::isfinite(report_.residual_norm);
  }

  static constexpr std::size_t iterations = 50;

 private:
  Instance in_;
  CsrMatrix a_;
  Vector b_, x_;
  SolverReport report_;
};

}  // namespace

void register_numerical_benchmarks(Registry& registry) {
  const std::map<std::string, std::size_t> gemm_sizes{
      {"small", 128}, {"medium", 384}, {"large", 768}};
  registry.add(
      Spec{.name = "numerical.gemm",
           .group = "numerical",
           .description = "Cache-blocked parallel C = A*B for n x n doubles.",
           .methodology = "Random dense inputs (fixed seeds); 2n^3 flops per run.",
           .baseline = "baseline.gemm_reference",
           .limitations = "Not a tuned BLAS; no explicit SIMD or register blocking. No "
                          "comparison against OpenBLAS/MKL/Eigen has been run.",
           .parallel = true,
           .sizes = gemm_sizes,
           .make = [](const Instance& in) { return std::make_unique<GemmCase>(in, false); }});
  registry.add(
      Spec{.name = "baseline.gemm_reference",
           .group = "baseline",
           .description = "Naive i-j-k triple loop GEMM (sequential).",
           .methodology = "Same inputs as numerical.gemm.",
           .baseline = "none",
           .limitations = "Deliberately unoptimized reference.",
           .parallel = false,
           .sizes = gemm_sizes,
           .make = [](const Instance& in) { return std::make_unique<GemmCase>(in, true); }});
  const std::map<std::string, std::size_t> grid_sizes{
      {"small", 128 * 128}, {"medium", 1024 * 1024}, {"large", 2048 * 2048}};
  registry.add(Spec{.name = "numerical.spmv",
                    .group = "numerical",
                    .description = "CSR sparse matrix-vector product on a 2-D Poisson matrix.",
                    .methodology = "5-point Laplacian on a sqrt(n) x sqrt(n) grid; 2 flops per "
                                   "nonzero. threads=1 is the sequential-equivalent baseline.",
                    .baseline = "same benchmark at threads=1",
                    .limitations = "Highly regular structure; memory-bandwidth bound. Not "
                                   "representative of irregular sparsity.",
                    .parallel = true,
                    .sizes = grid_sizes,
                    .make = [](const Instance& in) { return std::make_unique<SpmvCase>(in); }});
  registry.add(Spec{.name = "numerical.cg",
                    .group = "numerical",
                    .description = "50 Conjugate Gradient iterations on a 2-D Poisson system.",
                    .methodology = "Fixed iteration count (tolerance 0) so work is constant; "
                                   "flop count is approximate (see source).",
                    .baseline = "same benchmark at threads=1",
                    .limitations =
                        "Many short parallel phases per iteration: sensitive to fork/join "
                        "latency at small n.",
                    .parallel = true,
                    .sizes = grid_sizes,
                    .make = [](const Instance& in) { return std::make_unique<CgCase>(in); }});
}

}  // namespace atlasbench
