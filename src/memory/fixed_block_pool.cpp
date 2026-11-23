#include "atlas/memory/fixed_block_pool.hpp"

#include <cstdlib>
#include <functional>

#include "atlas/core/error.hpp"
#include "atlas/core/types.hpp"
#include "atlas/memory/aligned.hpp"

namespace atlas::memory {
namespace {

/// Locks the mutex only when the pool is thread-safe.
class MaybeLock {
 public:
  MaybeLock(std::mutex& m, bool enabled) : mutex_(enabled ? &m : nullptr) {
    if (mutex_ != nullptr) {
      mutex_->lock();
    }
  }
  ~MaybeLock() {
    if (mutex_ != nullptr) {
      mutex_->unlock();
    }
  }
  MaybeLock(const MaybeLock&) = delete;
  MaybeLock& operator=(const MaybeLock&) = delete;

 private:
  std::mutex* mutex_;
};

}  // namespace

FixedBlockPool::FixedBlockPool(Options options)
    : block_size_(options.block_size),
      blocks_per_chunk_(options.blocks_per_chunk),
      alignment_(options.alignment),
      thread_safe_(options.thread_safe) {
  require(options.block_size > 0, ErrorCode::invalid_argument, "FixedBlockPool: block_size is 0");
  require(options.blocks_per_chunk > 0, ErrorCode::invalid_argument,
          "FixedBlockPool: blocks_per_chunk is 0");
  require(is_power_of_two(options.alignment), ErrorCode::invalid_argument,
          "FixedBlockPool: alignment must be a power of two");
  if (alignment_ < alignof(FreeBlock)) {
    alignment_ = alignof(FreeBlock);
  }
  if (block_size_ < sizeof(FreeBlock)) {
    block_size_ = sizeof(FreeBlock);
  }
  std::size_t rounded = 0;
  require(checked_align_up(block_size_, alignment_, rounded), ErrorCode::invalid_argument,
          "FixedBlockPool: block_size is too large");
  block_size_ = rounded;
  std::size_t chunk_bytes = 0;
  require(checked_mul(block_size_, blocks_per_chunk_, chunk_bytes), ErrorCode::invalid_argument,
          "FixedBlockPool: block_size * blocks_per_chunk overflows");
}

FixedBlockPool::~FixedBlockPool() {
  for (std::byte* chunk : chunks_) {
    aligned_deallocate(chunk);
  }
}

void FixedBlockPool::grow() {
  auto* chunk =
      static_cast<std::byte*>(aligned_allocate(block_size_ * blocks_per_chunk_, alignment_));
  chunks_.push_back(chunk);
  next_unused_ = 0;
  ++stats_.chunks;
}

void* FixedBlockPool::allocate() {
  MaybeLock lock(mutex_, thread_safe_);
  ++stats_.allocations;
  ++stats_.in_use;
  if (free_list_ != nullptr) {
    FreeBlock* block = free_list_;
    free_list_ = block->next;
    ++stats_.reused;
    return block;
  }
  if (chunks_.empty() || next_unused_ == blocks_per_chunk_) {
    try {
      grow();
    } catch (...) {
      --stats_.allocations;
      --stats_.in_use;
      throw;
    }
  }
  // Blocks of a fresh chunk are handed out lazily so that growing does not
  // touch (and fault in) the whole chunk up front.
  std::byte* block = chunks_.back() + next_unused_ * block_size_;
  ++next_unused_;
  ++stats_.capacity;
  return block;
}

void FixedBlockPool::deallocate(void* p) noexcept {
  if (p == nullptr) {
    return;
  }
#ifndef NDEBUG
  // Debug builds verify the precondition (O(number of chunks)).
  if (!owns(p)) {
    std::abort();  // deallocate() of a pointer not owned by this pool
  }
#endif
  MaybeLock lock(mutex_, thread_safe_);
  auto* block = static_cast<FreeBlock*>(p);
  block->next = free_list_;
  free_list_ = block;
  ++stats_.deallocations;
  --stats_.in_use;
}

bool FixedBlockPool::owns(const void* p) const {
  MaybeLock lock(mutex_, thread_safe_);
  const auto* byte = static_cast<const std::byte*>(p);
  const std::size_t chunk_bytes = block_size_ * blocks_per_chunk_;
  for (const std::byte* chunk : chunks_) {
    if (std::greater_equal<const std::byte*>{}(byte, chunk) &&
        std::less<const std::byte*>{}(byte, chunk + chunk_bytes)) {
      return (static_cast<std::size_t>(byte - chunk) % block_size_) == 0;
    }
  }
  return false;
}

PoolStats FixedBlockPool::stats() const {
  MaybeLock lock(mutex_, thread_safe_);
  return stats_;
}

}  // namespace atlas::memory
