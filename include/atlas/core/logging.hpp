#pragma once

/// @file logging.hpp
/// Minimal thread-safe logging with pluggable sinks.
///
/// The default logger writes to stderr at level `warn` so that a library does
/// not produce output unless something is wrong. Set ATLAS_LOG_LEVEL
/// (trace|debug|info|warn|error|off) to change the initial level.

#include <atomic>
#include <memory>
#include <mutex>
#include <ostream>
#include <sstream>
#include <string_view>

namespace atlas {

enum class LogLevel : int { trace = 0, debug, info, warn, error, off };

[[nodiscard]] std::string_view to_string(LogLevel level) noexcept;
/// Parses a level name; returns `fallback` for unknown names.
[[nodiscard]] LogLevel parse_log_level(std::string_view name, LogLevel fallback) noexcept;

/// Destination for formatted log records. Implementations must be thread-safe
/// or rely on Logger's serialization (Logger calls write() under a mutex).
class LogSink {
 public:
  virtual ~LogSink() = default;
  virtual void write(LogLevel level, std::string_view message) = 0;
};

/// Writes "[atlas:<level>] message\n" to an std::ostream.
class StreamSink final : public LogSink {
 public:
  explicit StreamSink(std::ostream& stream) : stream_(&stream) {}
  void write(LogLevel level, std::string_view message) override;

 private:
  std::ostream* stream_;
};

class Logger {
 public:
  explicit Logger(std::shared_ptr<LogSink> sink, LogLevel level = LogLevel::warn);

  void set_level(LogLevel level) noexcept { level_.store(level, std::memory_order_relaxed); }
  [[nodiscard]] LogLevel level() const noexcept { return level_.load(std::memory_order_relaxed); }
  [[nodiscard]] bool enabled(LogLevel level) const noexcept {
    return level != LogLevel::off && level >= this->level();
  }

  void set_sink(std::shared_ptr<LogSink> sink);
  void log(LogLevel level, std::string_view message);

  /// Streams all arguments into one record if the level is enabled.
  template <class... Args>
  void logf(LogLevel level, const Args&... args) {
    if (!enabled(level)) {
      return;
    }
    std::ostringstream out;
    (out << ... << args);
    log(level, out.str());
  }

 private:
  std::atomic<LogLevel> level_;
  std::mutex mutex_;
  std::shared_ptr<LogSink> sink_;
};

/// Process-wide default logger (stderr). Thread-safe.
Logger& default_logger();

template <class... Args>
void log_debug(const Args&... args) {
  default_logger().logf(LogLevel::debug, args...);
}
template <class... Args>
void log_info(const Args&... args) {
  default_logger().logf(LogLevel::info, args...);
}
template <class... Args>
void log_warn(const Args&... args) {
  default_logger().logf(LogLevel::warn, args...);
}
template <class... Args>
void log_error(const Args&... args) {
  default_logger().logf(LogLevel::error, args...);
}

}  // namespace atlas
