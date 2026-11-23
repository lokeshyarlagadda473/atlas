#include <sstream>
#include <thread>

#include <gtest/gtest.h>

#include "atlas/backend/backend.hpp"
#include "atlas/core/error.hpp"
#include "atlas/profiling/profiler.hpp"
#include "atlas/runtime.hpp"

using namespace atlas;

TEST(Profiler, RecordsAndSummarizesRegions) {
  profiling::Profiler p;
  for (int i = 0; i < 3; ++i) {
    profiling::ScopedRegion r(&p, "work");
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  {
    profiling::ScopedRegion r(&p, "other");
  }
  const auto summary = p.summary();
  ASSERT_EQ(summary.size(), 2u);
  EXPECT_EQ(summary[0].name, "work");  // sorted by total time
  EXPECT_EQ(summary[0].count, 3u);
  EXPECT_GE(summary[0].min_ns, 900'000);
  EXPECT_LE(summary[0].min_ns, summary[0].max_ns);
  p.set_metadata("workload", "test");
  std::ostringstream json, trace;
  p.write_json(json);
  p.write_chrome_trace(trace);
  EXPECT_NE(json.str().find("\"workload\": \"test\""), std::string::npos);
  EXPECT_NE(trace.str().find("\"ph\":\"X\""), std::string::npos);
  p.clear();
  EXPECT_TRUE(p.events().empty());
}

TEST(Profiler, DisabledAndNullAreNoOps) {
  profiling::Profiler p(false);
  {
    profiling::ScopedRegion r(&p, "x");
  }
  {
    profiling::ScopedRegion r(nullptr, "y");
  }
  EXPECT_TRUE(p.events().empty());
}

TEST(Profiler, ThreadSafeRecording) {
  profiling::Profiler p;
  runtime::ThreadPool pool({.num_threads = 4});
  runtime::parallel_for(pool, 0, 1000, [&](std::size_t) { profiling::ScopedRegion r(&p, "task"); });
  EXPECT_EQ(p.summary().at(0).count, 1000u);
}

TEST(MemoryUsage, ReportsOnSupportedPlatforms) {
  const auto usage = profiling::process_memory_usage();
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
  ASSERT_TRUE(usage.resident_bytes.has_value());
  EXPECT_GT(*usage.resident_bytes, 0u);
#endif
}

TEST(Reports, RuntimeStatsJson) {
  runtime::ThreadPool pool({.num_threads = 2, .enable_timing = true});
  pool.submit([] {}).get();
  std::ostringstream out;
  JsonWriter w(out);
  profiling::write_json(w, pool.stats());
  EXPECT_TRUE(w.complete());
  EXPECT_NE(out.str().find("\"scheduler\": \"work_stealing\""), std::string::npos);
}

TEST(Backend, CpuIsTheOnlyAvailableBackend) {
  EXPECT_EQ(backend::available_backends(),
            std::vector<backend::DeviceKind>{backend::DeviceKind::cpu});
  auto cuda = backend::create_backend(backend::DeviceKind::cuda);
  ASSERT_FALSE(cuda);
  EXPECT_EQ(cuda.error().code(), ErrorCode::unsupported);
  EXPECT_FALSE(backend::create_backend(backend::DeviceKind::hip));
}

TEST(Backend, CpuBackendExecutesAndAllocates) {
  auto created = backend::create_backend(backend::DeviceKind::cpu);
  ASSERT_TRUE(created);
  backend::Backend& b = *created.value();
  const auto info = b.device_info();
  EXPECT_EQ(info.kind, backend::DeviceKind::cpu);
  EXPECT_GE(info.compute_units, 1u);
  auto* data = static_cast<int*>(b.allocate(1000 * sizeof(int), 64));
  b.parallel_for(1000, [&](std::size_t lo, std::size_t hi) {
    for (std::size_t i = lo; i < hi; ++i)
      data[i] = static_cast<int>(i);
  });
  b.synchronize();
  long total = 0;
  for (int i = 0; i < 1000; ++i)
    total += data[i];
  EXPECT_EQ(total, 999L * 1000L / 2L);
  b.deallocate(data);
}
