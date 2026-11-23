#pragma once

/// @file profiler.hpp
/// Opt-in region profiler with JSON and Chrome trace output, process memory
/// queries, and structured reports of runtime/memory statistics.
///
/// Measurement limitations: regions are timed with steady_clock (resolution
/// and overhead are platform dependent, typically tens of nanoseconds);
/// events are stored under a mutex, so profiling very fine-grained regions
/// from many threads perturbs the workload. Leave the profiler disabled
/// (or pass nullptr to ScopedRegion) for normal runs.

#include <chrono>
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

#include "atlas/core/json.hpp"
#include "atlas/memory/allocation_stats.hpp"
#include "atlas/runtime/thread_pool.hpp"

namespace atlas::profiling {

struct RegionEvent {
  std::string name;
  std::int64_t start_ns = 0;  ///< relative to profiler creation
  std::int64_t end_ns = 0;
  std::uint32_t thread = 0;  ///< small sequential thread id
};

struct RegionSummary {
  std::string name;
  std::uint64_t count = 0;
  std::int64_t total_ns = 0;
  std::int64_t min_ns = 0;
  std::int64_t max_ns = 0;
  [[nodiscard]] double mean_ns() const noexcept {
    return count == 0 ? 0.0 : static_cast<double>(total_ns) / static_cast<double>(count);
  }
};

class Profiler {
 public:
  using clock = std::chrono::steady_clock;

  explicit Profiler(bool enabled = true);

  void set_enabled(bool enabled) noexcept { enabled_ = enabled; }
  [[nodiscard]] bool enabled() const noexcept { return enabled_; }

  /// Records a completed region. Thread-safe. Ignored when disabled.
  void record(std::string_view name, clock::time_point start, clock::time_point end);
  /// Attaches workload configuration metadata to the output.
  void set_metadata(std::string key, std::string value);

  [[nodiscard]] std::vector<RegionEvent> events() const;
  /// Aggregated per-name statistics, sorted by total time descending.
  [[nodiscard]] std::vector<RegionSummary> summary() const;
  void clear();

  void write_json(std::ostream& out) const;
  /// Chrome trace-event format (load in Perfetto or chrome://tracing).
  void write_chrome_trace(std::ostream& out) const;

 private:
  bool enabled_;
  clock::time_point origin_;
  mutable std::mutex mutex_;
  std::vector<RegionEvent> events_;
  std::map<std::string, std::string> metadata_;
};

/// RAII region. A null profiler makes this a no-op.
class ScopedRegion {
 public:
  ScopedRegion(Profiler* profiler, std::string_view name)
      : profiler_(profiler != nullptr && profiler->enabled() ? profiler : nullptr), name_(name) {
    if (profiler_ != nullptr) {
      start_ = Profiler::clock::now();
    }
  }
  ~ScopedRegion() {
    if (profiler_ != nullptr) {
      profiler_->record(name_, start_, Profiler::clock::now());
    }
  }
  ScopedRegion(const ScopedRegion&) = delete;
  ScopedRegion& operator=(const ScopedRegion&) = delete;

 private:
  Profiler* profiler_;
  std::string_view name_;
  Profiler::clock::time_point start_{};
};

struct MemoryUsage {
  std::optional<std::uint64_t> resident_bytes;       ///< current RSS / working set
  std::optional<std::uint64_t> peak_resident_bytes;  ///< peak RSS / working set
};

/// Best-effort process memory query (Windows, Linux, macOS); fields are
/// empty where the platform does not expose them.
[[nodiscard]] MemoryUsage process_memory_usage();

void write_json(JsonWriter& writer, const runtime::RuntimeStats& stats);
void write_json(JsonWriter& writer, const memory::AllocationStats& stats);
void write_json(JsonWriter& writer, const MemoryUsage& usage);

}  // namespace atlas::profiling
