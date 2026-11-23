#include "atlas/core/platform.hpp"
#include "atlas/profiling/profiler.hpp"

#if defined(ATLAS_OS_WINDOWS)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
// psapi.h must follow windows.h
#include <psapi.h>
#elif defined(ATLAS_OS_LINUX)
#include <fstream>
#include <string>
#elif defined(ATLAS_OS_MACOS)
#include <mach/mach.h>
#include <sys/resource.h>
#endif

namespace atlas::profiling {

MemoryUsage process_memory_usage() {
  MemoryUsage usage;
#if defined(ATLAS_OS_WINDOWS)
  PROCESS_MEMORY_COUNTERS counters{};
  if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters)) != 0) {
    usage.resident_bytes = counters.WorkingSetSize;
    usage.peak_resident_bytes = counters.PeakWorkingSetSize;
  }
#elif defined(ATLAS_OS_LINUX)
  std::ifstream status("/proc/self/status");
  std::string key;
  while (status >> key) {
    std::uint64_t kb = 0;
    if (key == "VmRSS:" && status >> kb) {
      usage.resident_bytes = kb * 1024;
    } else if (key == "VmHWM:" && status >> kb) {
      usage.peak_resident_bytes = kb * 1024;
    }
  }
#elif defined(ATLAS_OS_MACOS)
  mach_task_basic_info info{};
  mach_msg_type_number_t count = MACH_TASK_BASIC_INFO_COUNT;
  if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&info),
                &count) == KERN_SUCCESS) {
    usage.resident_bytes = info.resident_size;
  }
  rusage ru{};
  if (getrusage(RUSAGE_SELF, &ru) == 0) {
    usage.peak_resident_bytes = static_cast<std::uint64_t>(ru.ru_maxrss);  // bytes on macOS
  }
#endif
  return usage;
}

}  // namespace atlas::profiling
