#include <atomic>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/core/error.hpp"
#include "atlas/runtime.hpp"

using namespace atlas;
using namespace atlas::runtime;

using Combo = std::tuple<SchedulerKind, Schedule, std::size_t /*grain*/, std::size_t /*threads*/>;

class ParallelForTest : public ::testing::TestWithParam<Combo> {};

INSTANTIATE_TEST_SUITE_P(
    AllSchedules, ParallelForTest,
    ::testing::Combine(::testing::Values(SchedulerKind::central_queue,
                                         SchedulerKind::work_stealing),
                       ::testing::Values(Schedule::static_block, Schedule::dynamic,
                                         Schedule::guided, Schedule::recursive),
                       ::testing::Values(std::size_t{0}, std::size_t{1}, std::size_t{37}),
                       ::testing::Values(std::size_t{1}, std::size_t{4})));

TEST_P(ParallelForTest, VisitsEveryIndexExactlyOnce) {
  const auto [kind, schedule, grain, threads] = GetParam();
  ThreadPool pool({.num_threads = threads, .scheduler = kind});
  const ExecutionPolicy policy(pool, {.schedule = schedule, .grain = grain});
  for (std::size_t n : {0u, 1u, 7u, 1000u, 10007u}) {
    std::vector<std::atomic<int>> hits(n);
    parallel_for(policy, 0, n,
                 [&](std::size_t i) { hits[i].fetch_add(1, std::memory_order_relaxed); });
    for (std::size_t i = 0; i < n; ++i) {
      ASSERT_EQ(hits[i].load(), 1) << "index " << i << " n=" << n;
    }
  }
}

TEST_P(ParallelForTest, NonZeroBeginAndRangeBodies) {
  const auto [kind, schedule, grain, threads] = GetParam();
  ThreadPool pool({.num_threads = threads, .scheduler = kind});
  const ExecutionPolicy policy(pool, {.schedule = schedule, .grain = grain});
  std::atomic<std::size_t> total{0};
  parallel_for_range(policy, 100, 600, [&](std::size_t b, std::size_t e) {
    ASSERT_LE(100u, b);
    ASSERT_LE(b, e);
    ASSERT_LE(e, 600u);
    std::size_t local = 0;
    for (std::size_t i = b; i < e; ++i)
      local += i;
    total.fetch_add(local);
  });
  EXPECT_EQ(total.load(), (100u + 599u) * 500u / 2u);
}

TEST_P(ParallelForTest, ExceptionPropagates) {
  const auto [kind, schedule, grain, threads] = GetParam();
  ThreadPool pool({.num_threads = threads, .scheduler = kind});
  const ExecutionPolicy policy(pool, {.schedule = schedule, .grain = grain});
  EXPECT_THROW(parallel_for(policy, 0, 1000,
                            [](std::size_t i) {
                              if (i == 500)
                                throw std::out_of_range("500");
                            }),
               std::out_of_range);
}

TEST(ParallelReduce, BitwiseIdenticalAcrossThreadCountsAndSchedules) {
  std::vector<double> data(100003);
  for (std::size_t i = 0; i < data.size(); ++i)
    data[i] = std::sin(static_cast<double>(i)) * 1e-3 + 1.0 / (1.0 + static_cast<double>(i));
  auto chunk = [&](std::size_t b, std::size_t e, double acc) {
    for (std::size_t i = b; i < e; ++i)
      acc += data[i];
    return acc;
  };
  const double reference = parallel_reduce(seq, 0, data.size(), 0.0, chunk, std::plus<>{});
  for (std::size_t threads : {1u, 2u, 3u, 8u}) {
    for (Schedule s :
         {Schedule::static_block, Schedule::dynamic, Schedule::guided, Schedule::recursive}) {
      ThreadPool pool({.num_threads = threads});
      const double r = parallel_reduce(ExecutionPolicy(pool, {.schedule = s}), 0, data.size(), 0.0,
                                       chunk, std::plus<>{});
      EXPECT_EQ(r, reference) << threads << " threads, " << to_string(s);
    }
  }
}

TEST(ParallelReduce, EmptyRangeReturnsIdentity) {
  ThreadPool pool({.num_threads = 2});
  const int r = parallel_reduce(
      ExecutionPolicy(pool), 5, 5, 42, [](std::size_t, std::size_t, int acc) { return acc; },
      std::plus<>{});
  EXPECT_EQ(r, 42);
}

TEST(ParallelTransform, MapsAndChecksSizes) {
  ThreadPool pool({.num_threads = 3});
  std::vector<int> in(1000);
  std::iota(in.begin(), in.end(), 0);
  std::vector<long> out(1000);
  parallel_transform<int, long>(ExecutionPolicy(pool), in, out, [](int x) { return 2L * x; });
  for (std::size_t i = 0; i < out.size(); ++i)
    ASSERT_EQ(out[i], 2L * static_cast<long>(i));
  std::vector<long> wrong(3);
  EXPECT_THROW((parallel_transform<int, long>(ExecutionPolicy(pool), in, wrong,
                                              [](int x) { return long{x}; })),
               AtlasError);
}

TEST(ParallelFor, CancellationStopsAndThrows) {
  ThreadPool pool({.num_threads = 2});
  CancellationSource source;
  std::atomic<std::size_t> visited{0};
  const ExecutionPolicy policy(
      pool, {.schedule = Schedule::dynamic, .grain = 1, .cancellation = source.token()});
  try {
    parallel_for(policy, 0, 100000, [&](std::size_t i) {
      visited.fetch_add(1);
      if (i == 10)
        source.cancel();
    });
    FAIL() << "expected cancellation";
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::cancelled);
  }
  EXPECT_LT(visited.load(), 100000u);
}

TEST(ParallelFor, SequentialPolicyRunsInline) {
  std::vector<int> v(10, 0);
  parallel_for(seq, 0, v.size(), [&](std::size_t i) { v[i] = static_cast<int>(i); });
  EXPECT_EQ(v[9], 9);
  EXPECT_FALSE(seq.is_parallel());
  EXPECT_EQ(seq.concurrency(), 1u);
}

TEST(ParallelFor, NestedParallelLoopsComplete) {
  ThreadPool pool({.num_threads = 4});
  const ExecutionPolicy policy(pool, {.schedule = Schedule::dynamic});
  std::atomic<long> total{0};
  parallel_for(policy, 0, 16, [&](std::size_t) {
    parallel_for(policy, 0, 100, [&](std::size_t j) { total.fetch_add(static_cast<long>(j)); });
  });
  EXPECT_EQ(total.load(), 16L * 4950L);
}
