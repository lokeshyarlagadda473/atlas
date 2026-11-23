#pragma once

/// @file arena.hpp
/// Monotonic (bump-pointer) arena allocator.
///
/// Allocation is a pointer increment; individual frees are not supported.
/// reset() makes all memory reusable without returning it to the system.
/// An Arena is not thread-safe; use one arena per thread.

#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

#include "atlas/core/types.hpp"

namespace atlas::memory {

class Arena {
 public:
  /// `initial_chunk_bytes` is the size of the first chunk; later chunks
  /// double in size (or fit the request if larger).
  explicit Arena(std::size_t initial_chunk_bytes = std::size_t{64} * 1024);
  ~Arena();

  Arena(const Arena&) = delete;
  Arena& operator=(const Arena&) = delete;
  Arena(Arena&& other) noexcept;
  Arena& operator=(Arena&& other) noexcept;

  /// Returns `bytes` bytes aligned to `alignment` (power of two).
  [[nodiscard]] void* allocate(std::size_t bytes,
                               std::size_t alignment = alignof(std::max_align_t));

  /// Constructs a T in the arena. T must be trivially destructible because
  /// the arena never runs destructors.
  template <class T, class... Args>
  [[nodiscard]] T* create(Args&&... args) {
    static_assert(std::is_trivially_destructible_v<T>,
                  "Arena::create requires a trivially destructible type");
    void* p = allocate(sizeof(T), alignof(T));
    return ::new (p) T(std::forward<Args>(args)...);
  }

  /// Allocates an uninitialized array of n trivially destructible Ts.
  template <class T>
  [[nodiscard]] T* allocate_array(std::size_t n) {
    static_assert(std::is_trivially_destructible_v<T>);
    std::size_t bytes = 0;
    if (!checked_mul(sizeof(T), n, bytes)) {
      throw std::bad_alloc();
    }
    return static_cast<T*>(allocate(bytes, alignof(T)));
  }

  /// Makes all memory reusable; keeps chunks for reuse.
  void reset() noexcept;
  /// Frees all chunks.
  void release() noexcept;

  [[nodiscard]] std::size_t bytes_used() const noexcept;      ///< since last reset
  [[nodiscard]] std::size_t bytes_reserved() const noexcept;  ///< total chunk capacity
  [[nodiscard]] std::size_t chunk_count() const noexcept { return chunks_.size(); }

 private:
  struct Chunk {
    std::byte* data;
    std::size_t size;
  };

  std::vector<Chunk> chunks_;
  std::size_t current_ = 0;  // index of the active chunk
  std::size_t offset_ = 0;   // bytes used in the active chunk
  std::size_t used_before_current_ = 0;
  std::size_t next_chunk_size_;
};

}  // namespace atlas::memory
