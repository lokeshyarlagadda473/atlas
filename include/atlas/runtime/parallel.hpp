#pragma once

/// @file parallel.hpp
/// Data-parallel algorithms: parallel_for, parallel_for_range,
/// parallel_reduce, parallel_transform, and the ExecutionPolicy used by the
/// compute and graph modules.
///
/// Loop schedules
/// --------------
///  * static_block — the range is cut into one contiguous block per worker
///    (grain == 0) or into grain-sized chunks dealt round-robin to workers
///    (grain > 0, "block-cyclic"). Lowest overhead; no load balancing.
///  * dynamic      — workers repeatedly claim the next grain-sized chunk from
///    a shared atomic counter. Balances irregular iterations.
///  * guided       — like dynamic, but chunk size starts at remaining/(2P)
///    and shrinks toward grain.
///  * recursive    — the range is split in halves into pool tasks until
///    chunks are <= grain; idle workers steal halves. Best combined with
///    SchedulerKind::work_stealing.
///
/// The calling thread participates by helping execute pool tasks while it
/// waits. Bodies must not throw across threads unexpectedly: the first
/// exception is captured, remaining chunks are skipped, and the exception is
/// rethrown on the calling thread.

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

#include "atlas/core/error.hpp"
#include "atlas/core/types.hpp"
#include "atlas/runtime/task_group.hpp"
#include "atlas/runtime/thread_pool.hpp"

namespace atlas::runtime {

enum class Schedule { static_block, dynamic, guided, recursive };

[[nodiscard]] constexpr const char* to_string(Schedule schedule) noexcept {
  switch (schedule) {
    case Schedule::static_block:
      return "static";
    case Schedule::dynamic:
      return "dynamic";
    case Schedule::guided:
      return "guided";
    case Schedule::recursive:
      return "recursive";
  }
  return "unknown";
}

struct ParallelOptions {
  Schedule schedule = Schedule::static_block;
  /// Iterations per chunk; 0 selects a schedule-specific default.
  std::size_t grain = 0;
  /// When cancelled, chunks that have not started are skipped and the
  /// algorithm throws AtlasError(ErrorCode::cancelled).
  CancellationToken cancellation{};
};

/// Where and how a data-parallel operation runs. A default-constructed
/// policy is sequential. Policies are cheap to copy and do not own the pool;
/// the pool must outlive every operation using the policy.
class ExecutionPolicy {
 public:
  ExecutionPolicy() = default;
  explicit ExecutionPolicy(ThreadPool& pool, ParallelOptions options = {})
      : pool_(&pool), options_(std::move(options)) {}

  [[nodiscard]] static ExecutionPolicy sequential() { return {}; }

  [[nodiscard]] bool is_parallel() const noexcept { return pool_ != nullptr; }
  [[nodiscard]] ThreadPool* pool() const noexcept { return pool_; }
  [[nodiscard]] const ParallelOptions& options() const noexcept { return options_; }
  [[nodiscard]] std::size_t concurrency() const noexcept {
    return pool_ != nullptr ? pool_->num_workers() : 1;
  }

  [[nodiscard]] ExecutionPolicy with_schedule(Schedule schedule) const {
    ExecutionPolicy copy = *this;
    copy.options_.schedule = schedule;
    return copy;
  }
  [[nodiscard]] ExecutionPolicy with_grain(std::size_t grain) const {
    ExecutionPolicy copy = *this;
    copy.options_.grain = grain;
    return copy;
  }

 private:
  ThreadPool* pool_ = nullptr;
  ParallelOptions options_{};
};

/// The sequential policy.
inline const ExecutionPolicy seq{};

namespace detail {

inline void throw_if_cancelled(const CancellationToken& token) {
  if (token.is_cancelled()) {
    throw_error(ErrorCode::cancelled, "parallel operation cancelled");
  }
}

template <class RangeBody>
struct RecursiveSplitter {
  TaskGroup* group;
  RangeBody* body;
  std::size_t grain;
  const CancellationToken* token;
  std::atomic<bool>* skipped;  ///< set when a chunk is dropped because of cancellation

  void operator()(std::size_t b, std::size_t e) const {
    while (e - b > grain) {
      const std::size_t mid = b + (e - b) / 2;
      RecursiveSplitter right = *this;
      group->run([right, mid, e] { right(mid, e); });
      e = mid;
    }
    if (group->is_cancelled()) {
      return;  // a sibling threw; the exception is rethrown by wait()
    }
    if (token->is_cancelled()) {
      skipped->store(true, std::memory_order_relaxed);
      return;
    }
    (*body)(b, e);
  }
};

template <class RangeBody>
void run_range(ThreadPool& pool, std::size_t begin, std::size_t end, RangeBody& body,
               const ParallelOptions& opt) {
  const std::size_t n = end - begin;
  const std::size_t workers = std::max<std::size_t>(1, pool.num_workers());
  const CancellationToken& token = opt.cancellation;
  // A grain larger than the range is equivalent to a grain of n. Clamping it
  // keeps `b + grain` and the shared chunk counter from wrapping around.
  const std::size_t grain = std::min(opt.grain, n);
  // Set when a chunk is dropped because the token was cancelled. The call
  // reports `cancelled` only if work was actually skipped: cancelling after
  // the last chunk started is not an error.
  std::atomic<bool> skipped{false};
  // Shared chunk counter for the dynamic/guided schedules. It must live at
  // function scope: tasks capture it by reference and run until
  // group.wait() below, after the switch statement has ended. (Declaring it
  // inside the case block was a stack-use-after-scope bug found by ASan.)
  std::atomic<std::size_t> next{begin};
  TaskGroup group(pool);

  switch (opt.schedule) {
    case Schedule::static_block: {
      if (grain == 0) {
        const std::size_t blocks = std::min(n, workers);
        for (std::size_t t = 0; t < blocks; ++t) {
          const std::size_t b = begin + scaled_floor(n, t, blocks);
          const std::size_t e = begin + scaled_floor(n, t + 1, blocks);
          group.run([&body, &token, &skipped, b, e] {
            if (token.is_cancelled()) {
              skipped.store(true, std::memory_order_relaxed);
              return;
            }
            body(b, e);
          });
        }
      } else {
        const std::size_t g = grain;
        const std::size_t chunks = ceil_div(n, g);
        const std::size_t tasks = std::min(chunks, workers);
        for (std::size_t t = 0; t < tasks; ++t) {
          group.run([&body, &token, &group, &skipped, begin, end, g, chunks, tasks, t] {
            for (std::size_t c = t; c < chunks; c += tasks) {
              if (group.is_cancelled()) {
                return;
              }
              if (token.is_cancelled()) {
                skipped.store(true, std::memory_order_relaxed);
                return;
              }
              const std::size_t b = begin + c * g;
              body(b, std::min(b + g, end));
            }
          });
        }
      }
      break;
    }
    case Schedule::dynamic:
    case Schedule::guided: {
      const std::size_t g = grain != 0 ? grain : std::max<std::size_t>(1, n / (8 * workers));
      const bool guided = opt.schedule == Schedule::guided;
      const std::size_t tasks = std::min(workers, ceil_div(n, g));
      for (std::size_t t = 0; t < tasks; ++t) {
        group.run([&body, &token, &group, &skipped, &next, end, g, guided, workers] {
          for (;;) {
            if (group.is_cancelled()) {
              return;
            }
            std::size_t b = 0;
            std::size_t chunk = g;
            if (guided) {
              std::size_t current = next.load(std::memory_order_relaxed);
              do {
                if (current >= end) {
                  return;
                }
                chunk = std::max(g, (end - current) / (2 * workers));
              } while (
                  !next.compare_exchange_weak(current, current + chunk, std::memory_order_relaxed));
              b = current;
            } else {
              b = next.fetch_add(g, std::memory_order_relaxed);
              if (b >= end) {
                return;
              }
            }
            // The chunk is claimed; if the token fired meanwhile it is dropped.
            if (token.is_cancelled()) {
              skipped.store(true, std::memory_order_relaxed);
              return;
            }
            body(b, std::min(b + chunk, end));
          }
        });
      }
      break;
    }
    case Schedule::recursive: {
      const std::size_t g = grain != 0 ? grain : std::max<std::size_t>(1, n / (8 * workers));
      RecursiveSplitter<RangeBody> splitter{&group, &body, g, &token, &skipped};
      group.run([splitter, begin, end] { splitter(begin, end); });
      break;
    }
  }
  group.wait();
  if (skipped.load(std::memory_order_relaxed)) {
    throw_error(ErrorCode::cancelled, "parallel operation cancelled");
  }
}

}  // namespace detail

/// Calls body(b, e) for disjoint sub-ranges covering [begin, end).
template <class RangeBody>
void parallel_for_range(const ExecutionPolicy& policy, std::size_t begin, std::size_t end,
                        RangeBody&& body) {
  if (end <= begin) {
    return;
  }
  if (!policy.is_parallel()) {
    detail::throw_if_cancelled(policy.options().cancellation);
    body(begin, end);
    return;
  }
  detail::run_range(*policy.pool(), begin, end, body, policy.options());
}

/// Calls body(i) for every i in [begin, end).
template <class Body>
void parallel_for(const ExecutionPolicy& policy, std::size_t begin, std::size_t end, Body&& body) {
  parallel_for_range(policy, begin, end, [&body](std::size_t b, std::size_t e) {
    for (std::size_t i = b; i < e; ++i) {
      body(i);
    }
  });
}

/// Convenience overloads taking a pool directly.
template <class Body>
void parallel_for(ThreadPool& pool, std::size_t begin, std::size_t end, Body&& body,
                  ParallelOptions options = {}) {
  parallel_for(ExecutionPolicy(pool, std::move(options)), begin, end, std::forward<Body>(body));
}
template <class RangeBody>
void parallel_for_range(ThreadPool& pool, std::size_t begin, std::size_t end, RangeBody&& body,
                        ParallelOptions options = {}) {
  parallel_for_range(ExecutionPolicy(pool, std::move(options)), begin, end,
                     std::forward<RangeBody>(body));
}

/// Default number of iterations per reduction partition. Depends only on n,
/// never on the thread count, so results are reproducible across pools.
[[nodiscard]] constexpr std::size_t default_reduce_grain(std::size_t n) noexcept {
  constexpr std::size_t max_partitions = 256;
  constexpr std::size_t min_grain = 1024;
  return std::max(min_grain, ceil_div(n, max_partitions));
}

/// Deterministic parallel reduction.
///
/// [begin, end) is cut into partitions of `grain` iterations (policy grain,
/// or default_reduce_grain(n)). Each partition computes
/// `chunk(b, e, identity)`; partial results are then folded left-to-right
/// with `combine`. Because partitioning is independent of the number of
/// threads and the fold order is fixed, the result is bitwise identical for
/// the sequential policy and any pool size, including for floating point.
template <class T, class Chunk, class Combine>
[[nodiscard]] T parallel_reduce(const ExecutionPolicy& policy, std::size_t begin, std::size_t end,
                                T identity, Chunk&& chunk, Combine&& combine) {
  if (end <= begin) {
    return identity;
  }
  const std::size_t n = end - begin;
  const std::size_t grain =
      std::min(policy.options().grain != 0 ? policy.options().grain : default_reduce_grain(n), n);
  const std::size_t parts = ceil_div(n, grain);
  // A wrapper type, not std::vector<T>: for T = bool the vector would be the
  // bit-packed specialization, and concurrent writes to different elements
  // of it are a data race.
  struct Slot {
    T value;
  };
  std::vector<Slot> partial(parts, Slot{identity});
  ExecutionPolicy inner =
      policy.with_grain(policy.options().schedule == Schedule::static_block ? 0 : 1);
  parallel_for(inner, 0, parts, [&](std::size_t p) {
    const std::size_t b = begin + p * grain;
    partial[p].value = chunk(b, std::min(b + grain, end), identity);
  });
  T result = identity;
  for (auto& slot : partial) {
    result = combine(std::move(result), std::move(slot.value));
  }
  return result;
}

/// out[i] = f(in[i]). Throws AtlasError(dimension_mismatch) if sizes differ.
template <class In, class Out, class F>
void parallel_transform(const ExecutionPolicy& policy, std::span<const In> in, std::span<Out> out,
                        F&& f) {
  require(in.size() == out.size(), ErrorCode::dimension_mismatch,
          "parallel_transform: input and output sizes differ");
  parallel_for_range(policy, 0, in.size(), [&](std::size_t b, std::size_t e) {
    for (std::size_t i = b; i < e; ++i) {
      out[i] = f(in[i]);
    }
  });
}

}  // namespace atlas::runtime
