#pragma once

/// @file buffer_pool.hpp
/// A thread-safe cache of reusable, aligned byte buffers.
///
/// Requests are rounded up to a power-of-two size class (minimum 64 bytes).
/// Returned buffers are cached per class up to a total byte limit; requests
/// above max_cached_buffer_bytes bypass the cache. Useful for iterative
/// algorithms that repeatedly need scratch space of similar sizes.
///
/// The pool must outlive every Buffer it hands out.

#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <span>
#include <vector>

namespace atlas::memory {

class BufferPool;

/// Move-only RAII handle to a pooled buffer.
class Buffer {
 public:
  Buffer() noexcept = default;
  ~Buffer() { reset(); }
  Buffer(Buffer&& other) noexcept;
  Buffer& operator=(Buffer&& other) noexcept;
  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;

  [[nodiscard]] std::byte* data() const noexcept { return data_; }
  [[nodiscard]] std::size_t size() const noexcept { return size_; }          ///< requested
  [[nodiscard]] std::size_t capacity() const noexcept { return capacity_; }  ///< size class
  [[nodiscard]] std::span<std::byte> bytes() const noexcept { return {data_, size_}; }

  template <class T>
  [[nodiscard]] std::span<T> as() const noexcept {
    return {reinterpret_cast<T*>(data_), size_ / sizeof(T)};
  }

  /// Returns the buffer to its pool now.
  void reset() noexcept;

 private:
  friend class BufferPool;
  Buffer(BufferPool* pool, std::byte* data, std::size_t size, std::size_t capacity) noexcept
      : pool_(pool), data_(data), size_(size), capacity_(capacity) {}

  BufferPool* pool_ = nullptr;
  std::byte* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

struct BufferPoolStats {
  std::uint64_t hits = 0;      ///< acquisitions served from the cache
  std::uint64_t misses = 0;    ///< acquisitions that allocated
  std::uint64_t uncached = 0;  ///< acquisitions above the cacheable size
  std::size_t cached_bytes = 0;
  std::size_t outstanding = 0;  ///< buffers currently handed out
};

class BufferPool {
 public:
  struct Options {
    std::size_t alignment = 64;
    std::size_t max_cached_buffer_bytes = std::size_t{64} << 20U;  // 64 MiB
    std::size_t max_total_cached_bytes = std::size_t{256} << 20U;  // 256 MiB
  };

  BufferPool();
  explicit BufferPool(Options options);
  /// Frees cached buffers. Outstanding buffers at destruction are a usage
  /// error and are reported through the default logger.
  ~BufferPool();

  BufferPool(const BufferPool&) = delete;
  BufferPool& operator=(const BufferPool&) = delete;

  /// Returns a buffer of at least `bytes` bytes (contents unspecified).
  [[nodiscard]] Buffer acquire(std::size_t bytes);

  /// Frees all cached (not outstanding) buffers.
  void trim();

  [[nodiscard]] BufferPoolStats stats() const;

 private:
  friend class Buffer;
  void release(std::byte* data, std::size_t capacity) noexcept;
  static std::size_t size_class(std::size_t bytes) noexcept;

  static constexpr std::size_t num_classes = 64;
  Options options_;
  mutable std::mutex mutex_;
  std::array<std::vector<std::byte*>, num_classes> free_;
  BufferPoolStats stats_{};
};

}  // namespace atlas::memory
