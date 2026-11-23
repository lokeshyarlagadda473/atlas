#pragma once

// A strict RFC 8259 JSON validator for tests (no values are built; it only
// decides whether a document is well formed). Also enforces valid UTF-8 and
// rejects raw control characters inside strings.

#include <cstddef>
#include <string>
#include <string_view>

namespace atlas_test {

class JsonValidator {
 public:
  /// Returns true if `text` is exactly one valid JSON value (plus whitespace).
  /// On failure, error() describes the first problem and its byte offset.
  bool validate(std::string_view text) {
    text_ = text;
    pos_ = 0;
    depth_ = 0;
    error_.clear();
    skip_ws();
    if (!value()) {
      return false;
    }
    skip_ws();
    if (pos_ != text_.size()) {
      return fail("trailing characters after the JSON value");
    }
    return true;
  }

  [[nodiscard]] const std::string& error() const { return error_; }

 private:
  static constexpr int max_depth = 256;

  bool fail(const char* what) {
    error_ = std::string(what) + " at byte " + std::to_string(pos_);
    return false;
  }

  [[nodiscard]] bool at_end() const { return pos_ >= text_.size(); }
  [[nodiscard]] char peek() const { return text_[pos_]; }

  void skip_ws() {
    while (!at_end() && (peek() == ' ' || peek() == '\t' || peek() == '\n' || peek() == '\r')) {
      ++pos_;
    }
  }

  bool literal(std::string_view word) {
    if (text_.substr(pos_, word.size()) != word) {
      return fail("invalid literal");
    }
    pos_ += word.size();
    return true;
  }

  bool value() {
    if (at_end()) {
      return fail("unexpected end of input");
    }
    if (++depth_ > max_depth) {
      return fail("nesting too deep");
    }
    bool ok = false;
    switch (peek()) {
      case '{':
        ok = object();
        break;
      case '[':
        ok = array();
        break;
      case '"':
        ok = string();
        break;
      case 't':
        ok = literal("true");
        break;
      case 'f':
        ok = literal("false");
        break;
      case 'n':
        ok = literal("null");
        break;
      default:
        ok = number();
    }
    --depth_;
    return ok;
  }

  bool object() {
    ++pos_;  // '{'
    skip_ws();
    if (!at_end() && peek() == '}') {
      ++pos_;
      return true;
    }
    for (;;) {
      skip_ws();
      if (at_end() || peek() != '"') {
        return fail("object key must be a string");
      }
      if (!string()) {
        return false;
      }
      skip_ws();
      if (at_end() || peek() != ':') {
        return fail("expected ':' after object key");
      }
      ++pos_;
      skip_ws();
      if (!value()) {
        return false;
      }
      skip_ws();
      if (at_end()) {
        return fail("unterminated object");
      }
      if (peek() == ',') {
        ++pos_;
        continue;
      }
      if (peek() == '}') {
        ++pos_;
        return true;
      }
      return fail("expected ',' or '}' in object");
    }
  }

  bool array() {
    ++pos_;  // '['
    skip_ws();
    if (!at_end() && peek() == ']') {
      ++pos_;
      return true;
    }
    for (;;) {
      skip_ws();
      if (!value()) {
        return false;
      }
      skip_ws();
      if (at_end()) {
        return fail("unterminated array");
      }
      if (peek() == ',') {
        ++pos_;
        continue;
      }
      if (peek() == ']') {
        ++pos_;
        return true;
      }
      return fail("expected ',' or ']' in array");
    }
  }

  bool hex4() {
    for (int i = 0; i < 4; ++i) {
      if (at_end()) {
        return fail("truncated \\u escape");
      }
      const char c = peek();
      const bool hex = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
      if (!hex) {
        return fail("invalid \\u escape");
      }
      ++pos_;
    }
    return true;
  }

  bool string() {
    ++pos_;  // opening quote
    while (!at_end()) {
      const auto c = static_cast<unsigned char>(peek());
      if (c == '"') {
        ++pos_;
        return true;
      }
      if (c < 0x20) {
        return fail("raw control character in string");
      }
      if (c == '\\') {
        ++pos_;
        if (at_end()) {
          return fail("truncated escape");
        }
        const char e = peek();
        ++pos_;
        if (e == 'u') {
          if (!hex4()) {
            return false;
          }
        } else if (std::string_view("\"\\/bfnrt").find(e) == std::string_view::npos) {
          --pos_;
          return fail("invalid escape sequence");
        }
        continue;
      }
      if (c < 0x80) {
        ++pos_;
        continue;
      }
      if (!utf8_char()) {
        return false;
      }
    }
    return fail("unterminated string");
  }

  bool utf8_char() {
    const auto at = [&](std::size_t k) {
      return pos_ + k < text_.size() ? static_cast<unsigned char>(text_[pos_ + k]) : 0U;
    };
    const auto cont = [&](std::size_t k) { return (at(k) & 0xC0U) == 0x80U; };
    const unsigned c = at(0);
    std::size_t len = 0;
    if (c >= 0xC2 && c <= 0xDF && cont(1)) {
      len = 2;
    } else if (c >= 0xE0 && c <= 0xEF && cont(1) && cont(2) && !(c == 0xE0 && at(1) < 0xA0) &&
               !(c == 0xED && at(1) >= 0xA0)) {
      len = 3;
    } else if (c >= 0xF0 && c <= 0xF4 && cont(1) && cont(2) && cont(3) &&
               !(c == 0xF0 && at(1) < 0x90) && !(c == 0xF4 && at(1) >= 0x90)) {
      len = 4;
    }
    if (len == 0) {
      return fail("invalid UTF-8 in string");
    }
    pos_ += len;
    return true;
  }

  bool digits() {
    const std::size_t start = pos_;
    while (!at_end() && peek() >= '0' && peek() <= '9') {
      ++pos_;
    }
    return pos_ > start;
  }

  bool number() {
    if (!at_end() && peek() == '-') {
      ++pos_;
    }
    if (at_end()) {
      return fail("invalid number");
    }
    if (peek() == '0') {
      ++pos_;
    } else if (peek() >= '1' && peek() <= '9') {
      digits();
    } else {
      return fail("invalid number");
    }
    if (!at_end() && peek() == '.') {
      ++pos_;
      if (!digits()) {
        return fail("digits required after decimal point");
      }
    }
    if (!at_end() && (peek() == 'e' || peek() == 'E')) {
      ++pos_;
      if (!at_end() && (peek() == '+' || peek() == '-')) {
        ++pos_;
      }
      if (!digits()) {
        return fail("digits required in exponent");
      }
    }
    return true;
  }

  std::string_view text_;
  std::size_t pos_ = 0;
  int depth_ = 0;
  std::string error_;
};

inline bool is_valid_json(std::string_view text, std::string* error = nullptr) {
  JsonValidator v;
  const bool ok = v.validate(text);
  if (!ok && error != nullptr) {
    *error = v.error();
  }
  return ok;
}

}  // namespace atlas_test
