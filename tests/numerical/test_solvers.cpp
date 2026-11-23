#include <cmath>

#include <gtest/gtest.h>

#include "atlas/compute.hpp"
#include "atlas/core/error.hpp"

using namespace atlas;
using namespace atlas::compute;
using runtime::ThreadPool;

namespace {
/// max_i |x_i - y_i|
double max_err(std::span<const double> x, std::span<const double> y) {
  double e = 0.0;
  for (std::size_t i = 0; i < x.size(); ++i)
    e = std::max(e, std::abs(x[i] - y[i]));
  return e;
}
}  // namespace

TEST(ConjugateGradient, Poisson1DConvergesWithinNIterations) {
  // In exact arithmetic CG terminates in at most n iterations.
  const std::size_t n = 50;
  const CsrMatrix a = poisson_1d(n);
  const Vector b = random_vector(n, 7);
  Vector x(n, 0.0);
  const auto report = conjugate_gradient(seq, CsrOperator(a), b, x, {.relative_tolerance = 1e-12});
  EXPECT_TRUE(report.converged()) << to_string(report.status);
  EXPECT_LE(report.iterations, n + 5);
  const auto exact = solve_dense(a.to_dense(), b);
  EXPECT_LT(max_err(x, exact), 1e-8);
  EXPECT_LE(report.relative_residual(), 1e-12);
  EXPECT_EQ(report.history.size(), report.iterations + 1);
}

TEST(ConjugateGradient, KnownAnalyticSolution) {
  // A x* = b with x* = (1, ..., 1): for Poisson 1-D, b = (1, 0, ..., 0, 1).
  const std::size_t n = 200;
  Vector b(n, 0.0);
  b.front() = 1.0;
  b.back() = 1.0;
  Vector x(n, 0.0);
  const CsrMatrix a = poisson_1d(n);
  const auto report = conjugate_gradient(seq, CsrOperator(a), b, x,
                                         {.relative_tolerance = 1e-13, .max_iterations = 1000});
  ASSERT_TRUE(report.converged());
  EXPECT_LT(max_err(x, Vector(n, 1.0)), 1e-9);
}

TEST(ConjugateGradient, ParallelMatchesSequentialAndJacobiHelps) {
  ThreadPool pool({.num_threads = 4});
  const CsrMatrix a = random_sparse(2000, 6, 21, true, true);  // SPD
  const Vector b = random_vector(2000, 22);
  Vector xs(2000, 0.0), xp(2000, 0.0), xj(2000, 0.0);
  const auto rs = conjugate_gradient(seq, CsrOperator(a), b, xs);
  const auto rp = conjugate_gradient(ExecutionPolicy(pool), CsrOperator(a), b, xp);
  EXPECT_TRUE(rs.converged());
  EXPECT_EQ(rs.iterations, rp.iterations);
  EXPECT_EQ(xs, xp);  // deterministic reductions => identical iterates
  const JacobiPreconditioner jacobi(a);
  const auto rj = conjugate_gradient(seq, CsrOperator(a), b, xj, {}, &jacobi);
  EXPECT_TRUE(rj.converged());
  EXPECT_LE(rj.iterations, rs.iterations);
}

TEST(ConjugateGradient, ZeroRhsAndExactInitialGuess) {
  const CsrMatrix a = poisson_1d(10);
  Vector b(10, 0.0), x(10, 3.0);
  auto r = conjugate_gradient(seq, CsrOperator(a), b, x);
  EXPECT_TRUE(r.converged());
  EXPECT_EQ(r.iterations, 0u);
  EXPECT_EQ(x, Vector(10, 0.0));

  Vector ones(10, 1.0), rhs(10);
  spmv(seq, a, ones, rhs);
  Vector guess = ones;
  r = conjugate_gradient(seq, CsrOperator(a), rhs, guess);
  EXPECT_TRUE(r.converged());
  EXPECT_EQ(r.iterations, 0u);
}

TEST(ConjugateGradient, IndefiniteMatrixBreaksDown) {
  const Matrix m = Matrix::from_rows({{1, 0}, {0, -1}});
  Vector b{0, 1}, x{0, 0};
  const auto r = conjugate_gradient(seq, DenseOperator(m), b, x);
  EXPECT_EQ(r.status, SolverStatus::breakdown);
  EXPECT_FALSE(r.converged());
}

TEST(ConjugateGradient, MaxIterationsReportedNotThrown) {
  const CsrMatrix a = poisson_1d(500);
  Vector b = random_vector(500, 1), x(500, 0.0);
  const auto r = conjugate_gradient(seq, CsrOperator(a), b, x, {.max_iterations = 5});
  EXPECT_EQ(r.status, SolverStatus::max_iterations_reached);
  EXPECT_EQ(r.iterations, 5u);
}

TEST(ConjugateGradient, MonitorAndValidation) {
  const CsrMatrix a = poisson_1d(20);
  Vector b(20, 1.0), x(20, 0.0);
  std::size_t calls = 0;
  SolverOptions opt;
  opt.monitor = [&](std::size_t, double) { ++calls; };
  opt.record_history = false;
  const auto r = conjugate_gradient(seq, CsrOperator(a), b, x, opt);
  EXPECT_EQ(calls, r.iterations + 1);
  EXPECT_TRUE(r.history.empty());
  Vector wrong(3);
  EXPECT_THROW(conjugate_gradient(seq, CsrOperator(a), wrong, x), AtlasError);
  EXPECT_THROW(conjugate_gradient(seq, CsrOperator(a), b, x, {.relative_tolerance = -1}),
               AtlasError);
}

TEST(Gmres, SolvesNonsymmetricSystem) {
  ThreadPool pool({.num_threads = 4});
  const std::size_t n = 300;
  const CsrMatrix a = convection_diffusion_1d(n, 2.0);
  const Vector b = random_vector(n, 5);
  for (std::size_t restart : {10u, 30u, 300u}) {
    Vector x(n, 0.0);
    const auto r = gmres(ExecutionPolicy(pool), CsrOperator(a), b, x,
                         {.relative_tolerance = 1e-10, .max_iterations = 5000, .restart = restart});
    EXPECT_TRUE(r.converged()) << "restart " << restart << ": " << to_string(r.status);
    EXPECT_LE(r.relative_residual(), 1e-10);
    EXPECT_NEAR(residual_norm(seq, CsrOperator(a), b, x), r.residual_norm, 1e-12);
  }
}

TEST(Gmres, FullGmresMatchesDirectSolve) {
  const Matrix m = random_dense(40, 40, 3);
  Matrix shifted = m;
  for (std::size_t i = 0; i < 40; ++i)
    shifted(i, i) += 10.0;  // well conditioned
  const Vector b = random_vector(40, 4);
  Vector x(40, 0.0);
  const auto r =
      gmres(seq, DenseOperator(shifted), b, x, {.relative_tolerance = 1e-13, .restart = 40});
  ASSERT_TRUE(r.converged());
  EXPECT_LE(r.iterations, 41u);
  EXPECT_LT(max_err(x, solve_dense(shifted, b)), 1e-10);
}

TEST(Gmres, JacobiPreconditionedAndZeroRhs) {
  const CsrMatrix a = random_sparse(400, 5, 8, false, true);
  const Vector b = random_vector(400, 9);
  Vector x(400, 0.0);
  const JacobiPreconditioner jacobi(a);
  const auto r = gmres(seq, CsrOperator(a), b, x, {}, &jacobi);
  EXPECT_TRUE(r.converged());
  Vector zero(400, 0.0), y(400, 1.0);
  EXPECT_TRUE(gmres(seq, CsrOperator(a), zero, y).converged());
  EXPECT_EQ(y, Vector(400, 0.0));
  EXPECT_THROW(gmres(seq, CsrOperator(a), b, x, {.restart = 0}), AtlasError);
}

TEST(Jacobi, RejectsZeroDiagonal) {
  CooMatrix coo(2, 2);
  coo.add(0, 1, 1.0);
  coo.add(1, 1, 1.0);
  EXPECT_THROW(JacobiPreconditioner(CsrMatrix::from_coo(coo)), AtlasError);
}
