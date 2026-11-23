// Memory workloads: allocation patterns and memory bandwidth.

#include <cstdlib>
#include <memory>
#include <new>
#include <vector>

#include "atlas/core/random.hpp"
#include "atlas/memory.hpp"
#include "atlas/runtime.hpp"
#include "atlasbench/benchmark.hpp"

namespace atlasbench {
namespace {

constexpr std::size_t block_bytes = 64;

/// Allocation pattern shared by all allocators: allocate n blocks, free
/// every other one, allocate n/2 again (exercising reuse), then free all.
template <class Alloc, class Free>
std::size_t churn(std::size_t n, std::vector<void*>& slots, Alloc&& alloc, Free&& release) {
  std::size_t touched = 0;
  for (std::size_t i = 0; i < n; ++i) {
    slots[i] = alloc();
    static_cast<unsigned char*>(slots[i])[0] = static_cast<unsigned char>(i);
  }
  for (std::size_t i = 0; i < n; i += 2)
    release(slots[i]);
  for (std::size_t i = 0; i < n; i += 2) {
    slots[i] = alloc();
    static_cast<unsigned char*>(slots[i])[0] = static_cast<unsigned char>(i);
  }
  for (std::size_t i = 0; i < n; ++i) {
    touched += static_cast<unsigned char*>(slots[i])[0] == static_cast<unsigned char>(i)
                   ? std::size_t{1}
                   : std::size_t{0};
    release(slots[i]);
  }
  return touched;
}

enum class AllocKind { new_delete, pool_locked, pool_unlocked, arena };

class AllocCase final : public Case {
 public:
  AllocCase(const Instance& in, AllocKind kind) : n_(in.n), kind_(kind), slots_(in.n) {
    items_per_run = static_cast<double>(n_ + n_ / 2);
    items_unit = "allocation";
  }
  void run() override {
    switch (kind_) {
      case AllocKind::new_delete:
        ok_ = churn(
            n_, slots_, [] { return ::operator new(block_bytes); },
            [](void* p) { ::operator delete(p); });
        break;
      case AllocKind::pool_locked:
      case AllocKind::pool_unlocked: {
        atlas::memory::FixedBlockPool pool({.block_size = block_bytes,
                                            .blocks_per_chunk = 4096,
                                            .thread_safe = kind_ == AllocKind::pool_locked});
        ok_ = churn(
            n_, slots_, [&] { return pool.allocate(); }, [&](void* p) { pool.deallocate(p); });
        break;
      }
      case AllocKind::arena: {
        // Arenas cannot free individually; frees are no-ops and memory is
        // released at once. This measures the best case for bump allocation.
        atlas::memory::Arena arena(1 << 20);
        ok_ = churn(n_, slots_, [&] { return arena.allocate(block_bytes, 16); }, [](void*) {});
        break;
      }
    }
    do_not_optimize(ok_);
  }
  bool verify() override { return ok_ == n_; }

 private:
  std::size_t n_;
  AllocKind kind_;
  std::vector<void*> slots_;
  std::size_t ok_ = 0;
};

/// STREAM-style triad a[i] = b[i] + s * c[i] (McCalpin). Reports bytes moved
/// as 3 * 8 * n (two loads, one store; write-allocate traffic not counted,
/// as in STREAM).
class TriadCase final : public Case {
 public:
  explicit TriadCase(const Instance& in) : in_(in) {}
  void setup() override {
    a_.assign(in_.n, 0.0);
    b_.assign(in_.n, 1.0);
    c_.assign(in_.n, 2.0);
    items_per_run = 24.0 * static_cast<double>(in_.n);
    items_unit = "byte";
  }
  void run() override {
    const double s = 3.0;
    atlas::runtime::parallel_for_range(in_.policy(), 0, in_.n, [&](std::size_t lo, std::size_t hi) {
      for (std::size_t i = lo; i < hi; ++i)
        a_[i] = b_[i] + s * c_[i];
    });
  }
  bool verify() override { return a_.front() == 7.0 && a_.back() == 7.0; }

 private:
  Instance in_;
  atlas::memory::aligned_vector<double> a_, b_, c_;
};

class BufferReuseCase final : public Case {
 public:
  BufferReuseCase(const Instance& in, bool pooled) : n_(in.n), pooled_(pooled) {
    items_per_run = static_cast<double>(n_);
    items_unit = "acquire";
  }
  void run() override {
    atlas::Rng rng(7);
    std::size_t sum = 0;
    for (std::size_t i = 0; i < n_; ++i) {
      // Sizes vary between 4 KiB and 64 KiB, like solver scratch vectors.
      const std::size_t bytes = 4096 * (1 + rng.uniform_below(16));
      if (pooled_) {
        atlas::memory::Buffer b = pool_.acquire(bytes);
        b.data()[0] = std::byte{1};
        sum += static_cast<std::size_t>(b.data()[0]);
      } else {
        std::unique_ptr<std::byte[]> b(new std::byte[bytes]);
        b[0] = std::byte{1};
        sum += static_cast<std::size_t>(b[0]);
      }
    }
    sum_ = sum;
    do_not_optimize(sum_);
  }
  bool verify() override { return sum_ == n_; }

 private:
  std::size_t n_;
  bool pooled_;
  atlas::memory::BufferPool pool_;
  std::size_t sum_ = 0;
};

}  // namespace

void register_memory_benchmarks(Registry& registry) {
  const std::map<std::string, std::size_t> alloc_sizes{
      {"small", 100'000}, {"medium", 1'000'000}, {"large", 10'000'000}};
  const std::string pattern =
      "Allocate n 64-byte blocks, free every other one, allocate n/2 again, free all; each "
      "block is touched once.";
  registry.add(Spec{.name = "memory.alloc_new_delete",
                    .group = "baseline",
                    .description = "Global operator new/delete on the churn pattern.",
                    .methodology = pattern,
                    .baseline = "none",
                    .limitations = "Result depends heavily on the platform allocator (here: the C "
                                   "runtime's heap).",
                    .parallel = false,
                    .sizes = alloc_sizes,
                    .make = [](const Instance& in) {
                      return std::make_unique<AllocCase>(in, AllocKind::new_delete);
                    }});
  registry.add(
      Spec{.name = "memory.alloc_pool_locked",
           .group = "memory",
           .description = "Thread-safe FixedBlockPool on the churn pattern (uncontended).",
           .methodology = pattern + " Pool constructed inside run() (chunk growth measured).",
           .baseline = "memory.alloc_new_delete",
           .limitations = "Single thread: measures lock cost, not contention.",
           .parallel = false,
           .sizes = alloc_sizes,
           .make = [](const Instance& in) {
             return std::make_unique<AllocCase>(in, AllocKind::pool_locked);
           }});
  registry.add(Spec{.name = "memory.alloc_pool_unlocked",
                    .group = "memory",
                    .description = "Single-threaded FixedBlockPool (thread_safe = false).",
                    .methodology = pattern,
                    .baseline = "memory.alloc_new_delete",
                    .limitations = "Only valid for thread-confined pools.",
                    .parallel = false,
                    .sizes = alloc_sizes,
                    .make = [](const Instance& in) {
                      return std::make_unique<AllocCase>(in, AllocKind::pool_unlocked);
                    }});
  registry.add(Spec{.name = "memory.alloc_arena",
                    .group = "memory",
                    .description = "Arena bump allocation; frees are no-ops.",
                    .methodology = pattern,
                    .baseline = "memory.alloc_new_delete",
                    .limitations = "Not a like-for-like comparison: the arena never reuses freed "
                                   "blocks, so it uses 1.5x the memory.",
                    .parallel = false,
                    .sizes = alloc_sizes,
                    .make = [](const Instance& in) {
                      return std::make_unique<AllocCase>(in, AllocKind::arena);
                    }});
  registry.add(
      Spec{.name = "memory.buffer_pool",
           .group = "memory",
           .description = "BufferPool acquire/release of 4-64 KiB scratch buffers.",
           .methodology = "n acquisitions with sizes drawn from a fixed-seed sequence; "
                          "pool persists across runs (warm cache).",
           .baseline = "baseline.buffer_new",
           .limitations = "Warm pool after warm-up runs: steady-state hit rate is ~100%.",
           .parallel = false,
           .sizes = {{"small", 10'000}, {"medium", 100'000}, {"large", 1'000'000}},
           .make = [](const Instance& in) { return std::make_unique<BufferReuseCase>(in, true); }});
  registry.add(Spec{
      .name = "baseline.buffer_new",
      .group = "baseline",
      .description = "new[]/delete[] of the same buffer size sequence.",
      .methodology = "Same sizes as memory.buffer_pool.",
      .baseline = "none",
      .limitations = "Platform allocator may itself cache these sizes.",
      .parallel = false,
      .sizes = {{"small", 10'000}, {"medium", 100'000}, {"large", 1'000'000}},
      .make = [](const Instance& in) { return std::make_unique<BufferReuseCase>(in, false); }});
  registry.add(Spec{.name = "memory.stream_triad",
                    .group = "memory",
                    .description = "Sustained memory bandwidth via a STREAM-style triad.",
                    .methodology = "a = b + 3c over three aligned arrays of n doubles; reported "
                                   "bytes = 24n per run.",
                    .baseline = "none (compare across thread counts)",
                    .limitations = "Not the official STREAM benchmark; no NUMA placement control; "
                                   "small size fits in cache.",
                    .parallel = true,
                    .sizes = {{"small", 1u << 16}, {"medium", 1u << 23}, {"large", 1u << 26}},
                    .make = [](const Instance& in) { return std::make_unique<TriadCase>(in); }});
}

}  // namespace atlasbench
