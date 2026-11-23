#include "atlas/memory/buffer_pool.hpp"

#include <bit>
#include <new>
#include <utility>

#include "atlas/core/error.hpp"
#include "atlas/core/logging.hpp"
#include "atlas/core/types.hpp"
#include "atlas/memory/aligned.hpp"

namespace atlas::memory {

Buffer::Buffer(Buffer&& other) noexcept
    : pool_(std::exchange(other.pool_, nullptr)),
      data_(std::exchange(other.data_, nullptr)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
  if (this != &other) {
    reset();
    pool_ = std::exchange(other.pool_, nullptr);
    data_ = std::exchange(other.data_, nullptr);
    size_ = std::exchange(other.size_, 0);
    capacity_ = std::exchange(other.capacity_, 0);
  }
  return *this;
}

void Buffer::reset() noexcept {
  if (pool_ != nullptr && data_ != nullptr) {
    pool_->release(data_, capacity_);
  }
  pool_ = nullptr;
  data_ = nullptr;
  size_ = 0;
  capacity_ = 0;
}

BufferPool::BufferPool() : BufferPool(Options{}) {}

BufferPool::BufferPool(Options options) : options_(options) {
  require(is_power_of_two(options.alignment), ErrorCode::invalid_argument,
          "BufferPool: alignment must be a power of two");
  require(options.max_cached_buffer_bytes <= (std::size_t{1} << 62U), ErrorCode::invalid_argument,
          "BufferPool: max_cached_buffer_bytes is too large");
}

BufferPool::~BufferPool() {
  if (stats_.outstanding != 0) {
    log_error("BufferPool destroyed with ", stats_.outstanding,
              " outstanding buffer(s); they now dangle");
  }
  trim();
}

std::size_t BufferPool::size_class(std::size_t bytes) noexcept {
  // Smallest power of two >= max(bytes, 64); returns its log2.
  const std::size_t rounded = std::bit_ceil(std::max<std::size_t>(bytes, 64));
  return static_cast<std::size_t>(std::countr_zero(rounded));
}

Buffer BufferPool::acquire(std::size_t bytes) {
  if (bytes > options_.max_cached_buffer_bytes) {
    auto* data = static_cast<std::byte*>(aligned_allocate(bytes, options_.alignment));
    std::lock_guard<std::mutex> lock(mutex_);
    ++stats_.uncached;
    ++stats_.outstanding;
    return Buffer(this, data, bytes, bytes);
  }
  const std::size_t cls = size_class(bytes);
  const std::size_t capacity = std::size_t{1} << cls;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    auto& list = free_[cls];
    if (!list.empty()) {
      std::byte* data = list.back();
      list.pop_back();
      stats_.cached_bytes -= capacity;
      ++stats_.hits;
      ++stats_.outstanding;
      return Buffer(this, data, bytes, capacity);
    }
  }
  auto* data = static_cast<std::byte*>(aligned_allocate(capacity, options_.alignment));
  std::lock_guard<std::mutex> lock(mutex_);
  ++stats_.misses;
  ++stats_.outstanding;
  return Buffer(this, data, bytes, capacity);
}

void BufferPool::release(std::byte* data, std::size_t capacity) noexcept {
  bool cache = capacity <= options_.max_cached_buffer_bytes && std::has_single_bit(capacity);
  {
    std::lock_guard<std::mutex> lock(mutex_);
    --stats_.outstanding;
    if (cache && stats_.cached_bytes + capacity <= options_.max_total_cached_bytes) {
      bool cached = false;
      try {
        free_[static_cast<std::size_t>(std::countr_zero(capacity))].push_back(data);
        cached = true;
      } catch (const std::bad_alloc&) {
        cached = false;  // could not grow the free list: release the buffer instead
      }
      if (cached) {
        stats_.cached_bytes += capacity;
        return;
      }
    }
  }
  aligned_deallocate(data);
}

void BufferPool::trim() {
  std::lock_guard<std::mutex> lock(mutex_);
  for (auto& list : free_) {
    for (std::byte* p : list) {
      aligned_deallocate(p);
    }
    list.clear();
  }
  stats_.cached_bytes = 0;
}

BufferPoolStats BufferPool::stats() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return stats_;
}

}  // namespace atlas::memory
