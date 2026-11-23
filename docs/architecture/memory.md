# Memory architecture

Source: `include/atlas/memory/*.hpp`, `src/memory/*.cpp`.

| Component | Design | Thread safety |
|---|---|---|
| `aligned_allocate` | `_aligned_malloc` on Windows, `std::aligned_alloc` elsewhere (size rounded to a multiple of the alignment); `bytes == 0` allocates 1 byte | yes |
| `AlignedAllocator<T, A>` / `aligned_vector<T>` | STL allocator over `aligned_allocate`; stateless, so all instances compare equal | yes |
| `CachePadded<T>` | `alignas(64)` wrapper | – |
| `FixedBlockPool` | chunks of `blocks_per_chunk` blocks, carved lazily; intrusive LIFO free list; optional mutex | optional |
| `Arena` | chunk list, bump pointer, doubling chunk size; `reset()` rewinds and keeps chunks | no |
| `BufferPool` | power-of-two size classes (≥ 64 B), per-class free lists, caps on buffer size and total cached bytes | yes (mutex) |
| `TrackingResource` | `std::pmr::memory_resource` adaptor with an `AllocationCounter` | if upstream is |
| `AllocationCounter` | relaxed atomics, CAS-maximized peak | yes |

## Design notes

- **Lazy carving.** `FixedBlockPool` hands out never-used blocks from the newest chunk in order, rather than threading the whole chunk into the free list when it grows. Growing therefore does not touch (page in) the whole chunk.
- **LIFO reuse.** The most recently freed block is reused first, which tends to keep it in cache.
- **Bounded caching.** `BufferPool` never caches more than `max_total_cached_bytes`; buffers that do not fit are freed immediately.
- **Untrusted sizes.** Parsers (Matrix Market, edge lists) never reserve memory based on header values beyond a fixed cap.

## Platform-dependent behaviour

- Cache-line size is assumed to be 64 bytes (`atlas::cache_line_size`). `platform_info().cache_line_bytes` reports the queried L1D line size where the OS exposes it (Windows, Linux, macOS).
- The cost of the system allocator (`new`/`delete`) differs widely between platforms and C runtimes. Allocator comparisons in AtlasBench apply only to the machine they were measured on.
- No NUMA placement is performed. First-touch placement by the OS determines where pages live.

Atlas makes no claims about cache behaviour beyond what the AtlasBench measurements in [results](../performance/results.md) show.
