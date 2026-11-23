#include <set>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/core/error.hpp"
#include "atlas/memory.hpp"

using namespace atlas;
using namespace atlas::memory;

TEST(Aligned, AllocateRespectsAlignment) {
  for (std::size_t align : {8u, 16u, 64u, 256u, 4096u}) {
    void* p = aligned_allocate(100, align);
    EXPECT_TRUE(is_aligned(p, align));
    aligned_deallocate(p);
  }
  void* zero = aligned_allocate(0, 64);
  EXPECT_NE(zero, nullptr);
  aligned_deallocate(zero);
  aligned_deallocate(nullptr);
  EXPECT_THROW((void)aligned_allocate(10, 3), AtlasError);
}

TEST(Aligned, VectorDataIsCacheAligned) {
  aligned_vector<double> v(1000, 1.0);
  EXPECT_TRUE(is_aligned(v.data(), cache_line_size));
  static_assert(alignof(CachePadded<int>) == cache_line_size);
  static_assert(sizeof(CachePadded<int>) == cache_line_size);
}

TEST(TrackingResource, CountsAllocations) {
  TrackingResource tracker;
  {
    std::pmr::vector<int> v(&tracker);
    v.resize(1000);
    auto s = tracker.stats();
    EXPECT_GE(s.allocations, 1u);
    EXPECT_GE(s.current_bytes, 4000u);
  }
  auto s = tracker.stats();
  EXPECT_EQ(s.current_bytes, 0u);
  EXPECT_EQ(s.allocations, s.deallocations);
  EXPECT_GE(s.peak_bytes, 4000u);
}

TEST(FixedBlockPool, ReusesBlocks) {
  FixedBlockPool pool({.block_size = 24, .blocks_per_chunk = 4, .alignment = 16});
  EXPECT_EQ(pool.block_size(), 32u);  // rounded to alignment
  std::vector<void*> blocks;
  for (int i = 0; i < 10; ++i) {
    void* p = pool.allocate();
    EXPECT_TRUE(is_aligned(p, 16));
    EXPECT_TRUE(pool.owns(p));
    blocks.push_back(p);
  }
  EXPECT_EQ(std::set<void*>(blocks.begin(), blocks.end()).size(), 10u);
  EXPECT_EQ(pool.stats().chunks, 3u);
  for (void* p : blocks)
    pool.deallocate(p);
  EXPECT_EQ(pool.stats().in_use, 0u);
  void* again = pool.allocate();
  EXPECT_EQ(again, blocks.back());  // LIFO free list
  EXPECT_EQ(pool.stats().reused, 1u);
  int local = 0;
  EXPECT_FALSE(pool.owns(&local));
  pool.deallocate(again);
}

TEST(FixedBlockPool, ConcurrentUseIsSafe) {
  FixedBlockPool pool({.block_size = 64, .blocks_per_chunk = 64});
  std::vector<std::thread> threads;
  for (int t = 0; t < 4; ++t) {
    threads.emplace_back([&pool, t] {
      std::vector<int*> mine;
      for (int i = 0; i < 2000; ++i) {
        auto* p = static_cast<int*>(pool.allocate());
        *p = t;
        mine.push_back(p);
        if (i % 3 == 0) {
          ASSERT_EQ(*mine.back(), t);
          pool.deallocate(mine.back());
          mine.pop_back();
        }
      }
      for (int* p : mine) {
        ASSERT_EQ(*p, t);  // no other thread received this block
        pool.deallocate(p);
      }
    });
  }
  for (auto& th : threads)
    th.join();
  EXPECT_EQ(pool.stats().in_use, 0u);
}

TEST(FixedBlockPool, RejectsBadOptions) {
  EXPECT_THROW(FixedBlockPool({.block_size = 0}), AtlasError);
  EXPECT_THROW(FixedBlockPool({.block_size = 8, .alignment = 12}), AtlasError);
}

TEST(Arena, BumpAllocatesAlignedAndResets) {
  Arena arena(256);
  auto* a = arena.create<int>(7);
  EXPECT_EQ(*a, 7);
  void* b = arena.allocate(10, 64);
  EXPECT_TRUE(is_aligned(b, 64));
  void* big = arena.allocate(10000, 16);  // larger than the first chunk
  EXPECT_TRUE(is_aligned(big, 16));
  EXPECT_GE(arena.chunk_count(), 2u);
  EXPECT_GE(arena.bytes_used(), 10000u + 10 + sizeof(int));
  const std::size_t reserved = arena.bytes_reserved();
  arena.reset();
  EXPECT_EQ(arena.bytes_used(), 0u);
  (void)arena.allocate(5000, 8);  // reuses reserved chunks
  EXPECT_EQ(arena.bytes_reserved(), reserved);
  Arena moved(std::move(arena));
  EXPECT_EQ(moved.bytes_reserved(), reserved);
  EXPECT_EQ(arena.chunk_count(), 0u);  // NOLINT(bugprone-use-after-move)
}

TEST(BufferPool, CachesBySizeClass) {
  BufferPool pool;
  std::byte* first = nullptr;
  {
    Buffer b = pool.acquire(1000);
    EXPECT_EQ(b.size(), 1000u);
    EXPECT_EQ(b.capacity(), 1024u);
    EXPECT_TRUE(is_aligned(b.data(), 64));
    first = b.data();
    EXPECT_EQ(b.as<double>().size(), 125u);
  }
  EXPECT_EQ(pool.stats().cached_bytes, 1024u);
  Buffer c = pool.acquire(900);  // same class -> reused
  EXPECT_EQ(c.data(), first);
  auto s = pool.stats();
  EXPECT_EQ(s.hits, 1u);
  EXPECT_EQ(s.misses, 1u);
  EXPECT_EQ(s.outstanding, 1u);
  Buffer moved = std::move(c);
  EXPECT_EQ(c.data(), nullptr);  // NOLINT(bugprone-use-after-move)
  moved.reset();
  pool.trim();
  EXPECT_EQ(pool.stats().cached_bytes, 0u);
}

TEST(BufferPool, LargeRequestsBypassCache) {
  BufferPool pool(
      {.alignment = 64, .max_cached_buffer_bytes = 4096, .max_total_cached_bytes = 8192});
  {
    Buffer b = pool.acquire(10000);
  }
  EXPECT_EQ(pool.stats().uncached, 1u);
  EXPECT_EQ(pool.stats().cached_bytes, 0u);
  {
    Buffer a = pool.acquire(4096), b = pool.acquire(4096), c = pool.acquire(4096);
  }
  EXPECT_LE(pool.stats().cached_bytes, 8192u);  // total cap respected
}
