// OpenMP implementations. These are plain loops parallelized with OpenMP
// pragmas (OpenMP is a language extension, not a library of algorithms), so
// each is described as "the same loop with OpenMP"; none claims to be a tuned
// library routine.

#include "compare.hpp"
#include "problems.hpp"

#if defined(_OPENMP)
#include <atomic>
#include <omp.h>
#endif

namespace atlasbench::compare {

#if defined(_OPENMP)
namespace {

using Index = std::int64_t;  // OpenMP requires a signed loop variable (MSVC: OpenMP 2.0)

std::unique_ptr<Case> fn_case(std::function<void()> setup, std::function<void()> run,
                              std::function<bool()> verify, double items, const char* unit) {
  return std::make_unique<FnCase>(std::move(setup), std::move(run), std::move(verify), items, unit);
}

ImplSpec base(const char* workload, const char* description) {
  ImplSpec s;
  s.workload = workload;
  s.impl = "openmp";
  s.description = description;
  s.external = true;
  s.parallel = true;
  return s;
}

void register_workloads(Registry& r) {
  {
    ImplSpec s = base("reduce_sum", "#pragma omp parallel for reduction(+:sum) schedule(static)");
    s.methodology = "Same data and check as the other reduce_sum implementations.";
    s.limitations =
        "OpenMP reduction combines per-thread partials in an unspecified order (not bitwise "
        "reproducible).";
    s.sizes = reduce_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<ReduceProblem>();
      const int threads = static_cast<int>(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, threads] {
                       double sum = 0.0;
                       const Index n = static_cast<Index>(p->x.size());
                       const double* x = p->x.data();
#pragma omp parallel for num_threads(threads) reduction(+ : sum) schedule(static)
                       for (Index i = 0; i < n; ++i)
                         sum += x[i];
                       p->result = sum;
                       do_not_optimize(p->result);
                     },
                     [p] { return p->verify(); }, static_cast<double>(in.n), "element");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("axpy", "z[i] = 2.5*x[i] + y[i] with #pragma omp parallel for schedule(static)");
    s.methodology = "Same loop as the Atlas and std implementations.";
    s.limitations =
        "Hand-written loop parallelized with OpenMP; thread placement is left to the OpenMP "
        "runtime.";
    s.sizes = axpy_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<AxpyProblem>();
      const int threads = static_cast<int>(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, threads] {
                       const Index n = static_cast<Index>(p->x.size());
                       const double* x = p->x.data();
                       const double* y = p->y.data();
                       double* z = p->z.data();
#pragma omp parallel for num_threads(threads) schedule(static)
                       for (Index i = 0; i < n; ++i)
                         z[i] = AxpyProblem::a * x[i] + y[i];
                     },
                     [p] { return p->verify(); }, 24.0 * static_cast<double>(in.n), "byte");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("irregular_loop",
             "#pragma omp parallel for schedule(runtime) over heavy-tailed iteration costs");
    s.methodology =
        "Same cost array and iteration body as the other implementations. The schedule "
        "kind and chunk are set with omp_set_schedule().";
    s.limitations =
        "schedule(static) without chunk = one contiguous block per thread; (dynamic|guided,64) use "
        "chunks of 64.";
    s.sizes = irregular_sizes;
    s.variants = {{{"schedule", "static"}, {"grain", "auto"}, {"distribution", "heavy_tail"}},
                  {{"schedule", "dynamic"}, {"grain", "64"}, {"distribution", "heavy_tail"}},
                  {{"schedule", "guided"}, {"grain", "64"}, {"distribution", "heavy_tail"}}};
    s.make = [](const Instance& in) {
      auto p = std::make_shared<IrregularProblem>();
      const int threads = static_cast<int>(in.threads);
      const std::string kind = in.param("schedule");
      const int chunk = in.param("grain") == "auto" ? 0 : std::stoi(in.param("grain"));
      return fn_case([p, in] { p->setup(distribution_of(in), in.n); },
                     [p, threads, kind, chunk] {
                       omp_set_schedule(kind == "dynamic"  ? omp_sched_dynamic
                                        : kind == "guided" ? omp_sched_guided
                                                           : omp_sched_static,
                                        chunk);
                       const Index n = static_cast<Index>(p->cost.size());
                       const std::uint32_t* cost = p->cost.data();
                       double* out = p->out.data();
#pragma omp parallel for num_threads(threads) schedule(runtime)
                       for (Index i = 0; i < n; ++i)
                         out[i] = irregular_iteration(cost[i], static_cast<std::size_t>(i));
                     },
                     [p] { return p->verify(); }, 0.0, "op");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base("spmv",
                      "the same CSR row loop as the std baseline, with #pragma omp parallel for "
                      "schedule(static)");
    s.methodology =
        "Row-parallel CSR product; each y[i] is computed by one thread in a fixed order.";
    s.limitations = "A hand-written kernel, not a sparse library routine.";
    s.sizes = grid_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<SpmvProblem>();
      const int threads = static_cast<int>(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, threads] {
                       const std::size_t* rp = p->a.row_ptr().data();
                       const std::size_t* ci = p->a.col_idx().data();
                       const double* v = p->a.values().data();
                       const double* x = p->x.data();
                       double* y = p->y.data();
                       const Index rows = static_cast<Index>(p->a.rows());
#pragma omp parallel for num_threads(threads) schedule(static)
                       for (Index i = 0; i < rows; ++i) {
                         double acc = 0.0;
                         for (std::size_t k = rp[i]; k < rp[i + 1]; ++k)
                           acc += v[k] * x[ci[k]];
                         y[i] = acc;
                       }
                     },
                     [p] { return p->verify(); }, 0.0, "flop");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("gemm", "hand-written i-k-j triple loop with #pragma omp parallel for over rows of C");
    s.methodology = "Unblocked, unvectorized-by-hand loop; each row of C is owned by one thread.";
    s.limitations =
        "NOT a tuned GEMM: included to show what plain OpenMP buys over a naive loop, "
        "not as a competitor to Eigen/BLAS.";
    s.sizes = gemm_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<GemmProblem>();
      const int threads = static_cast<int>(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, threads] {
                       const Index n = static_cast<Index>(p->n);
                       const double* a = p->a.data();
                       const double* b = p->b.data();
                       double* c = p->c.data();
#pragma omp parallel for num_threads(threads) schedule(static)
                       for (Index i = 0; i < n; ++i) {
                         double* crow = c + i * n;
                         for (Index j = 0; j < n; ++j)
                           crow[j] = 0.0;
                         for (Index k = 0; k < n; ++k) {
                           const double aik = a[i * n + k];
                           const double* brow = b + k * n;
                           for (Index j = 0; j < n; ++j)
                             crow[j] += aik * brow[j];
                         }
                       }
                     },
                     [p] { return p->verify(); }, 0.0, "flop");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base("fork_join",
                      "n consecutive #pragma omp parallel for regions over 4*threads iterations");
    s.methodology = "Each region forks and joins; the body increments a padded per-iteration slot.";
    s.limitations =
        "Uses the OpenMP runtime's default wait policy (see the recorded OMP_*/GOMP_* "
        "environment).";
    s.sizes = fork_join_sizes;
    s.variants = {{{"schedule", "static"}}};
    s.make = [](const Instance& in) {
      auto slots = std::make_shared<std::vector<Slot>>(4 * in.threads);
      const int threads = static_cast<int>(in.threads);
      return fn_case(
          nullptr,
          [slots, threads, n = in.n] {
            const Index count = static_cast<Index>(slots->size());
            Slot* data = slots->data();
            for (std::size_t k = 0; k < n; ++k) {
#pragma omp parallel for num_threads(threads) schedule(static)
              for (Index i = 0; i < count; ++i)
                ++data[i].value;
            }
          },
          [slots, n = in.n] {
            const std::size_t first = slots->front().value;
            for (const auto& s : *slots) {
              if (s.value != first || first % n != 0)
                return false;
            }
            return first > 0;
          },
          static_cast<double>(in.n), "fork_join");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("task_overhead",
             "#pragma omp single creating n empty #pragma omp task, then the implicit barrier");
    s.methodology =
        "Single producer inside a parallel region; the task body is one relaxed atomic increment.";
    s.limitations =
        "OpenMP tasks are tied/untied runtime objects with different costs from Atlas tasks.";
    s.sizes = task_sizes;
    s.make = [](const Instance& in) {
      auto counter = std::make_shared<std::atomic<std::size_t>>(0);
      const int threads = static_cast<int>(in.threads);
      return fn_case(
          nullptr,
          [counter, threads, n = in.n] {
            std::atomic<std::size_t>* c = counter.get();
#pragma omp parallel num_threads(threads)
            {
#pragma omp single
              {
                for (std::size_t i = 0; i < n; ++i) {
#pragma omp task firstprivate(c)
                  c->fetch_add(1, std::memory_order_relaxed);
                }
              }
            }
          },
          [counter, n = in.n] { return counter->load() > 0 && counter->load() % n == 0; },
          static_cast<double>(in.n), "task");
    };
    add_impl(r, s);
  }
}

}  // namespace
#endif  // _OPENMP

void register_openmp(Registry& registry) {
#if defined(_OPENMP)
  set_metadata("openmp.spec_date", std::to_string(_OPENMP));
  set_metadata("openmp.default_max_threads", std::to_string(omp_get_max_threads()));
  set_metadata("openmp.compiler_runtime",
               "the compiler's bundled OpenMP runtime (see compiler version)");
  register_workloads(registry);
#else
  (void)registry;
  report_unavailable(
      "OpenMP", "not compiled with OpenMP support (find_package(OpenMP) failed at configure time)");
#endif
}

}  // namespace atlasbench::compare
