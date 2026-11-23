#pragma once

/// @file aligned.hpp
/// Portable aligned allocation, an aligned STL allocator, and cache-line
/// padding helpers.

#include <cstddef>
#include <cstdint>
#include <limits>
#include <new>
#include <vector>

#include "atlas/core/types.hpp"

namespace atlas::memory {

/// Allocates `bytes` bytes aligned to `alignment`.
/// Preconditions: alignment is a power of two. Throws std::bad_alloc on
/// exhaustion and AtlasError(invalid_argument) for a bad alignment.
/// `bytes == 0` returns a unique non-null pointer that must still be freed.
[[nodiscard]] void* aligned_allocate(std::size_t bytes, std::size_t alignment);

/// Releases memory from aligned_allocate. nullptr is ignored.
void aligned_deallocate(void* pointer) noexcept;

[[nodiscard]] inline bool is_aligned(const void* pointer, std::size_t alignment) noexcept {
  return (reinterpret_cast<std::uintptr_t>(pointer) & (alignment - 1)) == 0;
}

/// Standard-library allocator returning `Alignment`-aligned storage.
template <class T, std::size_t Alignment = cache_line_size>
class AlignedAllocator {
  static_assert(is_power_of_two(Alignment), "Alignment must be a power of two");
  static_assert(Alignment >= alignof(T), "Alignment must be at least alignof(T)");

 public:
  using value_type = T;
  template <class U>
  struct rebind {
    using other = AlignedAllocator<U, Alignment>;
  };

  AlignedAllocator() noexcept = default;
  template <class U>
  AlignedAllocator(const AlignedAllocator<U, Alignment>&) noexcept {}  // NOLINT

  [[nodiscard]] T* allocate(std::size_t n) {
    if (n > std::numeric_limits<std::size_t>::max() / sizeof(T)) {
      throw std::bad_array_new_length();
    }
    return static_cast<T*>(aligned_allocate(n * sizeof(T), Alignment));
  }
  void deallocate(T* p, std::size_t /*n*/) noexcept { aligned_deallocate(p); }

  template <class U>
  bool operator==(const AlignedAllocator<U, Alignment>&) const noexcept {
    return true;
  }
};

/// std::vector whose data() is aligned to a cache line.
template <class T>
using aligned_vector = std::vector<T, AlignedAllocator<T, cache_line_size>>;

/// Wraps a value in its own cache line so that neighbouring values written
/// by different threads do not falsely share a line.
template <class T>
struct alignas(cache_line_size) CachePadded {
  T value{};
};

}  // namespace atlas::memory
