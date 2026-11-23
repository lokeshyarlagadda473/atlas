#pragma once

/// @file parse.hpp
/// Locale-independent number parsing and formatting helpers.
///
/// Atlas reads and writes text formats (configuration files, Matrix Market,
/// edge lists, JSON) that are defined with '.' as the decimal separator and
/// no digit grouping. The C++ stream operators and strtod follow the global
/// C++ locale and the C library's LC_NUMERIC, so an application that installs
/// a decimal-comma or grouping locale would otherwise get silently wrong
/// values or invalid output. Everything here ignores both.

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <locale>
#include <optional>
#include <string_view>

namespace atlas {

/// Parses a whole decimal integer: digits only, no sign, no whitespace.
/// Returns nullopt for empty input, any other character, or overflow.
[[nodiscard]] std::optional<std::uint64_t> parse_u64(std::string_view text) noexcept;

/// Parses a whole decimal integer with an optional leading '+' or '-'.
[[nodiscard]] std::optional<std::int64_t> parse_i64(std::string_view text) noexcept;

/// Parses a whole finite decimal floating-point number ("1", "-2.5", ".5",
/// "1e-3", "+4"). The entire text must be consumed: no surrounding
/// whitespace, hexadecimal floats, "inf" or "nan". Returns nullopt on
/// failure or if the value overflows double.
[[nodiscard]] std::optional<double> parse_double(std::string_view text);

/// Splits `line` at spaces, tabs and carriage returns into tokens (views into
/// `line`). Empty tokens are skipped.
[[nodiscard]] std::size_t split_tokens(std::string_view line, std::string_view* out,
                                       std::size_t max_tokens) noexcept;

/// True if `line` is empty or contains only spaces, tabs and carriage returns.
[[nodiscard]] bool is_blank(std::string_view line) noexcept;

/// RAII guard that switches a stream to the classic ("C") locale and restores
/// the previous locale on destruction. Use it around formatted output of
/// numbers to a caller-supplied stream.
class ClassicLocaleGuard {
 public:
  explicit ClassicLocaleGuard(std::ios_base& stream);
  ~ClassicLocaleGuard();
  ClassicLocaleGuard(const ClassicLocaleGuard&) = delete;
  ClassicLocaleGuard& operator=(const ClassicLocaleGuard&) = delete;

 private:
  std::ios_base& stream_;
  std::locale previous_;
};

}  // namespace atlas
