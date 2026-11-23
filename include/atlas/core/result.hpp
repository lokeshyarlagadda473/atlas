#pragma once

/// @file result.hpp
/// Status and Result<T>: value-or-error return types for fallible operations.

#include <utility>
#include <variant>

#include "atlas/core/error.hpp"

namespace atlas {

/// Success, or an Error describing a failure.
class Status {
 public:
  Status() = default;                                // success
  Status(Error error) : error_(std::move(error)) {}  // NOLINT(google-explicit-constructor)

  [[nodiscard]] static Status success() { return {}; }

  [[nodiscard]] bool ok() const noexcept { return error_.code() == ErrorCode::ok; }
  explicit operator bool() const noexcept { return ok(); }

  [[nodiscard]] const Error& error() const noexcept { return error_; }

  /// Throws AtlasError if this status is an error.
  void throw_if_error() const {
    if (!ok()) {
      throw AtlasError(error_);
    }
  }

 private:
  Error error_;
};

/// Holds either a value of type T or an Error.
template <class T>
class Result {
 public:
  Result(T value) : data_(std::in_place_index<0>, std::move(value)) {}      // NOLINT
  Result(Error error) : data_(std::in_place_index<1>, std::move(error)) {}  // NOLINT

  [[nodiscard]] bool has_value() const noexcept { return data_.index() == 0; }
  explicit operator bool() const noexcept { return has_value(); }

  /// Returns the value; throws AtlasError if this holds an error.
  [[nodiscard]] T& value() & {
    check();
    return std::get<0>(data_);
  }
  [[nodiscard]] const T& value() const& {
    check();
    return std::get<0>(data_);
  }
  [[nodiscard]] T&& value() && {
    check();
    return std::get<0>(std::move(data_));
  }

  [[nodiscard]] T value_or(T fallback) const& {
    return has_value() ? std::get<0>(data_) : std::move(fallback);
  }

  /// Returns the error. Precondition: !has_value(); returns a generic
  /// internal error otherwise.
  [[nodiscard]] const Error& error() const noexcept {
    if (has_value()) {
      static const Error no_error{};
      return no_error;
    }
    return std::get<1>(data_);
  }

  /// Converts to a Status, discarding the value.
  [[nodiscard]] Status status() const { return has_value() ? Status{} : Status{error()}; }

 private:
  void check() const {
    if (!has_value()) {
      throw AtlasError(std::get<1>(data_));
    }
  }

  std::variant<T, Error> data_;
};

}  // namespace atlas
