#include "atlas/core/json.hpp"

#include <array>
#include <charconv>
#include <cmath>

#include "atlas/core/error.hpp"

namespace atlas {

namespace {

/// Length of the well-formed UTF-8 sequence starting at text[i], or 0 if the
/// bytes there are not well formed (overlong forms, surrogates and code
/// points above U+10FFFF are rejected, per RFC 3629).
std::size_t utf8_sequence_length(std::string_view text, std::size_t i) {
  const auto at = [&](std::size_t k) { return static_cast<unsigned char>(text[i + k]); };
  const auto cont = [&](std::size_t k) { return (at(k) & 0xC0U) == 0x80U; };
  const std::size_t remaining = text.size() - i;
  const unsigned char c = at(0);
  if (c >= 0xC2 && c <= 0xDF) {
    return remaining >= 2 && cont(1) ? 2 : 0;
  }
  if (c >= 0xE0 && c <= 0xEF) {
    if (remaining < 3 || !cont(1) || !cont(2)) {
      return 0;
    }
    if (c == 0xE0 && at(1) < 0xA0) {
      return 0;  // overlong
    }
    if (c == 0xED && at(1) >= 0xA0) {
      return 0;  // UTF-16 surrogate
    }
    return 3;
  }
  if (c >= 0xF0 && c <= 0xF4) {
    if (remaining < 4 || !cont(1) || !cont(2) || !cont(3)) {
      return 0;
    }
    if (c == 0xF0 && at(1) < 0x90) {
      return 0;  // overlong
    }
    if (c == 0xF4 && at(1) >= 0x90) {
      return 0;  // above U+10FFFF
    }
    return 4;
  }
  return 0;
}

}  // namespace

std::string JsonWriter::escape(std::string_view text) {
  std::string out;
  out.reserve(text.size() + 2);
  static constexpr char hex[] = "0123456789abcdef";
  for (std::size_t i = 0; i < text.size();) {
    const char ch = text[i];
    const auto c = static_cast<unsigned char>(ch);
    if (c >= 0x80) {
      const std::size_t len = utf8_sequence_length(text, i);
      if (len == 0) {
        out += "\\ufffd";  // invalid byte: replacement character
        ++i;
      } else {
        out.append(text.substr(i, len));
        i += len;
      }
      continue;
    }
    ++i;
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
        if (c < 0x20 || c == 0x7F) {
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
  // to_chars, not operator<<: the stream's locale could insert digit grouping.
  std::array<char, 32> buffer{};
  const auto [ptr, ec] = std::to_chars(buffer.data(), buffer.data() + buffer.size(), number);
  *out_ << std::string_view(buffer.data(), static_cast<std::size_t>(ptr - buffer.data()));
  return *this;
}

JsonWriter& JsonWriter::write_unsigned(std::uint64_t number) {
  before_value();
  std::array<char, 32> buffer{};
  const auto [ptr, ec] = std::to_chars(buffer.data(), buffer.data() + buffer.size(), number);
  *out_ << std::string_view(buffer.data(), static_cast<std::size_t>(ptr - buffer.data()));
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
