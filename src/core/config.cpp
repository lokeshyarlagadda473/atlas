#include "atlas/core/config.hpp"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace atlas {
namespace {

std::string_view trim(std::string_view text) {
  const auto is_space = [](char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; };
  while (!text.empty() && is_space(text.front())) {
    text.remove_prefix(1);
  }
  while (!text.empty() && is_space(text.back())) {
    text.remove_suffix(1);
  }
  return text;
}

std::string lower(std::string_view text) {
  std::string out(text);
  std::transform(out.begin(), out.end(), out.begin(),
                 [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
  return out;
}

Error missing_key(std::string_view key) {
  return {ErrorCode::invalid_argument, "missing configuration key '" + std::string(key) + "'"};
}

}  // namespace

Result<Config> Config::parse(std::string_view text) {
  Config config;
  std::string section;
  std::size_t line_number = 0;
  while (!text.empty()) {
    ++line_number;
    const auto newline = text.find('\n');
    std::string_view line = text.substr(0, newline);
    text = newline == std::string_view::npos ? std::string_view{} : text.substr(newline + 1);

    // Strip comments ('#' or ';' at any position outside of a value is not
    // supported: comments must start the line or follow whitespace).
    const auto hash = line.find_first_of("#;");
    if (hash != std::string_view::npos &&
        (hash == 0 || std::isspace(static_cast<unsigned char>(line[hash - 1])) != 0)) {
      line = line.substr(0, hash);
    }
    line = trim(line);
    if (line.empty()) {
      continue;
    }
    if (line.front() == '[') {
      if (line.back() != ']' || line.size() < 3) {
        return Error{ErrorCode::parse_error,
                     "line " + std::to_string(line_number) + ": malformed section header"};
      }
      section = std::string(trim(line.substr(1, line.size() - 2)));
      continue;
    }
    const auto eq = line.find('=');
    if (eq == std::string_view::npos) {
      return Error{ErrorCode::parse_error,
                   "line " + std::to_string(line_number) + ": expected 'key = value'"};
    }
    const std::string_view key = trim(line.substr(0, eq));
    const std::string_view value = trim(line.substr(eq + 1));
    if (key.empty()) {
      return Error{ErrorCode::parse_error, "line " + std::to_string(line_number) + ": empty key"};
    }
    std::string full_key = section.empty() ? std::string(key) : section + "." + std::string(key);
    config.set(std::move(full_key), std::string(value));
  }
  return config;
}

Result<Config> Config::load_file(const std::filesystem::path& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    return Error{ErrorCode::io_error, "cannot open configuration file '" + path.string() + "'"};
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  return parse(buffer.str());
}

void Config::set(std::string key, std::string value) {
  entries_.insert_or_assign(std::move(key), std::move(value));
}

bool Config::contains(std::string_view key) const {
  return entries_.find(key) != entries_.end();
}

std::optional<std::string> Config::get_string(std::string_view key) const {
  const auto it = entries_.find(key);
  if (it == entries_.end()) {
    return std::nullopt;
  }
  return it->second;
}

Result<std::int64_t> Config::get_int(std::string_view key) const {
  const auto it = entries_.find(key);
  if (it == entries_.end()) {
    return missing_key(key);
  }
  const std::string& text = it->second;
  std::int64_t value = 0;
  const char* first = text.data();
  const char* last = text.data() + text.size();
  if (first != last && *first == '+') {
    ++first;
  }
  const auto [ptr, ec] = std::from_chars(first, last, value);
  if (ec != std::errc{} || ptr != last || first == last) {
    return Error{ErrorCode::parse_error,
                 "key '" + std::string(key) + "': '" + text + "' is not an integer"};
  }
  return value;
}

Result<double> Config::get_double(std::string_view key) const {
  const auto it = entries_.find(key);
  if (it == entries_.end()) {
    return missing_key(key);
  }
  const std::string& text = it->second;
  if (text.empty()) {
    return Error{ErrorCode::parse_error, "key '" + std::string(key) + "': empty value"};
  }
  // strtod is used instead of std::from_chars<double> for portability to
  // standard libraries that lack floating-point from_chars. Atlas never
  // changes the C locale, so '.' is the decimal separator.
  char* end = nullptr;
  errno = 0;
  const double value = std::strtod(text.c_str(), &end);
  if (end != text.c_str() + text.size() || errno == ERANGE) {
    return Error{ErrorCode::parse_error,
                 "key '" + std::string(key) + "': '" + text + "' is not a number"};
  }
  return value;
}

Result<bool> Config::get_bool(std::string_view key) const {
  const auto it = entries_.find(key);
  if (it == entries_.end()) {
    return missing_key(key);
  }
  const std::string v = lower(it->second);
  if (v == "true" || v == "yes" || v == "on" || v == "1") {
    return true;
  }
  if (v == "false" || v == "no" || v == "off" || v == "0") {
    return false;
  }
  return Error{ErrorCode::parse_error,
               "key '" + std::string(key) + "': '" + it->second + "' is not a boolean"};
}

std::vector<std::string> Config::get_list(std::string_view key) const {
  std::vector<std::string> items;
  const auto it = entries_.find(key);
  if (it == entries_.end()) {
    return items;
  }
  std::string_view rest = it->second;
  while (true) {
    const auto comma = rest.find(',');
    const std::string_view item = trim(rest.substr(0, comma));
    if (!item.empty()) {
      items.emplace_back(item);
    }
    if (comma == std::string_view::npos) {
      break;
    }
    rest = rest.substr(comma + 1);
  }
  return items;
}

std::string Config::get_string_or(std::string_view key, std::string fallback) const {
  auto v = get_string(key);
  return v ? std::move(*v) : std::move(fallback);
}

std::int64_t Config::get_int_or(std::string_view key, std::int64_t fallback) const {
  auto v = get_int(key);
  return v ? v.value() : fallback;
}

double Config::get_double_or(std::string_view key, double fallback) const {
  auto v = get_double(key);
  return v ? v.value() : fallback;
}

bool Config::get_bool_or(std::string_view key, bool fallback) const {
  auto v = get_bool(key);
  return v ? v.value() : fallback;
}

void Config::merge_environment(const std::vector<std::string>& names, std::string_view prefix) {
  for (const auto& name : names) {
    if (name.size() <= prefix.size() || name.compare(0, prefix.size(), prefix) != 0) {
      continue;
    }
#if defined(_MSC_VER)
    char* raw = nullptr;
    std::size_t len = 0;
    if (_dupenv_s(&raw, &len, name.c_str()) != 0 || raw == nullptr) {
      continue;
    }
    std::string value(raw);
    std::free(raw);
#else
    // getenv is only unsafe if another thread modifies the environment
    // concurrently; Atlas never does, and merge_environment documents it.
    const char* raw = std::getenv(name.c_str());  // NOLINT(concurrency-mt-unsafe)
    if (raw == nullptr) {
      continue;
    }
    std::string value(raw);
#endif
    std::string key = lower(std::string_view(name).substr(prefix.size()));
    std::replace(key.begin(), key.end(), '_', '.');
    set(std::move(key), std::string(trim(value)));
  }
}

void Config::merge(const Config& other) {
  for (const auto& [key, value] : other.entries_) {
    entries_.insert_or_assign(key, value);
  }
}

}  // namespace atlas
