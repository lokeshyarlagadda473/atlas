#pragma once

/// @file json.hpp
/// A minimal streaming JSON writer used for structured profiling and
/// benchmark output. It produces RFC 8259 JSON; non-finite doubles are
/// written as null because JSON cannot represent them.

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace atlas {

class JsonWriter {
 public:
  explicit JsonWriter(std::ostream& out, bool pretty = true) : out_(&out), pretty_(pretty) {}

  JsonWriter& begin_object();
  JsonWriter& end_object();
  JsonWriter& begin_array();
  JsonWriter& end_array();

  /// Writes an object key. Must be followed by exactly one value or container.
  JsonWriter& key(std::string_view name);

  JsonWriter& value(std::string_view text);
  JsonWriter& value(const char* text) { return value(std::string_view(text)); }
  JsonWriter& value(const std::string& text) { return value(std::string_view(text)); }
  JsonWriter& value(bool flag);
  /// Any integer type except bool.
  template <class T>
    requires(std::is_integral_v<T> && !std::is_same_v<T, bool>)
  JsonWriter& value(T number) {
    if constexpr (std::is_signed_v<T>) {
      return write_signed(static_cast<std::int64_t>(number));
    } else {
      return write_unsigned(static_cast<std::uint64_t>(number));
    }
  }
  JsonWriter& value(double number);
  JsonWriter& null();

  /// key(name).value(v) shorthand.
  template <class T>
  JsonWriter& field(std::string_view name, const T& v) {
    key(name);
    return value(v);
  }

  /// True when every opened container has been closed.
  [[nodiscard]] bool complete() const noexcept { return stack_.empty() && wrote_root_; }

  /// Escapes a string for inclusion in JSON (without surrounding quotes).
  [[nodiscard]] static std::string escape(std::string_view text);

 private:
  JsonWriter& write_signed(std::int64_t number);
  JsonWriter& write_unsigned(std::uint64_t number);
  void before_value();
  void newline_indent();

  struct Level {
    bool is_object;
    bool has_items;
  };

  std::ostream* out_;
  bool pretty_;
  bool expecting_value_after_key_ = false;
  bool wrote_root_ = false;
  std::vector<Level> stack_;
};

}  // namespace atlas
