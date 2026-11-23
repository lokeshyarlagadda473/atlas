#include "atlas/core/error.hpp"

namespace atlas {

std::string_view to_string(ErrorCode code) noexcept {
  switch (code) {
    case ErrorCode::ok:
      return "ok";
    case ErrorCode::invalid_argument:
      return "invalid_argument";
    case ErrorCode::out_of_range:
      return "out_of_range";
    case ErrorCode::dimension_mismatch:
      return "dimension_mismatch";
    case ErrorCode::not_converged:
      return "not_converged";
    case ErrorCode::cancelled:
      return "cancelled";
    case ErrorCode::cycle_detected:
      return "cycle_detected";
    case ErrorCode::shutdown:
      return "shutdown";
    case ErrorCode::unsupported:
      return "unsupported";
    case ErrorCode::io_error:
      return "io_error";
    case ErrorCode::parse_error:
      return "parse_error";
    case ErrorCode::internal:
      return "internal";
  }
  return "unknown";
}

std::string Error::describe() const {
  std::string text(to_string(code_));
  if (!message_.empty()) {
    text += ": ";
    text += message_;
  }
  return text;
}

AtlasError::AtlasError(ErrorCode code, const std::string& message)
    : std::runtime_error(std::string(to_string(code)) + ": " + message), code_(code) {}

AtlasError::AtlasError(const Error& error) : AtlasError(error.code(), error.message()) {}

void throw_error(ErrorCode code, const std::string& message) {
  throw AtlasError(code, message);
}

}  // namespace atlas
