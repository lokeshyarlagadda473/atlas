#include "atlas/memory/allocation_stats.hpp"

namespace atlas::memory {

void AllocationCounter::record_allocation(std::uint64_t bytes) noexcept {
  allocations_.fetch_add(1, std::memory_order_relaxed);
  bytes_allocated_.fetch_add(bytes, std::memory_order_relaxed);
  const std::uint64_t now = current_.fetch_add(bytes, std::memory_order_relaxed) + bytes;
  std::uint64_t peak = peak_.load(std::memory_order_relaxed);
  while (now > peak && !peak_.compare_exchange_weak(peak, now, std::memory_order_relaxed)) {
  }
}

void AllocationCounter::record_deallocation(std::uint64_t bytes) noexcept {
  deallocations_.fetch_add(1, std::memory_order_relaxed);
  bytes_deallocated_.fetch_add(bytes, std::memory_order_relaxed);
  current_.fetch_sub(bytes, std::memory_order_relaxed);
}

AllocationStats AllocationCounter::snapshot() const noexcept {
  AllocationStats s;
  s.allocations = allocations_.load(std::memory_order_relaxed);
  s.deallocations = deallocations_.load(std::memory_order_relaxed);
  s.bytes_allocated = bytes_allocated_.load(std::memory_order_relaxed);
  s.bytes_deallocated = bytes_deallocated_.load(std::memory_order_relaxed);
  s.current_bytes = current_.load(std::memory_order_relaxed);
  s.peak_bytes = peak_.load(std::memory_order_relaxed);
  return s;
}

void AllocationCounter::reset() noexcept {
  allocations_ = 0;
  deallocations_ = 0;
  bytes_allocated_ = 0;
  bytes_deallocated_ = 0;
  peak_.store(current_.load());
}

}  // namespace atlas::memory
