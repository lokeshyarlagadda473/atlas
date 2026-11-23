#include <atomic>
#include <mutex>
#include <stdexcept>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/core/error.hpp"
#include "atlas/runtime.hpp"

using namespace atlas;
using namespace atlas::runtime;

TEST(TaskGraph, EmptyGraphRuns) {
  ThreadPool pool({.num_threads = 2});
  TaskGraph g;
  const auto report = g.run(pool);
  EXPECT_EQ(report.nodes_executed, 0u);
}

TEST(TaskGraph, DiamondRespectsDependencies) {
  ThreadPool pool({.num_threads = 4});
  std::mutex m;
  std::vector<std::string> order;
  auto log = [&](std::string s) {
    return [&, s] {
      std::lock_guard<std::mutex> lock(m);
      order.push_back(s);
    };
  };
  TaskGraph g;
  const auto a = g.add_task(log("a"), "a");
  const auto b = g.add_task(log("b"), "b");
  const auto c = g.add_task(log("c"), "c");
  const auto d = g.add_task(log("d"), "d");
  g.add_dependency(a, b);
  g.add_dependency(a, c);
  g.add_dependency(b, d);
  g.add_dependency(c, d);
  EXPECT_EQ(g.num_dependencies(), 4u);
  for (int rep = 0; rep < 50; ++rep) {
    order.clear();
    const auto report = g.run(pool);
    ASSERT_EQ(order.size(), 4u);
    EXPECT_EQ(order.front(), "a");
    EXPECT_EQ(order.back(), "d");
    EXPECT_EQ(report.nodes_executed, 4u);
    EXPECT_LE(report.critical_path, report.wall_time);
  }
}

TEST(TaskGraph, LargeRandomDagExecutesInTopologicalOrder) {
  ThreadPool pool({.num_threads = 8});
  constexpr std::size_t n = 2000;
  std::vector<std::atomic<int>> finished(n);
  std::atomic<int> violations{0};
  TaskGraph g;
  std::vector<std::vector<std::size_t>> preds(n);
  // Deterministic pseudo-random DAG: edges only from lower to higher ids.
  std::uint64_t x = 12345;
  for (std::size_t i = 0; i < n; ++i) {
    for (int k = 0; k < 3 && i > 0; ++k) {
      x = x * 6364136223846793005ULL + 1442695040888963407ULL;
      preds[i].push_back(static_cast<std::size_t>((x >> 33) % i));
    }
  }
  for (std::size_t i = 0; i < n; ++i) {
    g.add_task([&, i] {
      for (const std::size_t p : preds[i]) {
        if (finished[p].load(std::memory_order_acquire) == 0)
          violations.fetch_add(1);
      }
      finished[i].store(1, std::memory_order_release);
    });
  }
  for (std::size_t i = 0; i < n; ++i) {
    for (const std::size_t p : preds[i])
      g.add_dependency(p, i);
  }
  const auto report = g.run(pool);
  EXPECT_EQ(report.nodes_executed, n);
  EXPECT_EQ(violations.load(), 0);
  // Same result sequentially.
  for (auto& f : finished)
    f = 0;
  EXPECT_EQ(g.run_sequential().nodes_executed, n);
  EXPECT_EQ(violations.load(), 0);
}

TEST(TaskGraph, CycleIsDetected) {
  ThreadPool pool({.num_threads = 2});
  TaskGraph g;
  const auto a = g.add_task([] {});
  const auto b = g.add_task([] {});
  const auto c = g.add_task([] {});
  g.add_dependency(a, b);
  g.add_dependency(b, c);
  g.add_dependency(c, b);
  EXPECT_EQ(g.validate().error().code(), ErrorCode::cycle_detected);
  try {
    g.run(pool);
    FAIL();
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::cycle_detected);
  }
  EXPECT_THROW(g.run_sequential(), AtlasError);
}

TEST(TaskGraph, InvalidEdgesRejected) {
  TaskGraph g;
  const auto a = g.add_task([] {});
  EXPECT_THROW(g.add_dependency(a, a), AtlasError);
  EXPECT_THROW(g.add_dependency(a, 99), AtlasError);
  EXPECT_THROW(g.add_task(std::function<void()>{}), AtlasError);
  EXPECT_EQ(g.name(a), "task0");
}

TEST(TaskGraph, FailureSkipsDependents) {
  ThreadPool pool({.num_threads = 2});
  std::atomic<bool> dependent_ran{false};
  TaskGraph g;
  const auto a = g.add_task([] { throw std::runtime_error("node failed"); });
  const auto b = g.add_task([&] { dependent_ran = true; });
  g.add_dependency(a, b);
  EXPECT_THROW(g.run(pool), std::runtime_error);
  EXPECT_FALSE(dependent_ran.load());
}

TEST(TaskGraph, WideGraphRunsConcurrently) {
  ThreadPool pool({.num_threads = 4});
  std::atomic<int> active{0};
  std::atomic<int> peak{0};
  TaskGraph g;
  for (int i = 0; i < 16; ++i) {
    g.add_task([&] {
      const int now = active.fetch_add(1) + 1;
      int p = peak.load();
      while (now > p && !peak.compare_exchange_weak(p, now)) {
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(5));
      active.fetch_sub(1);
    });
  }
  g.run(pool);
  EXPECT_GT(peak.load(), 1);
}
