#include "atlas/memory/aligned.hpp"

#include <cstdlib>

#include "atlas/core/error.hpp"

#if defined(_WIN32)
#include <malloc.h>
#endif

namespace atlas::memory {

void* aligned_allocate(std::size_t bytes, std::size_t alignment) {
  require(is_power_of_two(alignment), ErrorCode::invalid_argument,
          "aligned_allocate: alignment must be a power of two");
  if (alignment < sizeof(void*)) {
    alignment = sizeof(void*);
  }
  if (bytes == 0) {
    bytes = 1;
  }
  if (bytes > std::numeric_limits<std::size_t>::max() - alignment) {
    throw std::bad_alloc();
  }
  // std::aligned_alloc requires size to be a multiple of alignment.
  const std::size_t rounded = align_up(bytes, alignment);
#if defined(_WIN32)
  void* p = _aligned_malloc(rounded, alignment);
#else
  void* p = std::aligned_alloc(alignment, rounded);
#endif
  if (p == nullptr) {
    throw std::bad_alloc();
  }
  return p;
}

void aligned_deallocate(void* pointer) noexcept {
#if defined(_WIN32)
  _aligned_free(pointer);
#else
  std::free(pointer);  // NOLINT(cppcoreguidelines-no-malloc)
#endif
}

}  // namespace atlas::memory
