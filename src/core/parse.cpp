#include "atlas/core/parse.hpp"

#include <charconv>
#include <cmath>
#include <ios>
#include <locale>
#include <sstream>
#include <string>
#include <system_error>

namespace atlas {

std::optional<std::uint64_t> parse_u64(std::string_view text) noexcept {
  if (text.empty()) {
    return std::nullopt;
  }
  std::uint64_t value = 0;
  const char* const first = text.data();
  const char* const last = first + text.size();
  const auto [ptr, ec] = std::from_chars(first, last, value);  // rejects '+', '-', whitespace
  if (ec != std::errc{} || ptr != last) {
    return std::nullopt;
  }
  return value;
}

std::optional<std::int64_t> parse_i64(std::string_view text) noexcept {
  if (!text.empty() && text.front() == '+') {
    text.remove_prefix(1);
    if (text.empty() || text.front() == '-' || text.front() == '+') {
      return std::nullopt;
    }
  }
  if (text.empty()) {
    return std::nullopt;
  }
  std::int64_t value = 0;
  const char* const first = text.data();
  const char* const last = first + text.size();
  const auto [ptr, ec] = std::from_chars(first, last, value);
  if (ec != std::errc{} || ptr != last) {
    return std::nullopt;
  }
  return value;
}

namespace {

/// Exactly the decimal grammar
///   [-]? ( digits [ '.' digits? ] | '.' digits ) ( [eE] [+-]? digits )?
/// std::from_chars accepts more than this on some standard libraries
/// (hexadecimal floats, "inf", "nan" on libc++), so the grammar is enforced
/// here and the same text is accepted or rejected on every platform.
bool is_decimal_float(std::string_view t) noexcept {
  std::size_t i = 0;
  const std::size_t n = t.size();
  const auto digit = [&](std::size_t k) { return k < n && t[k] >= '0' && t[k] <= '9'; };
  if (i < n && t[i] == '-') {
    ++i;
  }
  std::size_t mantissa_digits = 0;
  while (digit(i)) {
    ++i;
    ++mantissa_digits;
  }
  if (i < n && t[i] == '.') {
    ++i;
    while (digit(i)) {
      ++i;
      ++mantissa_digits;
    }
  }
  if (mantissa_digits == 0) {
    return false;
  }
  if (i < n && (t[i] == 'e' || t[i] == 'E')) {
    ++i;
    if (i < n && (t[i] == '+' || t[i] == '-')) {
      ++i;
    }
    std::size_t exponent_digits = 0;
    while (digit(i)) {
      ++i;
      ++exponent_digits;
    }
    if (exponent_digits == 0) {
      return false;
    }
  }
  return i == n;
}

}  // namespace

std::optional<double> parse_double(std::string_view text) {
  if (!text.empty() && text.front() == '+') {
    text.remove_prefix(1);
    if (text.empty() || text.front() == '-' || text.front() == '+') {
      return std::nullopt;
    }
  }
  if (!is_decimal_float(text)) {
    return std::nullopt;
  }
  double value = 0.0;
#if defined(__cpp_lib_to_chars) && __cpp_lib_to_chars >= 201611L
  const char* const first = text.data();
  const char* const last = first + text.size();
  const auto [ptr, ec] = std::from_chars(first, last, value, std::chars_format::general);
  if (ec != std::errc{} || ptr != last) {
    return std::nullopt;
  }
#else
  // Standard libraries without floating-point from_chars: parse through a
  // stream imbued with the classic locale.
  const unsigned char c0 = static_cast<unsigned char>(text.front());
  if (c0 == ' ' || c0 == '\t' || c0 == '\n' || c0 == '\r') {
    return std::nullopt;
  }
  std::istringstream in{std::string(text)};
  in.imbue(std::locale::classic());
  in >> value;
  if (in.fail() || in.peek() != std::char_traits<char>::eof()) {
    return std::nullopt;
  }
#endif
  if (!std::isfinite(value)) {
    return std::nullopt;
  }
  return value;
}

std::size_t split_tokens(std::string_view line, std::string_view* out,
                         std::size_t max_tokens) noexcept {
  std::size_t count = 0;
  std::size_t i = 0;
  const auto is_sep = [](char c) { return c == ' ' || c == '\t' || c == '\r'; };
  while (i < line.size() && count < max_tokens) {
    while (i < line.size() && is_sep(line[i])) {
      ++i;
    }
    if (i >= line.size()) {
      break;
    }
    const std::size_t start = i;
    while (i < line.size() && !is_sep(line[i])) {
      ++i;
    }
    out[count++] = line.substr(start, i - start);
  }
  return count;
}

bool is_blank(std::string_view line) noexcept {
  for (const char c : line) {
    if (c != ' ' && c != '\t' && c != '\r') {
      return false;
    }
  }
  return true;
}

ClassicLocaleGuard::ClassicLocaleGuard(std::ios_base& stream)
    : stream_(stream), previous_(stream.imbue(std::locale::classic())) {}

ClassicLocaleGuard::~ClassicLocaleGuard() {
  stream_.imbue(previous_);
}

}  // namespace atlas
