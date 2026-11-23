#pragma once

/// @file benchmark.hpp
/// AtlasBench: reproducible benchmark definitions, execution, statistics,
/// and structured (CSV/JSON) result export.
///
/// Measurement model
/// -----------------
/// A benchmark Spec expands into Instances (size x thread count x variant
/// parameters). For each instance the runner calls setup() once, run()
/// `warmup` times unmeasured, then `repetitions` times measured with
/// std::chrono::steady_clock, then verify() once. Results whose verify()
/// fails are exported with verified=false and make the runner exit non-zero.
/// No number is ever synthesized: every statistic is computed from the
/// stored raw samples.

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "atlas/core/config.hpp"
#include "atlas/runtime/parallel.hpp"
#include "atlas/runtime/thread_pool.hpp"

namespace atlasbench {

using Params = std::map<std::string, std::string>;

/// One concrete benchmark configuration.
struct Instance {
  std::string size_label;   ///< "small", "medium", "large"
  std::size_t n = 0;        ///< problem size for that label (meaning is per-benchmark)
  std::size_t threads = 0;  ///< 0 for sequential benchmarks
  atlas::runtime::SchedulerKind scheduler = atlas::runtime::SchedulerKind::work_stealing;
  Params params;
  atlas::runtime::ThreadPool* pool = nullptr;  ///< null for sequential benchmarks

  [[nodiscard]] std::string param(const std::string& key, const std::string& fallback = {}) const;
  /// Policy built from the pool and the "schedule"/"grain" parameters.
  [[nodiscard]] atlas::runtime::ExecutionPolicy policy() const;
};

/// A measured workload. run() is timed; setup()/verify() are not.
class Case {
 public:
  virtual ~Case() = default;
  virtual void setup() {}
  virtual void run() = 0;
  /// Correctness check after measurement. Return false on wrong results.
  virtual bool verify() { return true; }

  /// Optional work per run for throughput reporting (e.g. FLOPs, edges).
  double items_per_run = 0.0;
  std::string items_unit;  ///< e.g. "flop", "edge", "task", "byte"
};

struct Spec {
  std::string name;         ///< e.g. "numerical.spmv"
  std::string group;        ///< runtime | memory | numerical | graph | research | baseline
  std::string description;  ///< what it measures
  std::string methodology;  ///< how input is built and what run() does
  std::string baseline;     ///< name of the comparison benchmark, or "none"
  std::string limitations;
  bool parallel = true;  ///< varies the thread count
  /// Execute run() from inside a pool worker (default). The external
  /// thread then only waits on a future and does not help, so exactly
  /// `threads` threads execute the workload. If run() were called from the
  /// external thread, that thread would help execute tasks while waiting,
  /// adding an extra executing thread for schedules that create many tasks
  /// (finding documented in research/reports/E1_pilot_report.md). Set false
  /// for cases that must run outside the pool (e.g. ones calling wait_idle).
  bool run_inside_pool = true;
  /// The implementation under test manages its own threads (an external
  /// library such as OpenMP or oneTBB). The runner then creates no Atlas pool
  /// and runs the case on the calling thread; Instance::threads still carries
  /// the requested thread count, which the case applies to its library. The
  /// calling thread counts as one of the `threads`, as it does for Atlas.
  bool manages_threads = false;
  std::map<std::string, std::size_t> sizes;
  std::vector<Params> variants{Params{}};
  std::function<std::unique_ptr<Case>(const Instance&)> make;
};

class Registry {
 public:
  void add(Spec spec);
  [[nodiscard]] const std::vector<Spec>& specs() const noexcept { return specs_; }

 private:
  std::vector<Spec> specs_;
};

/// Information about the environment that is not discoverable by the runner
/// (versions of external libraries, how they were configured, ...). Set it
/// while registering benchmarks; it is written to the results file.
void set_metadata(const std::string& key, const std::string& value);
[[nodiscard]] const std::map<std::string, std::string>& metadata();

/// A comparison that could not be performed, with the reason. Reported in
/// `--list` output and in the results file, so that a missing library is
/// never mistaken for a completed comparison.
struct Unavailable {
  std::string what;
  std::string reason;
};
void report_unavailable(const std::string& what, const std::string& reason);
[[nodiscard]] const std::vector<Unavailable>& unavailable();

/// Command-line driver shared by atlas-bench and atlas-compare.
int cli_main(int argc, char** argv, void (*registrar)(Registry&));

/// Registers every built-in workload.
void register_all(Registry& registry);
void register_runtime_benchmarks(Registry& registry);
void register_memory_benchmarks(Registry& registry);
void register_numerical_benchmarks(Registry& registry);
void register_graph_benchmarks(Registry& registry);

struct Statistics {
  std::size_t count = 0;
  double min = 0, max = 0, mean = 0, stddev = 0;  ///< sample stddev (n-1)
  double median = 0, p10 = 0, p90 = 0, p95 = 0;
  double cv = 0;  ///< stddev / mean
};

/// Linear-interpolated percentiles (type 7, as in NumPy's default).
[[nodiscard]] Statistics summarize(std::vector<double> samples);

struct Settings {
  std::string filter;  ///< substring match on name; empty = all
  std::vector<std::string> sizes{"medium"};
  std::vector<std::size_t> threads;  ///< empty = {1, 2, 4, ..., hardware}
  std::vector<atlas::runtime::SchedulerKind> schedulers{
      atlas::runtime::SchedulerKind::work_stealing};
  std::size_t warmup = 2;
  std::size_t repetitions = 10;
  std::string output_dir = "benchmark_results";
  std::string label;  ///< free-form run label stored in metadata
  bool write_csv = true;
  bool write_json = true;
  bool quiet = false;

  /// Applies keys from a Config (see benchmarks/README.md for the schema).
  void apply(const atlas::Config& config);
};

struct InstanceResult {
  std::string name, group;
  Instance instance;  ///< pool pointer is not exported
  std::vector<double> samples_s;
  Statistics stats;
  double items_per_run = 0.0;
  std::string items_unit;
  bool verified = false;
  std::string error;  ///< exception text if the case threw
};

/// Runs every matching instance. Returns all results.
std::vector<InstanceResult> run(const Registry& registry, const Settings& settings);

void write_csv(const std::string& path, const std::vector<InstanceResult>& results);
void write_json(const std::string& path, const Settings& settings,
                const std::vector<InstanceResult>& results);

/// Optimization barrier: prevents the compiler from discarding a result.
template <class T>
inline void do_not_optimize(const T& value) {
#if defined(__GNUC__) || defined(__clang__)
  asm volatile("" : : "r,m"(value) : "memory");
#else
  static const T* volatile sink;
  sink = &value;
#endif
}

}  // namespace atlasbench
