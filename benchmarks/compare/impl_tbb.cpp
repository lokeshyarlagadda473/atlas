// oneTBB implementations. parallel_reduce / parallel_for / task_group are the
// library's own algorithms; the loop bodies are the same plain loops used by
// every other implementation.

#include "compare.hpp"
#include "problems.hpp"

#if defined(ATLAS_HAVE_TBB)
#include <atomic>
#include <oneapi/tbb.h>
#endif

namespace atlasbench::compare {

#if defined(ATLAS_HAVE_TBB)
namespace {

using Range = tbb::blocked_range<std::size_t>;

std::unique_ptr<Case> fn_case(std::function<void()> setup, std::function<void()> run,
                              std::function<bool()> verify, double items, const char* unit) {
  return std::make_unique<FnCase>(std::move(setup), std::move(run), std::move(verify), items, unit);
}

/// Restricts oneTBB to `threads` threads (including the calling thread) for
/// the lifetime of a case. Held by shared_ptr inside the case's lambdas.
std::shared_ptr<tbb::global_control> limit_threads(std::size_t threads) {
  return std::make_shared<tbb::global_control>(tbb::global_control::max_allowed_parallelism,
                                               threads);
}

ImplSpec base(const char* workload, const char* description) {
  ImplSpec s;
  s.workload = workload;
  s.impl = "tbb";
  s.description = description;
  s.external = true;
  s.parallel = true;
  return s;
}

void register_workloads(Registry& r) {
  {
    ImplSpec s = base("reduce_sum", "tbb::parallel_reduce over blocked_range (auto_partitioner)");
    s.methodology = "Same data and check as the other reduce_sum implementations.";
    s.limitations =
        "Non-deterministic partitioning (work stealing); results may differ in the last bits "
        "between runs.";
    s.sizes = reduce_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<ReduceProblem>();
      auto gc = limit_threads(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, gc] {
                       const double* x = p->x.data();
                       p->result = tbb::parallel_reduce(
                           Range(0, p->x.size()), 0.0,
                           [x](const Range& range, double acc) {
                             for (std::size_t i = range.begin(); i < range.end(); ++i)
                               acc += x[i];
                             return acc;
                           },
                           std::plus<>{});
                       do_not_optimize(p->result);
                     },
                     [p] { return p->verify(); }, static_cast<double>(in.n), "element");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base("axpy", "z[i] = 2.5*x[i] + y[i] with tbb::parallel_for (auto_partitioner)");
    s.methodology = "Same loop body as the Atlas and std implementations.";
    s.limitations = "Hand-written loop body inside tbb::parallel_for.";
    s.sizes = axpy_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<AxpyProblem>();
      auto gc = limit_threads(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, gc] {
                       const double* x = p->x.data();
                       const double* y = p->y.data();
                       double* z = p->z.data();
                       tbb::parallel_for(Range(0, p->x.size()), [=](const Range& range) {
                         for (std::size_t i = range.begin(); i < range.end(); ++i)
                           z[i] = AxpyProblem::a * x[i] + y[i];
                       });
                     },
                     [p] { return p->verify(); }, 24.0 * static_cast<double>(in.n), "byte");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base("irregular_loop", "tbb::parallel_for over heavy-tailed iteration costs");
    s.methodology =
        "Same cost array and iteration body as the other implementations. Partitioners: "
        "auto (default, adaptive), simple with grain 64 (recursive halving to 64), static.";
    s.limitations =
        "auto_partitioner picks its own chunking; simple_partitioner(64) is the closest to Atlas "
        "recursive,grain=64.";
    s.sizes = irregular_sizes;
    s.variants = {{{"schedule", "auto"}, {"grain", "auto"}, {"distribution", "heavy_tail"}},
                  {{"schedule", "simple"}, {"grain", "64"}, {"distribution", "heavy_tail"}},
                  {{"schedule", "static"}, {"grain", "auto"}, {"distribution", "heavy_tail"}}};
    s.make = [](const Instance& in) {
      auto p = std::make_shared<IrregularProblem>();
      auto gc = limit_threads(in.threads);
      const std::string kind = in.param("schedule");
      return fn_case([p, in] { p->setup(distribution_of(in), in.n); },
                     [p, gc, kind] {
                       const std::uint32_t* cost = p->cost.data();
                       double* out = p->out.data();
                       const auto body = [=](const Range& range) {
                         for (std::size_t i = range.begin(); i < range.end(); ++i)
                           out[i] = irregular_iteration(cost[i], i);
                       };
                       const std::size_t n = p->cost.size();
                       if (kind == "simple") {
                         tbb::parallel_for(Range(0, n, 64), body, tbb::simple_partitioner());
                       } else if (kind == "static") {
                         tbb::parallel_for(Range(0, n), body, tbb::static_partitioner());
                       } else {
                         tbb::parallel_for(Range(0, n), body, tbb::auto_partitioner());
                       }
                     },
                     [p] { return p->verify(); }, 0.0, "op");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s =
        base("spmv", "the same CSR row loop as the std baseline, inside tbb::parallel_for");
    s.methodology =
        "Row-parallel CSR product; each y[i] is computed by one thread in a fixed order.";
    s.limitations = "A hand-written kernel, not a sparse library routine.";
    s.sizes = grid_sizes;
    s.make = [](const Instance& in) {
      auto p = std::make_shared<SpmvProblem>();
      auto gc = limit_threads(in.threads);
      return fn_case([p, n = in.n] { p->setup(n); },
                     [p, gc] {
                       const std::size_t* rp = p->a.row_ptr().data();
                       const std::size_t* ci = p->a.col_idx().data();
                       const double* v = p->a.values().data();
                       const double* x = p->x.data();
                       double* y = p->y.data();
                       tbb::parallel_for(Range(0, p->a.rows()), [=](const Range& range) {
                         for (std::size_t i = range.begin(); i < range.end(); ++i) {
                           double acc = 0.0;
                           for (std::size_t k = rp[i]; k < rp[i + 1]; ++k)
                             acc += v[k] * x[ci[k]];
                           y[i] = acc;
                         }
                       });
                     },
                     [p] { return p->verify(); }, 0.0, "flop");
    };
    add_impl(r, s);
  }
  {
    ImplSpec s = base("fork_join",
                      "n consecutive tbb::parallel_for calls over 4*threads iterations (grain 1)");
    s.methodology = "Each call forks and joins; the body increments a padded per-iteration slot.";
    s.limitations =
        "oneTBB worker threads sleep between calls according to the library's own policy.";
    s.sizes = fork_join_sizes;
    s.variants = {{{"schedule", "auto"}}};
    s.make = [](const Instance& in) {
      auto slots = std::make_shared<std::vector<Slot>>(4 * in.threads);
      auto gc = limit_threads(in.threads);
      return fn_case(
          nullptr,
          [slots, gc, n = in.n] {
            Slot* data = slots->data();
            for (std::size_t k = 0; k < n; ++k) {
              tbb::parallel_for(Range(0, slots->size(), 1), [=](const Range& range) {
                for (std::size_t i = range.begin(); i < range.end(); ++i)
                  ++data[i].value;
              });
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
        base("task_overhead", "tbb::task_group: run() n empty tasks from one thread, then wait()");
    s.methodology = "Single producer; the task body is one relaxed atomic increment.";
    s.limitations =
        "task_group tasks are lighter-weight objects than Atlas's std::function-based tasks.";
    s.sizes = task_sizes;
    s.make = [](const Instance& in) {
      auto counter = std::make_shared<std::atomic<std::size_t>>(0);
      auto gc = limit_threads(in.threads);
      return fn_case(
          nullptr,
          [counter, gc, n = in.n] {
            tbb::task_group group;
            std::atomic<std::size_t>* c = counter.get();
            for (std::size_t i = 0; i < n; ++i) {
              group.run([c] { c->fetch_add(1, std::memory_order_relaxed); });
            }
            group.wait();
          },
          [counter, n = in.n] { return counter->load() > 0 && counter->load() % n == 0; },
          static_cast<double>(in.n), "task");
    };
    add_impl(r, s);
  }
}

}  // namespace
#endif  // ATLAS_HAVE_TBB

void register_tbb(Registry& registry) {
#if defined(ATLAS_HAVE_TBB)
  set_metadata("tbb.version", std::to_string(TBB_VERSION_MAJOR) + "." +
                                  std::to_string(TBB_VERSION_MINOR) + "." +
                                  std::to_string(TBB_VERSION_PATCH));
  set_metadata("tbb.interface_version", std::to_string(TBB_INTERFACE_VERSION));
  set_metadata("tbb.runtime_interface_version", std::to_string(TBB_runtime_interface_version()));
  register_workloads(registry);
#else
  (void)registry;
  report_unavailable("oneTBB",
                     "not found at configure time (find_package(TBB) failed and "
                     "ATLAS_COMPARE_FETCH_DEPS is OFF)");
#endif
}

}  // namespace atlasbench::compare
