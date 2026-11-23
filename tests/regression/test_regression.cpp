// Regression tests. Each test names the defect it guards against; add one
// for every bug fixed (see docs/contributing/testing.md).

#include <atomic>
#include <chrono>
#include <sstream>
#include <thread>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

using namespace atlas;

// parallel_reduce must not depend on thread count.
// (Design requirement R-001: bitwise reproducible reductions.)
TEST(Regression, R001_ReductionIndependentOfPoolSize) {
  const compute::Vector x = compute::random_vector(1'000'003, 77);
  const double s1 = compute::sum(runtime::seq, x);
  for (std::size_t t : {2u, 5u, 16u}) {
    runtime::ThreadPool pool({.num_threads = t});
    EXPECT_EQ(compute::sum(runtime::ExecutionPolicy(pool), x), s1);
  }
}

// R-002: Pool destruction while workers are asleep must not hang
// (lost-wakeup check between sleeping_ and queued_ counters).
TEST(Regression, R002_RepeatedCreateDestroyDoesNotHang) {
  for (int i = 0; i < 200; ++i) {
    runtime::ThreadPool pool({.num_threads = 3,
                              .scheduler = i % 2 == 0 ? runtime::SchedulerKind::work_stealing
                                                      : runtime::SchedulerKind::central_queue});
    if (i % 3 == 0) {
      pool.submit([] {}).get();
    }
  }
  SUCCEED();
}

// R-003: Bursty submit/wait cycles exercise sleep/wake transitions.
TEST(Regression, R003_BurstySubmitWaitCycles) {
  runtime::ThreadPool pool({.num_threads = 4});
  std::atomic<int> n{0};
  for (int round = 0; round < 300; ++round) {
    for (int i = 0; i < round % 7; ++i)
      pool.post([&] { n.fetch_add(1); });
    pool.wait_idle();
    if (round % 50 == 0)
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  int expected = 0;
  for (int round = 0; round < 300; ++round)
    expected += round % 7;
  EXPECT_EQ(n.load(), expected);
}

// R-004: GMRES with restart larger than n must clamp, not index out of range.
TEST(Regression, R004_GmresRestartLargerThanSystem) {
  const auto a = compute::poisson_1d(5);
  compute::Vector b(5, 1.0), x(5, 0.0);
  const auto r = compute::gmres(runtime::seq, compute::CsrOperator(a), b, x, {.restart = 100});
  EXPECT_TRUE(r.converged());
}

// R-005: Single-vertex and empty graphs.
TEST(Regression, R005_DegenerateGraphs) {
  runtime::ThreadPool pool({.num_threads = 2});
  const graph::CsrGraph one = graph::CsrGraph::from_edge_list(graph::EdgeList{1, {}});
  EXPECT_EQ(graph::bfs(runtime::ExecutionPolicy(pool), one, 0), std::vector<graph::vertex_t>{0});
  EXPECT_EQ(graph::connected_components(runtime::ExecutionPolicy(pool), one).size(), 1u);
  const graph::CsrGraph empty;
  EXPECT_TRUE(graph::connected_components(empty).empty());
}

// R-006: A Matrix Market header declaring an absurd entry count must yield a
// parse error, not a std::length_error / bad_alloc from reserving memory.
TEST(Regression, R006_MatrixMarketHugeHeaderDoesNotThrow) {
  std::istringstream in(
      "%%MatrixMarket matrix coordinate real general\n"
      "3 3 999999999999999999\n"
      "1 1 1.0\n");
  atlas::Result<compute::CooMatrix> r = atlas::Error{};
  EXPECT_NO_THROW(r = compute::read_matrix_market(in));
  ASSERT_FALSE(r);
  EXPECT_EQ(r.error().code(), ErrorCode::parse_error);
}

// R-007: Steal counters are recorded when a task is acquired, so they are
// visible to a thread that synchronizes with the stolen task's completion
// (previously counted after execution; IdleWorkersSteal was intermittently
// reporting zero steals).
TEST(Regression, R007_StealCountVisibleAfterCompletion) {
  runtime::ThreadPool pool({.num_threads = 2, .scheduler = runtime::SchedulerKind::work_stealing});
  std::atomic<bool> child_done{false};
  pool.submit([&] {
        runtime::TaskGroup g(pool);
        g.run([&] { child_done = true; });
        while (!child_done.load())
          std::this_thread::yield();  // do not help: force a steal
        g.wait();
      })
      .get();
  pool.wait_idle();
  std::uint64_t stolen = 0;
  for (const auto& w : pool.stats().workers)
    stolen += w.tasks_stolen;
  EXPECT_GE(stolen, 1u);
}

// R-008: Pools must also work with spinning disabled (sleep immediately).
TEST(Regression, R008_NoSpinPoolCompletesWork) {
  runtime::ThreadPool pool({.num_threads = 4, .spin_iterations = 0});
  std::atomic<int> n{0};
  for (int round = 0; round < 100; ++round) {
    runtime::parallel_for(pool, 0, 64, [&](std::size_t) { n.fetch_add(1); });
  }
  EXPECT_EQ(n.load(), 6400);
}

// R-009: A thread blocked in TaskGroup::wait() must wake up and help when a
// task of its group (running elsewhere) spawns subtasks after the waiter
// blocked. Previously the waiter slept until the whole group finished, so a
// recursive split could run on one worker at p = 2 (PERFORMANCE_AUDIT P-5).
TEST(Regression, R009_BlockedWaiterHelpsWithLateSubtasks) {
  runtime::ThreadPool pool({.num_threads = 2, .scheduler = runtime::SchedulerKind::work_stealing});
  constexpr int subtasks = 20;
  std::atomic<int> run_by_waiter{0};
  std::atomic<int> done{0};
  pool.submit([&] {
        const auto waiter = pool.current_worker_index();
        runtime::TaskGroup g(pool);
        std::atomic<bool> started{false};
        g.run([&] {
          started = true;
          // Give the waiter time to find no work and block.
          std::this_thread::sleep_for(std::chrono::milliseconds(20));
          for (int i = 0; i < subtasks; ++i) {
            g.run([&] {
              if (pool.current_worker_index() == waiter)
                run_by_waiter.fetch_add(1);
              std::this_thread::sleep_for(std::chrono::milliseconds(5));
              done.fetch_add(1);
            });
          }
        });
        // Do not help until the other worker has taken the first task.
        while (!started.load())
          std::this_thread::yield();
        g.wait();
      })
      .get();
  EXPECT_EQ(done.load(), subtasks);
  EXPECT_GE(run_by_waiter.load(), 1) << "waiting worker never helped with late subtasks";
}
