#include "atlas/memory/arena.hpp"

#include <algorithm>
#include <cstdint>

#include "atlas/core/error.hpp"
#include "atlas/core/types.hpp"
#include "atlas/memory/aligned.hpp"

namespace atlas::memory {
namespace {
constexpr std::size_t chunk_alignment = 64;
}

Arena::Arena(std::size_t initial_chunk_bytes)
    : next_chunk_size_(std::max<std::size_t>(initial_chunk_bytes, 256)) {}

Arena::~Arena() {
  release();
}

Arena::Arena(Arena&& other) noexcept
    : chunks_(std::move(other.chunks_)),
      current_(other.current_),
      offset_(other.offset_),
      used_before_current_(other.used_before_current_),
      next_chunk_size_(other.next_chunk_size_) {
  other.chunks_.clear();
  other.current_ = 0;
  other.offset_ = 0;
  other.used_before_current_ = 0;
}

Arena& Arena::operator=(Arena&& other) noexcept {
  if (this != &other) {
    release();
    chunks_ = std::move(other.chunks_);
    current_ = other.current_;
    offset_ = other.offset_;
    used_before_current_ = other.used_before_current_;
    next_chunk_size_ = other.next_chunk_size_;
    other.chunks_.clear();
    other.current_ = 0;
    other.offset_ = 0;
    other.used_before_current_ = 0;
  }
  return *this;
}

void* Arena::allocate(std::size_t bytes, std::size_t alignment) {
  require(is_power_of_two(alignment), ErrorCode::invalid_argument,
          "Arena::allocate: alignment must be a power of two");
  if (bytes == 0) {
    bytes = 1;
  }
  // Try the active chunk, then any later (previously reserved) chunk.
  while (current_ < chunks_.size()) {
    Chunk& chunk = chunks_[current_];
    const auto base = reinterpret_cast<std::uintptr_t>(chunk.data);
    const std::size_t aligned_offset =
        static_cast<std::size_t>(align_up(base + offset_, alignment) - base);
    if (aligned_offset <= chunk.size && bytes <= chunk.size - aligned_offset) {
      offset_ = aligned_offset + bytes;
      return chunk.data + aligned_offset;
    }
    if (current_ + 1 >= chunks_.size()) {
      break;
    }
    used_before_current_ += offset_;
    ++current_;
    offset_ = 0;
  }
  // Need a new chunk large enough for the request including alignment slack.
  std::size_t needed = 0;
  if (!checked_add(bytes, std::max(alignment, chunk_alignment), needed)) {
    throw std::bad_alloc();
  }
  const std::size_t size = std::max(next_chunk_size_, needed);
  // Make room in the chunk list first: if push_back threw after the
  // allocation, the new chunk would leak.
  chunks_.reserve(chunks_.size() + 1);
  auto* data = static_cast<std::byte*>(aligned_allocate(size, chunk_alignment));
  if (!chunks_.empty()) {
    used_before_current_ += offset_;
  }
  chunks_.push_back(Chunk{data, size});
  current_ = chunks_.size() - 1;
  offset_ = 0;
  next_chunk_size_ = size > static_cast<std::size_t>(-1) / 2 ? size : size * 2;
  const auto base = reinterpret_cast<std::uintptr_t>(data);
  const std::size_t aligned_offset = static_cast<std::size_t>(align_up(base, alignment) - base);
  offset_ = aligned_offset + bytes;
  return data + aligned_offset;
}

void Arena::reset() noexcept {
  current_ = 0;
  offset_ = 0;
  used_before_current_ = 0;
}

void Arena::release() noexcept {
  for (const Chunk& chunk : chunks_) {
    aligned_deallocate(chunk.data);
  }
  chunks_.clear();
  reset();
}

std::size_t Arena::bytes_used() const noexcept {
  return used_before_current_ + offset_;
}

std::size_t Arena::bytes_reserved() const noexcept {
  std::size_t total = 0;
  for (const Chunk& chunk : chunks_) {
    total += chunk.size;
  }
  return total;
}

}  // namespace atlas::memory
