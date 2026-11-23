#pragma once

/// @file fixed_block_pool.hpp
/// A pool of equally sized memory blocks with O(1) allocate/deallocate.
///
/// Blocks are carved from large chunks and recycled through an intrusive
/// free list. Memory is returned to the system only when the pool is
/// destroyed. Typical use: many short-lived objects of one size (graph
/// frontier nodes, task records, small buffers).

#include <cstddef>
#include <cstdint>
#include <mutex>
#include <vector>

namespace atlas::memory {

struct PoolStats {
  std::uint64_t allocations = 0;
  std::uint64_t deallocations = 0;
  std::uint64_t reused = 0;  ///< allocations served by a previously freed block
  std::uint64_t chunks = 0;
  std::size_t in_use = 0;    ///< blocks currently allocated
  std::size_t capacity = 0;  ///< blocks carved so far
};

class FixedBlockPool {
 public:
  struct Options {
    std::size_t block_size = 64;
    std::size_t blocks_per_chunk = 1024;
    std::size_t alignment = alignof(std::max_align_t);
    /// Guard every operation with a mutex. Disable only for pools confined
    /// to one thread.
    bool thread_safe = true;
  };

  /// Throws AtlasError(invalid_argument) for zero sizes or a non-power-of-two
  /// alignment. block_size is rounded up to hold a pointer and to alignment.
  explicit FixedBlockPool(Options options);
  ~FixedBlockPool();

  FixedBlockPool(const FixedBlockPool&) = delete;
  FixedBlockPool& operator=(const FixedBlockPool&) = delete;

  /// Returns an aligned block of block_size() bytes. Throws std::bad_alloc.
  [[nodiscard]] void* allocate();
  /// Returns a block to the pool. Precondition: p came from this pool and is
  /// not already free. nullptr is ignored.
  void deallocate(void* p) noexcept;

  /// True if p lies inside one of this pool's chunks. O(number of chunks).
  [[nodiscard]] bool owns(const void* p) const;

  [[nodiscard]] std::size_t block_size() const noexcept { return block_size_; }
  [[nodiscard]] PoolStats stats() const;

 private:
  struct FreeBlock {
    FreeBlock* next;
  };
  void grow();  // caller holds the lock (if any)

  std::size_t block_size_;
  std::size_t blocks_per_chunk_;
  std::size_t alignment_;
  bool thread_safe_;
  mutable std::mutex mutex_;
  FreeBlock* free_list_ = nullptr;
  std::vector<std::byte*> chunks_;
  std::size_t next_unused_ = 0;  // index of the next never-used block in the newest chunk
  PoolStats stats_{};
};

}  // namespace atlas::memory
