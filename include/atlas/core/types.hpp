#pragma once

/// @file types.hpp
/// Fundamental type aliases and constants shared by all Atlas modules.

#include <cstddef>
#include <cstdint>

namespace atlas {

/// Assumed destructive-interference (cache line) size used for padding.
/// 64 bytes is correct for current x86-64 and most AArch64 server parts;
/// Apple M-series cores use 128-byte lines, where this value under-pads.
inline constexpr std::size_t cache_line_size = 64;

/// Integer ceiling division. Precondition: denominator > 0.
[[nodiscard]] constexpr std::size_t ceil_div(std::size_t numerator,
                                             std::size_t denominator) noexcept {
  return (numerator + denominator - 1) / denominator;
}

/// True if value is a non-zero power of two.
[[nodiscard]] constexpr bool is_power_of_two(std::size_t value) noexcept {
  return value != 0 && (value & (value - 1)) == 0;
}

/// Rounds value up to a multiple of alignment. Precondition: alignment is a power of two.
[[nodiscard]] constexpr std::size_t align_up(std::size_t value, std::size_t alignment) noexcept {
  return (value + alignment - 1) & ~(alignment - 1);
}

}  // namespace atlas
