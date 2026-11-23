#pragma once

/// @file error.hpp
/// Error codes, the Error value type, and the AtlasError exception.
///
/// Atlas API convention:
///  * Precondition violations (bad dimensions, out-of-range indices, invalid
///    options) throw AtlasError with an ErrorCode.
///  * Operations that can fail for environmental reasons (file I/O, parsing,
///    unsupported backends) return Result<T> or Status.
///  * Iterative algorithms that do not converge report this in their result
///    structures; non-convergence is not an exception.

#include <stdexcept>
#include <string>
#include <string_view>

namespace atlas {

enum class ErrorCode : int {
  ok = 0,
  invalid_argument,
  out_of_range,
  dimension_mismatch,
  not_converged,
  cancelled,
  cycle_detected,
  shutdown,
  unsupported,
  io_error,
  parse_error,
  internal,
};

/// Stable lower-case name for an error code, e.g. "dimension_mismatch".
[[nodiscard]] std::string_view to_string(ErrorCode code) noexcept;

/// An error code plus a human-readable message.
class Error {
 public:
  Error() = default;
  Error(ErrorCode code, std::string message) : code_(code), message_(std::move(message)) {}

  [[nodiscard]] ErrorCode code() const noexcept { return code_; }
  [[nodiscard]] const std::string& message() const noexcept { return message_; }

  /// "code_name: message"
  [[nodiscard]] std::string describe() const;

 private:
  ErrorCode code_ = ErrorCode::ok;
  std::string message_;
};

/// Exception thrown by Atlas for precondition violations and runtime errors.
class AtlasError : public std::runtime_error {
 public:
  AtlasError(ErrorCode code, const std::string& message);
  explicit AtlasError(const Error& error);

  [[nodiscard]] ErrorCode code() const noexcept { return code_; }

 private:
  ErrorCode code_;
};

/// Throws AtlasError(code, message).
[[noreturn]] void throw_error(ErrorCode code, const std::string& message);

/// Throws AtlasError(code, message) when condition is false.
inline void require(bool condition, ErrorCode code, std::string_view message) {
  if (!condition) {
    throw_error(code, std::string(message));
  }
}

}  // namespace atlas
