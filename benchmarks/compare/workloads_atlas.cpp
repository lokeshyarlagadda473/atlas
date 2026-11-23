// Atlas implementations of every comparison workload, plus the plain C++
// baselines ("std": sequential standard-library or hand-written loops).

#include <atomic>
#include <numeric>

#include "atlas/runtime.hpp"

#include "compare.hpp"
#include "problems.hpp"

namespace atlasbench::compare {
namespace {

using atlas::runtime::parallel_for;
using atlas::runtime::parallel_for_range;
using atlas::runtime::parallel_reduce;

std::unique_ptr<Case> fn_case(std::function<void()> setup, std::function<void()> run,
                              std::function<bool()> verify, double items, const char* unit) {
  return std::make_unique<FnCase>(std::move(setup), std::move(run), std::move(verify), items, unit);
}

void reduce_sum(Registry& r) {
  const char* method =
      "Sum of 1/(i+1) over n doubles (memory resident after warm-up). Result is checked against a "
      "compensated-sum reference to 1e-11 relative error (summation orders differ).";
  ImplSpec atlas_spec;
  atlas_spec.workload = "reduce_sum";
  atlas_spec.impl = "atlas";
  atlas_spec.description = "atlas::runtime::parallel_reduce (deterministic partitioning)";
  atlas_spec.methodology = method;
  atlas_spec.limitations =
      "Atlas partitions by n, not by thread count, to be bitwise reproducible.";
  atlas_spec.sizes = reduce_sizes;
  atlas_spec.variants = {{{"schedule", "static"}}, {{"schedule", "recursive"}}};
  atlas_spec.make = [](const Instance& in) {
    auto p = std::make_shared<ReduceProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p, in] {
                     p->result = parallel_reduce(
                         in.policy(), 0, p->x.size(), 0.0,
                         [&](std::size_t b, std::size_t e, double acc) {
                           for (std::size_t i = b; i < e; ++i)
                             acc += p->x[i];
                           return acc;
                         },
                         std::plus<>{});
                     do_not_optimize(p->result);
                   },
                   [p] { return p->verify(); }, static_cast<double>(in.n), "element");
  };
  add_impl(r, atlas_spec);

  ImplSpec std_spec = atlas_spec;
  std_spec.impl = "std";
  std_spec.description = "std::accumulate (sequential)";
  std_spec.limitations =
      "Sequential; the compiler may or may not vectorize the dependent additions.";
  std_spec.parallel = false;
  std_spec.variants = {Params{}};
  std_spec.make = [](const Instance& in) {
    auto p = std::make_shared<ReduceProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p] {
                     p->result = std::accumulate(p->x.begin(), p->x.end(), 0.0);
                     do_not_optimize(p->result);
                   },
                   [p] { return p->verify(); }, static_cast<double>(in.n), "element");
  };
  add_impl(r, std_spec);
}

void axpy(Registry& r) {
  ImplSpec a;
  a.workload = "axpy";
  a.impl = "atlas";
  a.description = "parallel_for_range: z[i] = 2.5 * x[i] + y[i] (memory bound)";
  a.methodology = "Three aligned arrays of n doubles; out-of-place so every run is identical.";
  a.limitations =
      "Bandwidth-bound: expect little scaling beyond the memory system's saturation point.";
  a.sizes = axpy_sizes;
  a.make = [](const Instance& in) {
    auto p = std::make_shared<AxpyProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p, in] {
                     parallel_for_range(in.policy(), 0, p->x.size(),
                                        [&](std::size_t b, std::size_t e) {
                                          for (std::size_t i = b; i < e; ++i)
                                            p->z[i] = AxpyProblem::a * p->x[i] + p->y[i];
                                        });
                   },
                   [p] { return p->verify(); }, 24.0 * static_cast<double>(in.n), "byte");
  };
  add_impl(r, a);

  ImplSpec s = a;
  s.impl = "std";
  s.description = "plain sequential loop";
  s.parallel = false;
  s.make = [](const Instance& in) {
    auto p = std::make_shared<AxpyProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p] {
                     for (std::size_t i = 0; i < p->x.size(); ++i)
                       p->z[i] = AxpyProblem::a * p->x[i] + p->y[i];
                   },
                   [p] { return p->verify(); }, 24.0 * static_cast<double>(in.n), "byte");
  };
  add_impl(r, s);
}

void irregular_loop(Registry& r) {
  ImplSpec a;
  a.workload = "irregular_loop";
  a.impl = "atlas";
  a.description = "parallel_for over iterations whose cost is heavy-tailed (Pareto alpha 1.5)";
  a.methodology =
      "Iteration i runs cost[i] dependent multiply-adds (mean about 256); identical total "
      "work for every implementation; results checked on a stride of iterations.";
  a.limitations =
      "Compute-bound and register-resident: isolates load balancing from memory effects.";
  a.sizes = irregular_sizes;
  a.variants.clear();
  for (const char* sched : {"static", "dynamic", "guided", "recursive"}) {
    for (const char* grain : {"auto", "64"}) {
      a.variants.push_back({{"schedule", sched}, {"grain", grain}, {"distribution", "heavy_tail"}});
    }
  }
  a.make = [](const Instance& in) {
    auto p = std::make_shared<IrregularProblem>();
    return fn_case([p, in] { p->setup(distribution_of(in), in.n); },
                   [p, in] {
                     parallel_for(in.policy(), 0, p->cost.size(), [&](std::size_t i) {
                       p->out[i] = irregular_iteration(p->cost[i], i);
                     });
                   },
                   [p] { return p->verify(); }, 0.0, "op");
  };
  add_impl(r, a);

  ImplSpec s = a;
  s.impl = "std";
  s.description = "plain sequential loop";
  s.parallel = false;
  s.variants = {{{"distribution", "heavy_tail"}}};
  s.make = [](const Instance& in) {
    auto p = std::make_shared<IrregularProblem>();
    return fn_case([p, in] { p->setup(distribution_of(in), in.n); },
                   [p] {
                     for (std::size_t i = 0; i < p->cost.size(); ++i)
                       p->out[i] = irregular_iteration(p->cost[i], i);
                   },
                   [p] { return p->verify(); }, 0.0, "op");
  };
  add_impl(r, s);
}

void spmv(Registry& r) {
  ImplSpec a;
  a.workload = "spmv";
  a.impl = "atlas";
  a.description = "atlas::compute::spmv on a CSR 5-point Laplacian";
  a.methodology =
      "2-D Poisson matrix on a sqrt(n) x sqrt(n) grid; y = A x; checked element-wise "
      "against a textbook CSR loop.";
  a.limitations =
      "Regular structure, memory-bandwidth bound; says little about irregular sparsity.";
  a.sizes = grid_sizes;
  a.make = [](const Instance& in) {
    auto p = std::make_shared<SpmvProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p, in] { atlas::compute::spmv(in.policy(), p->a, p->x, p->y); },
                   [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(r, a);

  ImplSpec s = a;
  s.impl = "std";
  s.description = "textbook sequential CSR loop";
  s.parallel = false;
  s.make = [](const Instance& in) {
    auto p = std::make_shared<SpmvProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p] {
                     reference_csr_multiply(p->a.row_ptr().data(), p->a.col_idx().data(),
                                            p->a.values().data(), p->a.rows(), p->x.data(),
                                            p->y.data());
                   },
                   [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(r, s);
}

void cg(Registry& r) {
  ImplSpec a;
  a.workload = "cg";
  a.impl = "atlas";
  a.description = "atlas::compute::conjugate_gradient, 50 fixed iterations";
  a.methodology =
      "Unpreconditioned CG on the 2-D Poisson matrix from x = 0, tolerance 0 so every run "
      "does exactly 50 iterations; final x is checked against a textbook CG to 1e-8.";
  a.limitations = "Many short parallel phases per iteration: sensitive to fork/join latency.";
  a.sizes = grid_sizes;
  a.make = [](const Instance& in) {
    auto p = std::make_shared<CgProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p, in] {
                     std::fill(p->x.begin(), p->x.end(), 0.0);
                     (void)atlas::compute::conjugate_gradient(
                         in.policy(), atlas::compute::CsrOperator(p->a), p->b, p->x,
                         {.relative_tolerance = 0.0,
                          .max_iterations = cg_iterations,
                          .record_history = false});
                   },
                   [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(r, a);
}

void gemm(Registry& r) {
  ImplSpec a;
  a.workload = "gemm";
  a.impl = "atlas";
  a.description = "atlas::compute::gemm (cache-blocked, auto-vectorized loops)";
  a.methodology =
      "C = A * B for n x n row-major doubles; checked against an independent i-k-j loop "
      "to 1e-12 * n.";
  a.limitations = "No hand-tuned micro-kernel; not expected to approach a vendor BLAS.";
  a.sizes = gemm_sizes;
  a.make = [](const Instance& in) {
    auto p = std::make_shared<GemmProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p, in] { atlas::compute::gemm(in.policy(), p->a, p->b, p->c); },
                   [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(r, a);

  ImplSpec naive = a;
  naive.impl = "naive";
  naive.description =
      "Atlas's reference i-j-k triple loop (sequential, hand-written; not a library)";
  naive.parallel = false;
  naive.make = [](const Instance& in) {
    auto p = std::make_shared<GemmProblem>();
    return fn_case([p, n = in.n] { p->setup(n); },
                   [p] { atlas::compute::gemm_reference(p->a, p->b, p->c); },
                   [p] { return p->verify(); }, 0.0, "flop");
  };
  add_impl(r, naive);
}

void fork_join(Registry& r) {
  ImplSpec a;
  a.workload = "fork_join";
  a.impl = "atlas";
  a.description = "n consecutive tiny parallel_for calls (4*threads iterations each)";
  a.methodology =
      "Each call forks and joins; the body increments a cache-line-padded per-iteration "
      "slot. Measures the latency of a parallel region, not throughput.";
  a.limitations =
      "Includes worker wake-up behaviour, which depends on spin/wait policy of each runtime.";
  a.sizes = fork_join_sizes;
  a.variants = {{{"schedule", "static"}}};
  a.make = [](const Instance& in) {
    auto slots = std::make_shared<std::vector<Slot>>(4 * in.threads);
    return fn_case(
        nullptr,
        [slots, in] {
          for (std::size_t k = 0; k < in.n; ++k) {
            parallel_for(in.policy(), 0, slots->size(),
                         [&](std::size_t i) { ++(*slots)[i].value; });
          }
        },
        [slots, in] {
          const std::size_t first = slots->front().value;
          for (const auto& s : *slots) {
            if (s.value != first || first % in.n != 0)
              return false;
          }
          return first > 0;
        },
        static_cast<double>(in.n), "fork_join");
  };
  add_impl(r, a);
}

void task_overhead(Registry& r) {
  ImplSpec a;
  a.workload = "task_overhead";
  a.impl = "atlas";
  a.description = "post n empty tasks from one thread, then wait_idle()";
  a.methodology =
      "Single producer; the task body is one relaxed atomic increment. Includes task "
      "creation, scheduling and completion.";
  a.limitations =
      "Producer contention patterns differ between runtimes; this is one common pattern.";
  a.sizes = task_sizes;
  a.run_inside_pool = false;  // wait_idle() must not be called from a worker
  a.make = [](const Instance& in) {
    auto counter = std::make_shared<std::atomic<std::size_t>>(0);
    return fn_case(
        nullptr,
        [counter, in] {
          for (std::size_t i = 0; i < in.n; ++i) {
            in.pool->post([counter] { counter->fetch_add(1, std::memory_order_relaxed); });
          }
          in.pool->wait_idle();
        },
        [counter, in] { return counter->load() > 0 && counter->load() % in.n == 0; },
        static_cast<double>(in.n), "task");
  };
  add_impl(r, a);
}

}  // namespace

void register_atlas_side(Registry& registry) {
  reduce_sum(registry);
  axpy(registry);
  irregular_loop(registry);
  spmv(registry);
  cg(registry);
  gemm(registry);
  fork_join(registry);
  task_overhead(registry);
}

}  // namespace atlasbench::compare
