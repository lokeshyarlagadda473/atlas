#include "atlas/core/logging.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace atlas {

std::string_view to_string(LogLevel level) noexcept {
  switch (level) {
    case LogLevel::trace:
      return "trace";
    case LogLevel::debug:
      return "debug";
    case LogLevel::info:
      return "info";
    case LogLevel::warn:
      return "warn";
    case LogLevel::error:
      return "error";
    case LogLevel::off:
      return "off";
  }
  return "unknown";
}

LogLevel parse_log_level(std::string_view name, LogLevel fallback) noexcept {
  for (const LogLevel level : {LogLevel::trace, LogLevel::debug, LogLevel::info, LogLevel::warn,
                               LogLevel::error, LogLevel::off}) {
    if (to_string(level) == name) {
      return level;
    }
  }
  return fallback;
}

void StreamSink::write(LogLevel level, std::string_view message) {
  *stream_ << "[atlas:" << to_string(level) << "] " << message << '\n';
  stream_->flush();
}

Logger::Logger(std::shared_ptr<LogSink> sink, LogLevel level)
    : level_(level), sink_(std::move(sink)) {}

void Logger::set_sink(std::shared_ptr<LogSink> sink) {
  std::lock_guard<std::mutex> lock(mutex_);
  sink_ = std::move(sink);
}

void Logger::log(LogLevel level, std::string_view message) {
  if (!enabled(level)) {
    return;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  if (sink_) {
    sink_->write(level, message);
  }
}

Logger& default_logger() {
  static Logger logger = [] {
    LogLevel level = LogLevel::warn;
#if defined(_MSC_VER)
    char* raw = nullptr;
    std::size_t len = 0;
    if (_dupenv_s(&raw, &len, "ATLAS_LOG_LEVEL") == 0 && raw != nullptr) {
      level = parse_log_level(raw, level);
      std::free(raw);
    }
#else
    // Runs once (function-local static init); see config.cpp on getenv safety.
    if (const char* raw = std::getenv("ATLAS_LOG_LEVEL")) {  // NOLINT(concurrency-mt-unsafe)
      level = parse_log_level(raw, level);
    }
#endif
    return Logger(std::make_shared<StreamSink>(std::cerr), level);
  }();
  return logger;
}

}  // namespace atlas
