#include "atlas/core/json.hpp"

#include <array>
#include <charconv>
#include <cmath>

#include "atlas/core/error.hpp"

namespace atlas {

std::string JsonWriter::escape(std::string_view text) {
  std::string out;
  out.reserve(text.size() + 2);
  for (const char ch : text) {
    const auto c = static_cast<unsigned char>(ch);
    switch (c) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\b':
        out += "\\b";
        break;
      case '\f':
        out += "\\f";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\r':
        out += "\\r";
        break;
      case '\t':
        out += "\\t";
        break;
      default:
        if (c < 0x20) {
          static constexpr char hex[] = "0123456789abcdef";
          out += "\\u00";
          out += hex[(c >> 4U) & 0xFU];
          out += hex[c & 0xFU];
        } else {
          out += ch;
        }
    }
  }
  return out;
}

void JsonWriter::newline_indent() {
  if (!pretty_) {
    return;
  }
  *out_ << '\n';
  for (std::size_t i = 0; i < stack_.size(); ++i) {
    *out_ << "  ";
  }
}

void JsonWriter::before_value() {
  if (expecting_value_after_key_) {
    expecting_value_after_key_ = false;
    return;
  }
  if (stack_.empty()) {
    require(!wrote_root_, ErrorCode::invalid_argument, "JsonWriter: multiple root values");
    wrote_root_ = true;
    return;
  }
  Level& top = stack_.back();
  require(!top.is_object, ErrorCode::invalid_argument, "JsonWriter: object value without key");
  if (top.has_items) {
    *out_ << ',';
  }
  top.has_items = true;
  newline_indent();
}

JsonWriter& JsonWriter::key(std::string_view name) {
  require(!stack_.empty() && stack_.back().is_object && !expecting_value_after_key_,
          ErrorCode::invalid_argument, "JsonWriter: key outside of object");
  Level& top = stack_.back();
  if (top.has_items) {
    *out_ << ',';
  }
  top.has_items = true;
  newline_indent();
  *out_ << '"' << escape(name) << (pretty_ ? "\": " : "\":");
  expecting_value_after_key_ = true;
  return *this;
}

JsonWriter& JsonWriter::begin_object() {
  before_value();
  *out_ << '{';
  stack_.push_back({true, false});
  return *this;
}

JsonWriter& JsonWriter::end_object() {
  require(!stack_.empty() && stack_.back().is_object && !expecting_value_after_key_,
          ErrorCode::invalid_argument, "JsonWriter: unbalanced end_object");
  const bool had_items = stack_.back().has_items;
  stack_.pop_back();
  if (had_items) {
    newline_indent();
  }
  *out_ << '}';
  return *this;
}

JsonWriter& JsonWriter::begin_array() {
  before_value();
  *out_ << '[';
  stack_.push_back({false, false});
  return *this;
}

JsonWriter& JsonWriter::end_array() {
  require(!stack_.empty() && !stack_.back().is_object, ErrorCode::invalid_argument,
          "JsonWriter: unbalanced end_array");
  const bool had_items = stack_.back().has_items;
  stack_.pop_back();
  if (had_items) {
    newline_indent();
  }
  *out_ << ']';
  return *this;
}

JsonWriter& JsonWriter::value(std::string_view text) {
  before_value();
  *out_ << '"' << escape(text) << '"';
  return *this;
}

JsonWriter& JsonWriter::value(bool flag) {
  before_value();
  *out_ << (flag ? "true" : "false");
  return *this;
}

JsonWriter& JsonWriter::write_signed(std::int64_t number) {
  before_value();
  *out_ << number;
  return *this;
}

JsonWriter& JsonWriter::write_unsigned(std::uint64_t number) {
  before_value();
  *out_ << number;
  return *this;
}

JsonWriter& JsonWriter::value(double number) {
  before_value();
  if (!std::isfinite(number)) {
    *out_ << "null";
    return *this;
  }
  std::array<char, 64> buffer{};
  const auto [ptr, ec] = std::to_chars(buffer.data(), buffer.data() + buffer.size(), number);
  if (ec != std::errc{}) {
    *out_ << "null";
    return *this;
  }
  *out_ << std::string_view(buffer.data(), static_cast<std::size_t>(ptr - buffer.data()));
  return *this;
}

JsonWriter& JsonWriter::null() {
  before_value();
  *out_ << "null";
  return *this;
}

}  // namespace atlas
