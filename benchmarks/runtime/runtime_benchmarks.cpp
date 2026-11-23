// Runtime workloads: reduction, task overhead, task graphs, and the
// irregular-loop workload used by the scheduling research study.

#include <atomic>
#include <cmath>
#include <numeric>

#include "atlas/core/random.hpp"
#include "atlas/memory/aligned.hpp"
#include "atlas/runtime.hpp"
#include "atlasbench/benchmark.hpp"

namespace atlasbench {
namespace {

using atlas::runtime::ExecutionPolicy;

class ReduceCase final : public Case {
 public:
  explicit ReduceCase(const Instance& in) : in_(in) {}
  void setup() override {
    data_.resize(in_.n);
    for (std::size_t i = 0; i < in_.n; ++i)
      data_[i] = 1.0 / static_cast<double>(i + 1);
    items_per_run = static_cast<double>(in_.n);
    items_unit = "element";
  }
  void run() override {
    result_ = atlas::runtime::parallel_reduce(
        in_.policy(), 0, data_.size(), 0.0,
        [&](std::size_t b, std::size_t e, double acc) {
          for (std::size_t i = b; i < e; ++i)
            acc += data_[i];
          return acc;
        },
        std::plus<>{});
    do_not_optimize(result_);
  }
  bool verify() override {
    // Harmonic number H_n ~ ln n + gamma; compare with a sequential sum.
    double ref = 0.0;
    for (const double x : data_)
      ref += x;
    return std::abs(result_ - ref) <= 1e-12 * ref;
  }

 private:
  Instance in_;
  atlas::memory::aligned_vector<double> data_;
  double result_ = 0.0;
};

class SequentialReduceCase final : public Case {
 public:
  explicit SequentialReduceCase(const Instance& in) : n_(in.n) {}
  void setup() override {
    data_.resize(n_);
    for (std::size_t i = 0; i < n_; ++i)
      data_[i] = 1.0 / static_cast<double>(i + 1);
    items_per_run = static_cast<double>(n_);
    items_unit = "element";
  }
  void run() override {
    result_ = std::accumulate(data_.begin(), data_.end(), 0.0);
    do_not_optimize(result_);
  }
  bool verify() override { return result_ > std::log(static_cast<double>(n_)); }

 private:
  std::size_t n_;
  atlas::memory::aligned_vector<double> data_;
  double result_ = 0.0;
};

class TaskOverheadCase final : public Case {
 public:
  explicit TaskOverheadCase(const Instance& in) : in_(in) {
    items_per_run = static_cast<double>(in.n);
    items_unit = "task";
  }
  void run() override {
    for (std::size_t i = 0; i < in_.n; ++i) {
      in_.pool->post([this] { counter_.fetch_add(1, std::memory_order_relaxed); });
    }
    in_.pool->wait_idle();
  }
  bool verify() override { return counter_.load() % in_.n == 0 && counter_.load() > 0; }

 private:
  Instance in_;
  std::atomic<std::size_t> counter_{0};
};

class ForkJoinCase final : public Case {
 public:
  explicit ForkJoinCase(const Instance& in) : in_(in) {
    items_per_run = static_cast<double>(in.n);
    items_unit = "fork_join";
  }
  void setup() override { slots_.resize(4 * in_.threads); }
  void run() override {
    // n back-to-back parallel_for calls over a tiny range: dominated by
    // fork/join latency, the cost paid by fine-grained iterative codes.
    // Each iteration writes its own cache-line-padded slot, so the body
    // itself causes no cache-line contention (an earlier version used one
    // shared atomic counter, which confounded the measurement).
    const ExecutionPolicy policy = in_.policy();
    for (std::size_t k = 0; k < in_.n; ++k) {
      atlas::runtime::parallel_for(policy, 0, slots_.size(),
                                   [&](std::size_t i) { ++slots_[i].value; });
    }
  }
  bool verify() override {
    const std::size_t first = slots_.front().value;
    for (const auto& s : slots_) {
      if (s.value != first || first % in_.n != 0)
        return false;
    }
    return first > 0;
  }

 private:
  Instance in_;
  std::vector<atlas::memory::CachePadded<std::size_t>> slots_;
};

class TaskGraphCase final : public Case {
 public:
  explicit TaskGraphCase(const Instance& in) : in_(in) {}
  void setup() override {
    // Layered DAG: n nodes in layers of 64; each node depends on two nodes
    // of the previous layer.
    constexpr std::size_t width = 64;
    for (std::size_t i = 0; i < in_.n; ++i) {
      graph_.add_task([this] { executed_.fetch_add(1, std::memory_order_relaxed); });
      if (i >= width) {
        const std::size_t layer_start = (i / width - 1) * width;
        graph_.add_dependency(layer_start + (i % width), i);
        graph_.add_dependency(layer_start + ((i + 1) % width), i);
      }
    }
    items_per_run = static_cast<double>(in_.n);
    items_unit = "node";
  }
  void run() override { (void)graph_.run(*in_.pool); }
  bool verify() override { return executed_.load() % in_.n == 0; }

 private:
  Instance in_;
  atlas::runtime::TaskGraph graph_;
  std::atomic<std::size_t> executed_{0};
};

/// Synthetic loop whose iteration cost follows a chosen distribution. This
/// isolates load imbalance from memory effects: each iteration performs
/// `cost[i]` dependent floating-point operations on registers only.
class IrregularLoopCase final : public Case {
 public:
  explicit IrregularLoopCase(const Instance& in) : in_(in) {}
  void setup() override {
    const std::string dist = in_.param("distribution", "uniform");
    cost_.resize(in_.n);
    atlas::Rng rng(2026);
    constexpr std::uint32_t mean_cost = 256;
    for (std::size_t i = 0; i < in_.n; ++i) {
      if (dist == "uniform") {
        cost_[i] = mean_cost;
      } else if (dist == "linear") {
        // cost grows linearly with i: mean ~ mean_cost
        cost_[i] = static_cast<std::uint32_t>(1 + (2 * mean_cost * i) / in_.n);
      } else {  // heavy_tail: Pareto-like, alpha = 1.5, mean ~ mean_cost
        const double u = 1.0 - rng.uniform_double();
        const double x = (mean_cost / 3.0) * std::pow(u, -1.0 / 1.5);
        cost_[i] = static_cast<std::uint32_t>(std::min(x, 1e6));
      }
    }
    out_.assign(in_.n, 0.0);
    total_cost_ = std::accumulate(cost_.begin(), cost_.end(), 0.0);
    items_per_run = total_cost_;
    items_unit = "op";
  }
  void run() override {
    atlas::runtime::parallel_for(in_.policy(), 0, in_.n, [&](std::size_t i) {
      double x = 1.0 + static_cast<double>(i) * 1e-9;
      for (std::uint32_t k = 0; k < cost_[i]; ++k)
        x = x * 0.999999 + 1e-7;
      out_[i] = x;
    });
  }
  bool verify() override {
    for (std::size_t i = 0; i < in_.n; i += std::max<std::size_t>(1, in_.n / 97)) {
      double x = 1.0 + static_cast<double>(i) * 1e-9;
      for (std::uint32_t k = 0; k < cost_[i]; ++k)
        x = x * 0.999999 + 1e-7;
      if (x != out_[i])
        return false;
    }
    return true;
  }

 private:
  Instance in_;
  std::vector<std::uint32_t> cost_;
  std::vector<double> out_;
  double total_cost_ = 0.0;
};

std::vector<Params> schedules() {
  return {{{"schedule", "static"}},
          {{"schedule", "dynamic"}},
          {{"schedule", "guided"}},
          {{"schedule", "recursive"}}};
}

}  // namespace

void register_runtime_benchmarks(Registry& registry) {
  registry.add(Spec{
      .name = "runtime.reduce",
      .group = "runtime",
      .description = "Deterministic parallel_reduce (sum) over n doubles.",
      .methodology = "Sum of 1/(i+1) for i < n with each loop schedule; data resident in memory "
                     "after warm-up.",
      .baseline = "baseline.reduce_sequential",
      .limitations = "Memory-bandwidth bound at large n; small n is dominated by fork/join cost.",
      .parallel = true,
      .sizes = {{"small", 1u << 16}, {"medium", 1u << 22}, {"large", 1u << 25}},
      .variants = schedules(),
      .make = [](const Instance& in) { return std::make_unique<ReduceCase>(in); }});
  registry.add(
      Spec{.name = "baseline.reduce_sequential",
           .group = "baseline",
           .description = "std::accumulate over n doubles (sequential reference).",
           .methodology = "Same data as runtime.reduce.",
           .baseline = "none",
           .limitations = "Compiler may vectorize differently from the Atlas chunk loop.",
           .parallel = false,
           .sizes = {{"small", 1u << 16}, {"medium", 1u << 22}, {"large", 1u << 25}},
           .make = [](const Instance& in) { return std::make_unique<SequentialReduceCase>(in); }});
  registry.add(
      Spec{.name = "runtime.task_overhead",
           .group = "runtime",
           .description = "Cost of posting and executing n empty tasks (submission + scheduling).",
           .methodology = "n post() calls from one external thread followed by wait_idle().",
           .baseline = "none (absolute per-task cost)",
           .limitations = "Single producer; contention patterns differ with many producers.",
           .parallel = true,
           .run_inside_pool = false,  // run() calls wait_idle(), which is illegal from a worker
           .sizes = {{"small", 10'000}, {"medium", 100'000}, {"large", 1'000'000}},
           .make = [](const Instance& in) { return std::make_unique<TaskOverheadCase>(in); }});
  registry.add(Spec{
      .name = "runtime.fork_join",
      .group = "runtime",
      .description =
          "Latency of n consecutive tiny parallel_for calls (4*threads iterations each).",
      .methodology = "Each call forks and joins; the body is one relaxed atomic increment.",
      .baseline = "none (absolute per-fork-join cost)",
      .limitations = "Includes worker wake-up behaviour, which depends on spin settings and OS.",
      .parallel = true,
      .sizes = {{"small", 1'000}, {"medium", 10'000}, {"large", 100'000}},
      .variants = {{{"schedule", "static"}}, {{"schedule", "dynamic"}}},
      .make = [](const Instance& in) { return std::make_unique<ForkJoinCase>(in); }});
  registry.add(Spec{
      .name = "runtime.task_graph",
      .group = "runtime",
      .description = "Dependency-resolution overhead of a layered DAG with n trivial nodes.",
      .methodology = "Layers of 64 nodes, each with 2 predecessors in the previous layer; graph "
                     "built once in setup, run() executes it.",
      .baseline = "none",
      .limitations = "Nodes are empty, so this is pure scheduling overhead.",
      .parallel = true,
      .sizes = {{"small", 1'024}, {"medium", 16'384}, {"large", 131'072}},
      .make = [](const Instance& in) { return std::make_unique<TaskGraphCase>(in); }});

  std::vector<Params> irregular;
  for (const char* dist : {"uniform", "linear", "heavy_tail"}) {
    for (const char* sched : {"static", "dynamic", "guided", "recursive"}) {
      for (const char* grain : {"auto", "64"}) {
        irregular.push_back({{"distribution", dist}, {"schedule", sched}, {"grain", grain}});
      }
    }
  }
  registry.add(Spec{
      .name = "research.irregular_loop",
      .group = "research",
      .description = "Load-balancing quality of loop schedules on uniform, linearly skewed and "
                     "heavy-tailed per-iteration costs (research study RQ1).",
      .methodology = "Iteration i performs cost[i] dependent FMAs on registers; cost[] is "
                     "generated with a fixed seed; total work is identical across schedules.",
      .baseline = "schedule=static on the same distribution",
      .limitations = "Compute-only: deliberately excludes memory locality effects.",
      .parallel = true,
      .sizes = {{"small", 20'000}, {"medium", 200'000}, {"large", 2'000'000}},
      .variants = irregular,
      .make = [](const Instance& in) { return std::make_unique<IrregularLoopCase>(in); }});
}

}  // namespace atlasbench
