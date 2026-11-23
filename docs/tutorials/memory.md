# Memory tutorial

The memory module provides allocators with different trade-offs. Pick by object lifetime:

| Allocator | Allocation | Free | Thread-safe | Use for |
|---|---|---|---|---|
| `FixedBlockPool` | O(1), one size | O(1), individual | yes (optional) | many same-sized objects |
| `Arena` | bump pointer | all at once (`reset`) | no | scratch data with a common lifetime |
| `BufferPool` | size-class cache | RAII handle | yes | reusable scratch buffers of varying size |
| `aligned_allocate` / `AlignedAllocator` | system | system | yes | SIMD-/cache-aligned arrays |

## FixedBlockPool

```cpp
atlas::memory::FixedBlockPool pool({.block_size = sizeof(Particle), .blocks_per_chunk = 256});
auto* p = new (pool.allocate()) Particle{...};
p->~Particle();
pool.deallocate(p);
auto s = pool.stats();     // allocations, reused, chunks, in_use, capacity
```

Set `.thread_safe = false` for pools used by a single thread; this removes a mutex lock per operation. Memory goes back to the system only when the pool is destroyed.

## Arena

```cpp
atlas::memory::Arena arena;                  // 64 KiB first chunk, doubling
double* tmp = arena.allocate_array<double>(n);
auto* node = arena.create<Node>(args...);    // Node must be trivially destructible
arena.reset();                               // reuse all chunks, nothing freed
```

## BufferPool

```cpp
atlas::memory::BufferPool buffers;
{
  atlas::memory::Buffer b = buffers.acquire(8 * n);   // rounded up to a power of two
  std::span<double> v = b.as<double>();
}                                                     // returned to the cache here
```

Buffers larger than `max_cached_buffer_bytes` (default 64 MiB) are not cached. The pool must outlive every `Buffer` it hands out.

## Tracking allocations

```cpp
atlas::memory::TrackingResource tracker;     // wraps std::pmr::new_delete_resource()
std::pmr::vector<double> v(&tracker);
// ...
auto s = tracker.stats();                    // allocations, bytes, current, peak
```

## Aligned containers and padding

```cpp
atlas::memory::aligned_vector<double> v(n);                 // data() is 64-byte aligned
std::vector<atlas::memory::CachePadded<std::uint64_t>> per_thread(threads);  // no false sharing
```

`cache_line_size` is 64. That is correct for current x86-64 CPUs and most AArch64 server parts. Apple M-series CPUs use 128-byte lines, so this value under-pads there.

## Measured behaviour

`memory.alloc_*` benchmarks compare these allocators on one allocation pattern. See [measured results](../performance/results.md) and the limitations listed with each benchmark (`atlas-bench --list`).
