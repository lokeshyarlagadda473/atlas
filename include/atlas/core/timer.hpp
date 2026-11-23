#pragma once

/// @file timer.hpp
/// Monotonic wall-clock stopwatch based on std::chrono::steady_clock.

#include <chrono>
#include <cstdint>

namespace atlas {

class Stopwatch {
 public:
  using clock = std::chrono::steady_clock;

  Stopwatch() noexcept : start_(clock::now()) {}

  void restart() noexcept { start_ = clock::now(); }

  [[nodiscard]] std::chrono::nanoseconds elapsed() const noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(clock::now() - start_);
  }
  [[nodiscard]] std::int64_t elapsed_ns() const noexcept { return elapsed().count(); }
  [[nodiscard]] double elapsed_seconds() const noexcept {
    return std::chrono::duration<double>(clock::now() - start_).count();
  }

 private:
  clock::time_point start_;
};

}  // namespace atlas
