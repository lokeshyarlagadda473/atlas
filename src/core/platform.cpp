#include "atlas/core/platform.hpp"

#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>

#if defined(ATLAS_OS_WINDOWS)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#elif defined(ATLAS_OS_MACOS)
#include <sys/sysctl.h>
#include <sys/types.h>
#include <unistd.h>
#elif defined(ATLAS_OS_LINUX)
#include <unistd.h>
#endif

#if defined(ATLAS_ARCH_X86_64)
#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <cpuid.h>
#endif
#endif

namespace atlas {
namespace {

#if defined(ATLAS_ARCH_X86_64)
struct CpuidRegs {
  unsigned eax = 0, ebx = 0, ecx = 0, edx = 0;
};

CpuidRegs cpuid(unsigned leaf, unsigned subleaf = 0) {
  CpuidRegs r;
#if defined(_MSC_VER)
  int regs[4] = {};
  __cpuidex(regs, static_cast<int>(leaf), static_cast<int>(subleaf));
  r.eax = static_cast<unsigned>(regs[0]);
  r.ebx = static_cast<unsigned>(regs[1]);
  r.ecx = static_cast<unsigned>(regs[2]);
  r.edx = static_cast<unsigned>(regs[3]);
#else
  __cpuid_count(leaf, subleaf, r.eax, r.ebx, r.ecx, r.edx);
#endif
  return r;
}

std::uint64_t xgetbv0() {
#if defined(_MSC_VER)
  return _xgetbv(0);
#else
  unsigned eax = 0;
  unsigned edx = 0;
  __asm__ volatile("xgetbv" : "=a"(eax), "=d"(edx) : "c"(0));
  return (static_cast<std::uint64_t>(edx) << 32U) | eax;
#endif
}

std::string x86_brand_string() {
  const CpuidRegs ext = cpuid(0x80000000U);
  if (ext.eax < 0x80000004U) {
    return "unknown";
  }
  char brand[49] = {};
  for (unsigned leaf = 0; leaf < 3; ++leaf) {
    const CpuidRegs r = cpuid(0x80000002U + leaf);
    char* out = brand + std::size_t{leaf} * 16;
    std::memcpy(out + 0, &r.eax, 4);
    std::memcpy(out + 4, &r.ebx, 4);
    std::memcpy(out + 8, &r.ecx, 4);
    std::memcpy(out + 12, &r.edx, 4);
  }
  std::string s(brand);
  const auto first = s.find_first_not_of(' ');
  const auto last = s.find_last_not_of(' ');
  return first == std::string::npos ? "unknown" : s.substr(first, last - first + 1);
}

std::vector<std::string> x86_features() {
  std::vector<std::string> features;
  const unsigned max_leaf = cpuid(0).eax;
  const CpuidRegs l1 = cpuid(1);
  const auto bit = [](unsigned reg, unsigned b) { return ((reg >> b) & 1U) != 0; };
  if (bit(l1.edx, 26))
    features.emplace_back("sse2");
  if (bit(l1.ecx, 0))
    features.emplace_back("sse3");
  if (bit(l1.ecx, 19))
    features.emplace_back("sse4.1");
  if (bit(l1.ecx, 20))
    features.emplace_back("sse4.2");
  if (bit(l1.ecx, 23))
    features.emplace_back("popcnt");
  // AVX state must be enabled by the OS (OSXSAVE + XCR0 bits 1 and 2).
  const bool os_avx = bit(l1.ecx, 27) && ((xgetbv0() & 0x6U) == 0x6U);
  const bool os_avx512 = os_avx && ((xgetbv0() & 0xE0U) == 0xE0U);
  if (os_avx && bit(l1.ecx, 28))
    features.emplace_back("avx");
  if (os_avx && bit(l1.ecx, 12))
    features.emplace_back("fma");
  if (max_leaf >= 7) {
    const CpuidRegs l7 = cpuid(7, 0);
    if (os_avx && bit(l7.ebx, 5))
      features.emplace_back("avx2");
    if (bit(l7.ebx, 3))
      features.emplace_back("bmi1");
    if (bit(l7.ebx, 8))
      features.emplace_back("bmi2");
    if (os_avx512 && bit(l7.ebx, 16))
      features.emplace_back("avx512f");
  }
  return features;
}
#endif

std::string os_name() {
#if defined(ATLAS_OS_WINDOWS)
  return "windows";
#elif defined(ATLAS_OS_MACOS)
  return "macos";
#elif defined(ATLAS_OS_LINUX)
  return "linux";
#else
  return "unknown";
#endif
}

std::string arch_name() {
#if defined(ATLAS_ARCH_X86_64)
  return "x86_64";
#elif defined(ATLAS_ARCH_ARM64)
  return "arm64";
#else
  return "unknown";
#endif
}

#if defined(ATLAS_OS_LINUX)
std::string linux_cpuinfo_field(const std::string& field) {
  std::ifstream in("/proc/cpuinfo");
  std::string line;
  while (std::getline(in, line)) {
    if (line.rfind(field, 0) == 0) {
      const auto colon = line.find(':');
      if (colon != std::string::npos && colon + 2 <= line.size()) {
        return line.substr(colon + 2);
      }
    }
  }
  return {};
}
#endif

#if defined(ATLAS_OS_MACOS)
std::string sysctl_string(const char* name) {
  std::size_t size = 0;
  if (sysctlbyname(name, nullptr, &size, nullptr, 0) != 0 || size == 0) {
    return {};
  }
  std::string value(size, '\0');
  if (sysctlbyname(name, value.data(), &size, nullptr, 0) != 0) {
    return {};
  }
  value.resize(std::strlen(value.c_str()));
  return value;
}

std::uint64_t sysctl_u64(const char* name) {
  std::uint64_t value = 0;
  std::size_t size = sizeof(value);
  if (sysctlbyname(name, &value, &size, nullptr, 0) != 0) {
    return 0;
  }
  return value;
}
#endif

}  // namespace

std::string compiler_id() {
  std::ostringstream out;
#if defined(__clang__)
  out << "clang " << __clang_major__ << '.' << __clang_minor__ << '.' << __clang_patchlevel__;
#elif defined(__GNUC__)
  out << "gcc " << __GNUC__ << '.' << __GNUC_MINOR__ << '.' << __GNUC_PATCHLEVEL__;
#elif defined(_MSC_VER)
  out << "msvc " << _MSC_FULL_VER;
#else
  out << "unknown";
#endif
  return out.str();
}

PlatformInfo platform_info() {
  PlatformInfo info;
  info.os = os_name();
  info.arch = arch_name();
  info.compiler = compiler_id();
  info.logical_cores = std::thread::hardware_concurrency();
  info.cpu_model = "unknown";

#if defined(ATLAS_ARCH_X86_64)
  info.cpu_model = x86_brand_string();
  info.cpu_features = x86_features();
#endif

#if defined(ATLAS_OS_WINDOWS)
  MEMORYSTATUSEX status{};
  status.dwLength = sizeof(status);
  if (GlobalMemoryStatusEx(&status) != 0) {
    info.total_memory_bytes = status.ullTotalPhys;
  }
  DWORD length = 0;
  GetLogicalProcessorInformation(nullptr, &length);
  if (length > 0) {
    std::vector<SYSTEM_LOGICAL_PROCESSOR_INFORMATION> buffer(
        length / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION));
    if (GetLogicalProcessorInformation(buffer.data(), &length) != 0) {
      for (const auto& item : buffer) {
        if (item.Relationship == RelationCache && item.Cache.Level == 1 &&
            item.Cache.Type != CacheInstruction) {
          info.cache_line_bytes = item.Cache.LineSize;
          break;
        }
      }
    }
  }
#elif defined(ATLAS_OS_LINUX)
  const long pages = sysconf(_SC_PHYS_PAGES);
  const long page_size = sysconf(_SC_PAGE_SIZE);
  if (pages > 0 && page_size > 0) {
    info.total_memory_bytes =
        static_cast<std::uint64_t>(pages) * static_cast<std::uint64_t>(page_size);
  }
#if defined(_SC_LEVEL1_DCACHE_LINESIZE)
  const long line = sysconf(_SC_LEVEL1_DCACHE_LINESIZE);
  if (line > 0) {
    info.cache_line_bytes = static_cast<std::size_t>(line);
  }
#endif
  if (info.cpu_model == "unknown") {
    std::string model = linux_cpuinfo_field("model name");
    if (!model.empty()) {
      info.cpu_model = model;
    }
  }
#elif defined(ATLAS_OS_MACOS)
  info.total_memory_bytes = sysctl_u64("hw.memsize");
  info.cache_line_bytes = static_cast<std::size_t>(sysctl_u64("hw.cachelinesize"));
  std::string brand = sysctl_string("machdep.cpu.brand_string");
  if (!brand.empty()) {
    info.cpu_model = brand;
  }
#endif
  return info;
}

}  // namespace atlas
