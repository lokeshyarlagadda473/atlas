#pragma once

/// @file platform.hpp
/// Platform detection macros and hardware capability reporting.

#include <cstdint>
#include <string>
#include <vector>

#if defined(_WIN32)
#define ATLAS_OS_WINDOWS 1
#elif defined(__APPLE__)
#define ATLAS_OS_MACOS 1
#elif defined(__linux__)
#define ATLAS_OS_LINUX 1
#endif

#if defined(__x86_64__) || defined(_M_X64)
#define ATLAS_ARCH_X86_64 1
#elif defined(__aarch64__) || defined(_M_ARM64)
#define ATLAS_ARCH_ARM64 1
#endif

namespace atlas {

/// Description of the machine Atlas is running on. Every field is a
/// best-effort query: values that cannot be determined are reported as
/// "unknown" or 0 rather than guessed.
struct PlatformInfo {
  std::string os;                    ///< "windows", "linux", "macos", or "unknown"
  std::string arch;                  ///< "x86_64", "arm64", or "unknown"
  std::string compiler;              ///< e.g. "gcc 14.2.0"
  std::string cpu_model;             ///< CPU brand string, or "unknown"
  unsigned logical_cores = 0;        ///< std::thread::hardware_concurrency()
  std::size_t cache_line_bytes = 0;  ///< L1D line size if queryable, else 0
  std::uint64_t total_memory_bytes = 0;
  std::vector<std::string> cpu_features;  ///< e.g. {"sse4.2","avx2","fma"}
};

/// Queries the platform. Not cached; call once and keep the result.
[[nodiscard]] PlatformInfo platform_info();

/// Compiler identification string, e.g. "gcc 14.2.0", "clang 18.1.3", "msvc 1944".
[[nodiscard]] std::string compiler_id();

}  // namespace atlas
