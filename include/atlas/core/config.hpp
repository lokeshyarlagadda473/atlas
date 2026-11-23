#pragma once

/// @file config.hpp
/// A small, dependency-free key/value configuration store.
///
/// Text format (INI-like):
/// @code
///   # comment
///   threads = 1,2,4,8
///   [runtime]            # keys below become "runtime.<key>"
///   scheduler = work_stealing
/// @endcode
/// Keys are case-sensitive. Values are trimmed strings; typed accessors
/// parse on demand and report parse failures as Result errors.

#include <cstdint>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "atlas/core/result.hpp"

namespace atlas {

class Config {
 public:
  Config() = default;

  /// Parses configuration text. Errors carry the offending line number.
  [[nodiscard]] static Result<Config> parse(std::string_view text);

  /// Reads and parses a configuration file.
  [[nodiscard]] static Result<Config> load_file(const std::filesystem::path& path);

  void set(std::string key, std::string value);
  [[nodiscard]] bool contains(std::string_view key) const;
  [[nodiscard]] std::size_t size() const noexcept { return entries_.size(); }

  [[nodiscard]] std::optional<std::string> get_string(std::string_view key) const;
  [[nodiscard]] Result<std::int64_t> get_int(std::string_view key) const;
  [[nodiscard]] Result<double> get_double(std::string_view key) const;
  /// Accepts true/false, yes/no, on/off, 1/0 (case-insensitive).
  [[nodiscard]] Result<bool> get_bool(std::string_view key) const;
  /// Splits a comma-separated value into trimmed, non-empty items.
  [[nodiscard]] std::vector<std::string> get_list(std::string_view key) const;

  [[nodiscard]] std::string get_string_or(std::string_view key, std::string fallback) const;
  [[nodiscard]] std::int64_t get_int_or(std::string_view key, std::int64_t fallback) const;
  [[nodiscard]] double get_double_or(std::string_view key, double fallback) const;
  [[nodiscard]] bool get_bool_or(std::string_view key, bool fallback) const;

  /// Imports environment variables with the given prefix. ATLAS_RUNTIME_THREADS
  /// becomes key "runtime.threads" (prefix stripped, lower-cased, '_' -> '.').
  /// Only variables listed in `names` are consulted, so no environment
  /// enumeration is required. Not safe to call while another thread
  /// modifies the process environment (setenv/putenv).
  void merge_environment(const std::vector<std::string>& names, std::string_view prefix = "ATLAS_");

  /// Copies all entries of `other` into this config, overwriting duplicates.
  void merge(const Config& other);

  [[nodiscard]] const std::map<std::string, std::string, std::less<>>& entries() const noexcept {
    return entries_;
  }

 private:
  std::map<std::string, std::string, std::less<>> entries_;
};

}  // namespace atlas
