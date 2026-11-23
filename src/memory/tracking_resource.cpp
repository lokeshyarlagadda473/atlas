#include "atlas/memory/tracking_resource.hpp"

#include "atlas/core/error.hpp"

namespace atlas::memory {

TrackingResource::TrackingResource(std::pmr::memory_resource* upstream) : upstream_(upstream) {
  require(upstream != nullptr, ErrorCode::invalid_argument, "TrackingResource: null upstream");
}

void* TrackingResource::do_allocate(std::size_t bytes, std::size_t alignment) {
  void* p = upstream_->allocate(bytes, alignment);
  counter_.record_allocation(bytes);
  return p;
}

void TrackingResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
  upstream_->deallocate(p, bytes, alignment);
  counter_.record_deallocation(bytes);
}

bool TrackingResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
  return this == &other;
}

}  // namespace atlas::memory
