#pragma once

/// @file tracking_resource.hpp
/// A std::pmr::memory_resource adaptor that counts allocations.

#include <memory_resource>

#include "atlas/memory/allocation_stats.hpp"

namespace atlas::memory {

/// Forwards to an upstream resource and records every allocation and
/// deallocation. Thread-safe if the upstream resource is.
class TrackingResource final : public std::pmr::memory_resource {
 public:
  explicit TrackingResource(std::pmr::memory_resource* upstream = std::pmr::new_delete_resource());

  [[nodiscard]] AllocationStats stats() const noexcept { return counter_.snapshot(); }
  void reset_stats() noexcept { counter_.reset(); }
  [[nodiscard]] std::pmr::memory_resource* upstream() const noexcept { return upstream_; }

 private:
  void* do_allocate(std::size_t bytes, std::size_t alignment) override;
  void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
  [[nodiscard]] bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

  std::pmr::memory_resource* upstream_;
  AllocationCounter counter_;
};

}  // namespace atlas::memory
