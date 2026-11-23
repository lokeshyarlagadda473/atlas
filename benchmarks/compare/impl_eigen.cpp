// Eigen implementations. Eigen's own algorithms are used: vectorized
// reductions and expressions, its sparse matrix-vector product, its
// ConjugateGradient solver and its GEMM (multi-threaded through OpenMP when
// Eigen is compiled with OpenMP; controlled with Eigen::setNbThreads).

#include "compare.hpp"
#include "problems.hpp"

#if defined(ATLAS_HAVE_EIGEN)
#include <Eigen/Dense>
#include <Eigen/Sparse>
#endif

namespace atlasbench::compare {

#if defined(ATLAS_HAVE_EIGEN)
namespace {

using SparseMat = Eigen::SparseMatrix<double, Eigen::RowMajor>;
using RowMat = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ConstVec = Eigen::Map<const Eigen::VectorXd>;
using MutVec = Eigen::Map<Eigen::VectorXd>;

std::unique_ptr<Case> fn_case(std::function<void()> setup, std::function<void()> run,
                              std::function<bool()> verify, double items, const char* unit) {
  return std::make_unique<FnCase>(std::move(setup), std::move(run), std::move(verify), items, unit);
}

/// Builds an Eigen sparse matrix with the same entries as an Atlas CSR matrix.
SparseMat to_eigen(const atlas::compute::CsrMatrix& a) {
  std::vector<Eigen::Triplet<double>> triplets;
  triplets.reserve(a.nnz());
  const auto rp = a.row_ptr();
  const auto ci = a.col_idx();
  const auto v = a.values();
  for (std::size_t i = 0; i < a.rows(); ++i) {
    for (std::size_t k = rp[i]; k < rp[i + 1]; ++k) {
      triplets.emplace_back(static_cast<int>(i), static_cast<int>(ci[k]), v[k]);
    }
  }
  SparseMat m(static_cast<Eigen::Index>(a.rows()), static_cast<Eigen::Index>(a.cols()));
  m.setFromTriplets(triplets.begin(), triplets.end());
  m.makeCompressed();
  return m;
}

ImplSpec base(const char* workload, const char* description, bool parallel) {
  ImplSpec s;
  s.workload = workload;
  s.impl = "eigen";
  s.description = description;
  s.external = true;
  s.parallel = parallel;
  return s;
}

void register_workloads(Registry& r) {
  {
    ImplSpec s =
        base("reduce_sum", "Eigen::VectorXd::sum() on a Map (vectorized, single-threaded)", false);
    s.methodology = "Same data and check as the other reduce_sum implementations.";
    s.limitations = "Sequential: Eigen does not parallelize reductions.";
    s.sizes = reduce_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<ReduceProblem>();
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p] {
                       p->result =
                           ConstVec(p->x.data(), static_cast<Eigen::Index>(p->x.size())).sum();
                       do_not_optimize(p->result);
                     },
                     [p] { return p->verify(); }, static_cast<double>(in.n), "element");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("axpy", "Eigen expression z = 2.5*x + y on Maps (vectorized, single-threaded)", false);
    s.methodology = "Same data and check as the other axpy implementations.";
    s.limitations = "Sequential: Eigen does not parallelize coefficient-wise expressions.";
    s.sizes = axpy_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<AxpyProblem>();
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p] {
                       const auto n = static_cast<Eigen::Index>(p->x.size());
                       MutVec(p->z.data(), n) =
                           AxpyProblem::a * ConstVec(p->x.data(), n) + ConstVec(p->y.data(), n);
                     },
                     [p] { return p->verify(); }, 24.0 * static_cast<double>(in.n), "byte");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("spmv", "Eigen::SparseMatrix<double, RowMajor> * VectorXd (single-threaded)", false);
    s.methodology =
        "The Atlas CSR matrix is copied into an Eigen sparse matrix during untimed setup.";
    s.limitations =
        "Eigen's sparse-dense product is sequential; the matrix is stored with 32-bit indices.";
    s.sizes = grid_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<SpmvProblem>();
      auto m = std::make_shared<SparseMat>();
      return fn_case(
          [p, m, n = in.n] {
            p->setup(n);
            *m = to_eigen(p->a);
          },
          [p, m] {
            const auto rows = static_cast<Eigen::Index>(p->a.rows());
            MutVec(p->y.data(), rows).noalias() =
                *m * ConstVec(p->x.data(), static_cast<Eigen::Index>(p->a.cols()));
          },
          [p] { return p->verify(); }, 0.0, "flop");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base(
        "cg", "Eigen::ConjugateGradient (identity preconditioner), 50 fixed iterations", false);
    s.methodology =
        "Same matrix, right-hand side, start vector and iteration count as the Atlas CG; "
        "tolerance is set so low that all 50 iterations run (checked via iterations()). "
        "compute() runs in untimed setup; solve() is timed.";
    s.limitations =
        "Eigen's CG is single-threaded here (its sparse product is not parallel). Eigen "
        "allocates its work vectors inside solve(), as Atlas does inside conjugate_gradient().";
    s.sizes = grid_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<CgProblem>();
      auto m = std::make_shared<SparseMat>();
      using Solver = Eigen::ConjugateGradient<SparseMat, Eigen::Lower | Eigen::Upper,
                                              Eigen::IdentityPreconditioner>;
      auto solver = std::make_shared<Solver>();
      auto iterations = std::make_shared<Eigen::Index>(0);
      return fn_case(
          [p, m, solver, n = in.n] {
            p->setup(n);
            *m = to_eigen(p->a);
            solver->setMaxIterations(static_cast<Eigen::Index>(cg_iterations));
            solver->setTolerance(1e-300);
            solver->compute(*m);
          },
          [p, solver, iterations] {
            const auto rows = static_cast<Eigen::Index>(p->a.rows());
            MutVec x(p->x.data(), rows);
            x.setZero();
            x = solver->solve(ConstVec(p->b.data(), rows));
            *iterations = solver->iterations();
          },
          [p, iterations] {
            return *iterations == static_cast<Eigen::Index>(cg_iterations) && p->verify();
          },
          0.0, "flop");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("gemm", "Eigen row-major matrix product C = A * B (vectorized GEMM kernels)", true);
    s.methodology =
        "Row-major Maps over the same buffers as the other implementations; "
        "Eigen::setNbThreads(p) selects the thread count.";
    s.limitations =
        "Eigen's GEMM is only multi-threaded when Eigen is compiled with OpenMP (recorded in "
        "the results as libraries.eigen.openmp_threading); otherwise all thread counts run "
        "single-threaded and must not be read as scaling results.";
    s.sizes = gemm_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<GemmProblem>();
      const int threads = static_cast<int>(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, threads] {
                       Eigen::setNbThreads(threads);
                       const auto n = static_cast<Eigen::Index>(p->n);
                       Eigen::Map<const RowMat> a(p->a.data(), n, n), b(p->b.data(), n, n);
                       Eigen::Map<RowMat> c(p->c.data(), n, n);
                       c.noalias() = a * b;
                     },
                     [p] { return p->verify(); }, 0.0, "flop");
    };
    add_impl(r, s);
  }
}

}  // namespace
#endif  // ATLAS_HAVE_EIGEN

void register_eigen(Registry& registry) {
#if defined(ATLAS_HAVE_EIGEN)
  set_metadata("eigen.version", std::to_string(EIGEN_WORLD_VERSION) + "." +
                                    std::to_string(EIGEN_MAJOR_VERSION) + "." +
                                    std::to_string(EIGEN_MINOR_VERSION));
  set_metadata("eigen.simd_in_use", Eigen::SimdInstructionSetsInUse());
#if defined(EIGEN_HAS_OPENMP)
  set_metadata("eigen.openmp_threading", "yes (GEMM can use OpenMP threads)");
#else
  set_metadata("eigen.openmp_threading",
               "no (Eigen compiled without OpenMP: GEMM is single-threaded)");
#endif
  register_workloads(registry);
#else
  (void)registry;
  report_unavailable("Eigen",
                     "not found at configure time (find_package(Eigen3) failed and "
                     "ATLAS_COMPARE_FETCH_DEPS is OFF)");
#endif
}

}  // namespace atlasbench::compare
