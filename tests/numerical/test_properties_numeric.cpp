// Property-based numerical tests. Every case is generated from a seed
// (reported on failure) and checked against an independent reference.

#include <algorithm>
#include <cmath>
#include <limits>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "property.hpp"

using namespace atlas;
using namespace atlas::compute;
using atlas_test::property_cases;

namespace {
int small_int(Rng& rng, int range) {  // uniform in [-range, range]
  return static_cast<int>(rng.uniform_below(static_cast<std::uint64_t>(2 * range + 1))) - range;
}
}  // namespace

TEST(PropertySparse, AllFormatsAgreeWithDenseAccumulation) {
  runtime::ThreadPool pool({.num_threads = 3});
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t rows = rng.uniform_below(13);  // zero-sized shapes included
    const std::size_t cols = rng.uniform_below(13);
    CooMatrix coo(rows, cols);
    Matrix dense(rows, cols);
    const std::size_t nnz = (rows * cols == 0) ? 0 : rng.uniform_below(60);
    for (std::size_t i = 0; i < nnz; ++i) {  // duplicates are deliberate
      const std::size_t r = rng.uniform_below(rows), c = rng.uniform_below(cols);
      const double v = small_int(rng, 9);
      coo.add(r, c, v);
      dense(r, c) += v;
    }
    const CsrMatrix csr = CsrMatrix::from_coo(coo);
    const CscMatrix csc = CscMatrix::from_coo(coo);
    EXPECT_EQ(csr.to_dense(), dense);
    EXPECT_EQ(csc.to_dense(), dense);
    EXPECT_EQ(CscMatrix::from_csr(csr).to_dense(), dense);
    EXPECT_EQ(csr.transpose().to_dense(), transpose(dense));
    EXPECT_EQ(csr.transpose().transpose().to_dense(), dense);
    EXPECT_LE(csr.nnz(), nnz);

    // CSR invariants: monotone row_ptr, strictly increasing columns per row.
    const auto rp = csr.row_ptr();
    const auto ci = csr.col_idx();
    ASSERT_EQ(rp.size(), rows + 1);
    for (std::size_t r = 0; r < rows; ++r) {
      ASSERT_LE(rp[r], rp[r + 1]);
      for (std::size_t k = rp[r] + 1; k < rp[r + 1]; ++k) {
        ASSERT_LT(ci[k - 1], ci[k]);
      }
    }

    // Integer-valued data makes every product and sum exact, so all kernels
    // must agree bit for bit regardless of summation order.
    Vector x(cols);
    for (double& v : x)
      v = small_int(rng, 9);
    Vector want(rows), y1(rows), y2(rows), y3(rows);
    gemv(seq, dense, x, want);
    spmv(seq, csr, x, y1);
    spmv(runtime::ExecutionPolicy(pool), csr, x, y2);
    spmv(csc, x, y3);
    EXPECT_EQ(y1, want);
    EXPECT_EQ(y2, want);
    EXPECT_EQ(y3, want);
  }
}

TEST(PropertySparse, SymmetryDetectionMatchesDefinition) {
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t n = 1 + rng.uniform_below(10);
    CooMatrix coo(n, n);
    Matrix dense(n, n);
    const bool make_symmetric = rng.uniform_below(2) == 0;
    for (std::size_t i = 0; i < n * 2; ++i) {
      const std::size_t r = rng.uniform_below(n), c = rng.uniform_below(n);
      const double v = small_int(rng, 5) + 6.0;
      coo.add(r, c, v);
      dense(r, c) += v;
      if (make_symmetric) {
        coo.add(c, r, v);
        dense(c, r) += v;
      }
    }
    EXPECT_EQ(CsrMatrix::from_coo(coo).is_symmetric(), dense == transpose(dense));
  }
}

TEST(PropertyDense, GemmMatchesReferenceAndIgnoresCWhenBetaIsZero) {
  runtime::ThreadPool pool({.num_threads = 4});
  const double alphas[] = {1.0, 0.0, -2.0, 0.5};
  const double betas[] = {0.0, 1.0, -1.0, 0.25};
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t m = rng.uniform_below(25), k = rng.uniform_below(25),
                      n = rng.uniform_below(25);
    const double alpha = alphas[rng.uniform_below(4)], beta = betas[rng.uniform_below(4)];
    const Matrix a = random_dense(m, k, seed * 3), b = random_dense(k, n, seed * 3 + 1);
    Matrix c = random_dense(m, n, seed * 3 + 2);
    if (beta == 0.0) {
      // BLAS semantics: C is not read when beta == 0, so NaN must not leak.
      std::fill(c.values().begin(), c.values().end(), std::numeric_limits<double>::quiet_NaN());
    }
    Matrix ref = c;
    gemm_reference(a, b, ref, alpha, beta);
    Matrix got = c;
    gemm(runtime::ExecutionPolicy(pool), a, b, got, alpha, beta);
    for (const double v : got.values()) {
      ASSERT_TRUE(std::isfinite(v));
    }
    EXPECT_LE(max_abs_diff(got, ref), 1e-12 * static_cast<double>(k + 1));
  }
}

TEST(PropertyVector, ReductionsAreExactForDyadicDataAtEveryThreadCountAndSchedule) {
  std::vector<std::unique_ptr<runtime::ThreadPool>> pools;
  for (std::size_t t : {1u, 2u, 3u, 7u}) {
    pools.push_back(
        std::make_unique<runtime::ThreadPool>(runtime::ThreadPoolOptions{.num_threads = t}));
  }
  const runtime::Schedule schedules[] = {runtime::Schedule::static_block,
                                         runtime::Schedule::dynamic, runtime::Schedule::guided,
                                         runtime::Schedule::recursive};
  ATLAS_PROPERTY(seed, property_cases(60)) {
    Rng rng(seed);
    const std::size_t n = rng.uniform_below(2001);
    Vector x(n), y(n);
    std::int64_t dot_num = 0, sum_num = 0, inf_num = 0;
    for (std::size_t i = 0; i < n; ++i) {
      const int a = small_int(rng, 1023), b = small_int(rng, 1023);
      x[i] = a / 1024.0;  // multiples of 2^-10: products and sums stay exact
      y[i] = b / 1024.0;
      dot_num += static_cast<std::int64_t>(a) * b;
      sum_num += a;
      inf_num = std::max<std::int64_t>(inf_num, std::abs(a));
    }
    const double want_dot = std::ldexp(static_cast<double>(dot_num), -20);
    const double want_sum = std::ldexp(static_cast<double>(sum_num), -10);
    const double want_inf = std::ldexp(static_cast<double>(inf_num), -10);
    EXPECT_EQ(dot(seq, x, y), want_dot);
    EXPECT_EQ(sum(seq, x), want_sum);
    EXPECT_EQ(norm_inf(seq, x), want_inf);
    for (auto& pool : pools) {
      const auto s = schedules[rng.uniform_below(4)];
      const runtime::ExecutionPolicy par(*pool,
                                         {.schedule = s, .grain = rng.uniform_below(3) * 100});
      EXPECT_EQ(dot(par, x, y), want_dot) << runtime::to_string(s);
      EXPECT_EQ(sum(par, x), want_sum);
      EXPECT_EQ(norm_inf(par, x), want_inf);
    }
  }
}

TEST(PropertyVector, DotErrorStaysWithinTheStandardBound) {
  if constexpr (sizeof(long double) == sizeof(double)) {
    GTEST_SKIP() << "long double is not wider than double on this platform";
  } else {
    runtime::ThreadPool pool({.num_threads = 4});
    ATLAS_PROPERTY(seed, property_cases(60)) {
      Rng rng(seed);
      const std::size_t n = 1 + rng.uniform_below(20000);
      Vector x(n), y(n);
      for (std::size_t i = 0; i < n; ++i) {  // wide dynamic range, mixed signs
        x[i] = (rng.uniform_double() - 0.5) * std::pow(10.0, small_int(rng, 6));
        y[i] = (rng.uniform_double() - 0.5) * std::pow(10.0, small_int(rng, 6));
      }
      long double exact = 0.0L, abs_sum = 0.0L;
      for (std::size_t i = 0; i < n; ++i) {
        const long double p = static_cast<long double>(x[i]) * static_cast<long double>(y[i]);
        exact += p;
        abs_sum += std::fabs(p);
      }
      const double eps = std::numeric_limits<double>::epsilon();
      const double bound = static_cast<double>(abs_sum) * eps * static_cast<double>(n + 16);
      EXPECT_LE(std::fabs(dot(runtime::ExecutionPolicy(pool), x, y) - static_cast<double>(exact)),
                bound);
    }
  }
}

TEST(PropertySolvers, CgAndGmresAreDeterministicAndReportTheTrueResidual) {
  runtime::ThreadPool pool({.num_threads = 3});
  const runtime::ExecutionPolicy par(pool);
  ATLAS_PROPERTY(seed, property_cases(80)) {
    Rng rng(seed);
    const std::size_t n = 1 + rng.uniform_below(40);
    const bool spd = rng.uniform_below(2) == 0;
    const CsrMatrix a = random_sparse(n, 1 + rng.uniform_below(4), seed, spd, true);
    const Vector b = random_vector(n, seed + 1000);
    const SolverOptions opt{.relative_tolerance = 1e-10, .max_iterations = 500, .restart = 12};
    Vector xs(n, 0.0), xp(n, 0.0);
    SolverReport rs, rp;
    if (spd) {
      rs = conjugate_gradient(seq, CsrOperator(a), b, xs, opt);
      rp = conjugate_gradient(par, CsrOperator(a), b, xp, opt);
    } else {
      rs = gmres(seq, CsrOperator(a), b, xs, opt);
      rp = gmres(par, CsrOperator(a), b, xp, opt);
    }
    ASSERT_TRUE(rs.converged()) << (spd ? "cg" : "gmres") << " n=" << n;
    EXPECT_EQ(rs.iterations, rp.iterations);
    EXPECT_EQ(xs, xp);  // bitwise identical across thread counts

    // Independent residual check with a dense matrix-vector product.
    const Matrix dense = a.to_dense();
    long double res2 = 0.0L, b2 = 0.0L;
    for (std::size_t i = 0; i < n; ++i) {
      long double acc = 0.0L;
      for (std::size_t j = 0; j < n; ++j) {
        acc += static_cast<long double>(dense(i, j)) * static_cast<long double>(xs[j]);
      }
      const long double bi = static_cast<long double>(b[i]);
      res2 += (bi - acc) * (bi - acc);
      b2 += bi * bi;
    }
    EXPECT_LE(std::sqrt(static_cast<double>(res2)),
              1.001e-10 * std::sqrt(static_cast<double>(b2)) + 1e-14);
    EXPECT_NEAR(rs.residual_norm, std::sqrt(static_cast<double>(res2)),
                1e-9 * std::sqrt(static_cast<double>(b2)) + 1e-12);
    // Well-conditioned (diagonally dominant): must match a direct solve.
    const auto direct = solve_dense(dense, b);
    for (std::size_t i = 0; i < n; ++i) {
      ASSERT_NEAR(xs[i], direct[i], 1e-6 * (1.0 + std::fabs(direct[i])));
    }
  }
}

TEST(PropertySolvers, DenseSolveBackwardErrorOnHilbertMatricesIsTiny) {
  // Hilbert matrices are the classic ill-conditioned family (cond ~ 1e16 at
  // n = 12). LU with partial pivoting is backward stable, so whenever the
  // solver returns an answer the residual must be near machine precision,
  // even though the forward error is not. Declaring singularity is also
  // acceptable; returning a large residual is not.
  for (std::size_t n = 1; n <= 14; ++n) {
    Matrix h(n, n);
    for (std::size_t i = 0; i < n; ++i)
      for (std::size_t j = 0; j < n; ++j)
        h(i, j) = 1.0 / static_cast<double>(i + j + 1);
    Vector b(n, 0.0);
    for (std::size_t i = 0; i < n; ++i)
      for (std::size_t j = 0; j < n; ++j)
        b[i] += h(i, j);  // exact solution: all ones
    try {
      const auto x = solve_dense(h, b);
      double rnorm = 0.0, hnorm = 0.0, xnorm = 0.0, bnorm = 0.0, ferr = 0.0;
      for (std::size_t i = 0; i < n; ++i) {
        double r = b[i], row = 0.0;
        for (std::size_t j = 0; j < n; ++j) {
          r -= h(i, j) * x[j];
          row += std::fabs(h(i, j));
        }
        rnorm = std::max(rnorm, std::fabs(r));
        hnorm = std::max(hnorm, row);
        xnorm = std::max(xnorm, std::fabs(x[i]));
        bnorm = std::max(bnorm, std::fabs(b[i]));
        ferr = std::max(ferr, std::fabs(x[i] - 1.0));
      }
      EXPECT_LE(rnorm / (hnorm * xnorm + bnorm), 1e-14) << "n=" << n;
      RecordProperty("forward_error_n" + std::to_string(n), std::to_string(ferr));
    } catch (const AtlasError& e) {
      EXPECT_EQ(e.code(), ErrorCode::invalid_argument) << "n=" << n;
      EXPECT_GE(n, 10u) << "a well-conditioned Hilbert matrix was declared singular";
    }
  }
}

TEST(PropertySolvers, ExactlySingularMatricesAreRejected) {
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const std::size_t n = 2 + rng.uniform_below(11);
    Matrix a = random_dense(n, n, seed);
    for (std::size_t i = 0; i < n; ++i)
      a(i, i) += 8.0;  // otherwise well conditioned
    const std::size_t i = rng.uniform_below(n);
    std::size_t j = rng.uniform_below(n);
    if (j == i)
      j = (i + 1) % n;
    const double scale = rng.uniform_below(2) == 0 ? 1.0 : 2.0;  // exact in binary
    for (std::size_t c = 0; c < n; ++c)
      a(j, c) = scale * a(i, c);  // row j = scale * row i
    const Vector b = random_vector(n, seed + 7);
    try {
      (void)solve_dense(a, b);
      FAIL() << "singular matrix accepted (n=" << n << ")";
    } catch (const AtlasError& e) {
      EXPECT_EQ(e.code(), ErrorCode::invalid_argument);
    }
  }
  Matrix zero_col(3, 3);
  zero_col(0, 0) = zero_col(1, 1) = 1.0;  // third column and row are zero
  EXPECT_THROW((void)solve_dense(zero_col, Vector{1, 1, 1}), AtlasError);
}

TEST(PropertySolvers, NonSquareAndMismatchedSystemsAreRejected) {
  EXPECT_THROW((void)solve_dense(Matrix(2, 3), Vector{1, 2}), AtlasError);
  EXPECT_THROW((void)solve_dense(Matrix::identity(3), Vector{1, 2}), AtlasError);
  const CsrMatrix wide = CsrMatrix::from_coo(CooMatrix(2, 3));
  Vector b(2, 1.0), x(3, 0.0);
  EXPECT_THROW(conjugate_gradient(seq, CsrOperator(wide), b, x), AtlasError);
  EXPECT_THROW(gmres(seq, CsrOperator(wide), b, x), AtlasError);
}
