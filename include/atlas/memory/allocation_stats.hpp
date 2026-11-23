#pragma once

/// @file allocation_stats.hpp
/// Thread-safe allocation counters.

#include <atomic>
#include <cstdint>

namespace atlas::memory {

struct AllocationStats {
  std::uint64_t allocations = 0;
  std::uint64_t deallocations = 0;
  std::uint64_t bytes_allocated = 0;    ///< cumulative
  std::uint64_t bytes_deallocated = 0;  ///< cumulative
  std::uint64_t current_bytes = 0;      ///< live bytes now
  std::uint64_t peak_bytes = 0;         ///< maximum of current_bytes
};

/// Lock-free counters. Each counter is individually atomic; a snapshot taken
/// while other threads allocate is not a single consistent cut.
class AllocationCounter {
 public:
  void record_allocation(std::uint64_t bytes) noexcept;
  void record_deallocation(std::uint64_t bytes) noexcept;
  [[nodiscard]] AllocationStats snapshot() const noexcept;
  void reset() noexcept;

 private:
  std::atomic<std::uint64_t> allocations_{0};
  std::atomic<std::uint64_t> deallocations_{0};
  std::atomic<std::uint64_t> bytes_allocated_{0};
  std::atomic<std::uint64_t> bytes_deallocated_{0};
  std::atomic<std::uint64_t> current_{0};
  std::atomic<std::uint64_t> peak_{0};
};

}  // namespace atlas::memory
