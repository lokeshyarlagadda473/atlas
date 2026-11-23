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

/// Integer ceiling division that cannot overflow. Precondition: denominator > 0.
[[nodiscard]] constexpr std::size_t ceil_div(std::size_t numerator,
                                             std::size_t denominator) noexcept {
  return numerator / denominator + (numerator % denominator != 0 ? 1 : 0);
}

/// Multiplies a * b into `out`; returns false (leaving `out` unspecified) if
/// the product does not fit in std::size_t.
[[nodiscard]] constexpr bool checked_mul(std::size_t a, std::size_t b, std::size_t& out) noexcept {
  if (a != 0 && b > static_cast<std::size_t>(-1) / a) {
    return false;
  }
  out = a * b;
  return true;
}

/// Adds a + b into `out`; returns false if the sum does not fit.
[[nodiscard]] constexpr bool checked_add(std::size_t a, std::size_t b, std::size_t& out) noexcept {
  if (b > static_cast<std::size_t>(-1) - a) {
    return false;
  }
  out = a + b;
  return true;
}

/// floor(n * t / d) without overflowing the intermediate product.
/// Preconditions: d > 0 and t <= d (so the result is at most n).
[[nodiscard]] constexpr std::size_t scaled_floor(std::size_t n, std::size_t t,
                                                 std::size_t d) noexcept {
  return (n / d) * t + ((n % d) * t) / d;
}

/// True if value is a non-zero power of two.
[[nodiscard]] constexpr bool is_power_of_two(std::size_t value) noexcept {
  return value != 0 && (value & (value - 1)) == 0;
}

/// Rounds value up to a multiple of alignment. Preconditions: alignment is a
/// power of two and the rounded value fits in std::size_t (use
/// checked_align_up when value may be close to the maximum).
[[nodiscard]] constexpr std::size_t align_up(std::size_t value, std::size_t alignment) noexcept {
  return (value + alignment - 1) & ~(alignment - 1);
}

/// align_up that reports overflow instead of wrapping.
[[nodiscard]] constexpr bool checked_align_up(std::size_t value, std::size_t alignment,
                                              std::size_t& out) noexcept {
  std::size_t sum = 0;
  if (!checked_add(value, alignment - 1, sum)) {
    return false;
  }
  out = sum & ~(alignment - 1);
  return true;
}

}  // namespace atlas
