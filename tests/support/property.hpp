#pragma once

// Tiny property-based testing helper: runs a body for seeds 1..N and reports
// the failing seed so that a failure can be reproduced exactly (Atlas's Rng
// is portable, so the same seed generates the same case on every platform).
//
//   ATLAS_PROPERTY(seed, atlas_test::property_cases()) {
//     Rng rng(seed);
//     ...EXPECT_*...
//   }
//
// Iteration stops at the first failing seed. Set ATLAS_PROPERTY_CASES to run
// more (or fewer) cases per property, e.g. in the stress workflow.

#include <cstdint>
#include <cstdlib>
#include <string>

#include <gtest/gtest.h>

namespace atlas_test {

inline std::uint64_t env_u64(const char* name, std::uint64_t fallback) {
#if defined(_MSC_VER)
  char* raw = nullptr;
  std::size_t len = 0;
  if (_dupenv_s(&raw, &len, name) != 0 || raw == nullptr) {
    return fallback;
  }
  std::string text(raw);
  std::free(raw);
#else
  const char* raw = std::getenv(name);  // NOLINT(concurrency-mt-unsafe)
  if (raw == nullptr) {
    return fallback;
  }
  std::string text(raw);
#endif
  char* end = nullptr;
  const unsigned long long value = std::strtoull(text.c_str(), &end, 10);
  return (end != text.c_str() && value > 0) ? value : fallback;
}

/// Number of random cases per property (default 150).
inline std::uint64_t property_cases(std::uint64_t fallback = 150) {
  return env_u64("ATLAS_PROPERTY_CASES", fallback);
}

}  // namespace atlas_test

#define ATLAS_PROPERTY(seed_var, count)                                                   \
  for (std::uint64_t seed_var = 1; seed_var <= (count) && !::testing::Test::HasFailure(); \
       ++seed_var)                                                                        \
    if (::testing::ScopedTrace atlas_trace_(__FILE__, __LINE__,                           \
                                            ::testing::Message() << "seed=" << seed_var); \
        true)
