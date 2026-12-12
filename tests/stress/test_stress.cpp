// Long-running concurrency stress tests. NOT part of the normal test run:
// build with -DATLAS_BUILD_STRESS_TESTS=ON (see the "stress" CMake presets
// and .github/workflows/stress.yml). Intensity scales with the environment
// variable ATLAS_STRESS_SCALE (default 1).
//
// Every test body runs under a watchdog: a suspected deadlock aborts the
// process with a message instead of silently hanging until a CI timeout.

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <exception>
#include <future>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "property.hpp"

using namespace atlas;
using namespace std::chrono_literals;

namespace {

std::uint64_t scale() {
  return atlas_test::env_u64("ATLAS_STRESS_SCALE", 1);
}

template <class F>
void with_watchdog(std::chrono::seconds limit, F&& body) {
  std::promise<void> finished;
  std::future<void> done = finished.get_future();
  std::exception_ptr error;
  std::thread worker([&] {
    try {
      body();
    } catch (...) {
      error = std::current_exception();
    }
    finished.set_value();
  });
  if (done.wait_for(limit) == std::future_status::timeout) {
    std::fprintf(stderr,
                 "\nWATCHDOG: stress test exceeded %lld s - suspected deadlock; aborting.\n",
                 static_cast<long long>(limit.count()));
    std::fflush(stderr);
    std::abort();
  }
  worker.join();
  if (error) {
    std::rethrow_exception(error);
  }
}

}  // namespace

TEST(Stress, ShutdownRacingWithPostersNeverLosesAcceptedTasks) {
  with_watchdog(300s, [] {
    for (std::uint64_t it = 0; it < 300 * scale(); ++it) {
      Rng rng(it + 1);
      std::atomic<std::uint64_t> executed{0}, accepted{0};
      runtime::ThreadPool pool({.num_threads = 1 + rng.uniform_below(8),
                                .scheduler = rng.uniform_below(2) == 0
                                                 ? runtime::SchedulerKind::work_stealing
                                                 : runtime::SchedulerKind::central_queue,
                                .spin_iterations = rng.uniform_below(2) == 0 ? 0u : 256u});
      std::vector<std::thread> posters;
      for (int p = 0; p < 4; ++p) {
        posters.emplace_back([&] {
          for (;;) {
            try {
              pool.post([&] { executed.fetch_add(1, std::memory_order_relaxed); });
              accepted.fetch_add(1, std::memory_order_relaxed);
            } catch (const AtlasError& e) {
              ASSERT_EQ(e.code(), ErrorCode::shutdown);
              return;
            }
          }
        });
      }
      std::this_thread::sleep_for(std::chrono::microseconds(rng.uniform_below(2000)));
      pool.shutdown();
      for (auto& t : posters)
        t.join();
      // shutdown() drains: every accepted task has run exactly once.
      ASSERT_EQ(executed.load(), accepted.load()) << "iteration " << it;
    }
  });
}

TEST(Stress, NestedSubmissionAndGroupWaitsBalance) {
  with_watchdog(300s, [] {
    runtime::ThreadPool pool({.num_threads = 4});
    std::atomic<std::uint64_t> leaves{0};
    // Each task at depth d > 0 spawns 3 children through a TaskGroup and waits
    // for them; depth-0 tasks are leaves. Total leaves = 3^depth per root.
    std::function<void(int)> tree = [&](int depth) {
      if (depth == 0) {
        leaves.fetch_add(1, std::memory_order_relaxed);
        return;
      }
      runtime::TaskGroup group(pool);
      for (int c = 0; c < 3; ++c) {
        group.run([&tree, depth] { tree(depth - 1); });
      }
      group.wait();
    };
    constexpr int depth = 6;  // 729 leaves per root
    const std::uint64_t roots_per_producer = 20 * scale();
    std::vector<std::thread> producers;
    for (int p = 0; p < 8; ++p) {
      producers.emplace_back([&] {
        for (std::uint64_t r = 0; r < roots_per_producer; ++r) {
          pool.submit([&tree] { tree(depth); }).get();
        }
      });
    }
    for (auto& t : producers)
      t.join();
    EXPECT_EQ(leaves.load(), 8 * roots_per_producer * 729);
  });
}

// Targets the lock-free Chase-Lev deques (ADR-0005). A sum of counters can
// hide a lost task plus a duplicated one, so every task gets its own slot and
// the test asserts that each slot was hit exactly once. Bursts of 2000
// children from one worker force the deque to grow (initial capacity 256)
// while idle workers and an external helper thread steal concurrently.
TEST(Stress, ChaseLevDequesRunEveryTaskExactlyOnceAcrossGrowthAndSteals) {
  with_watchdog(300s, [] {
    for (std::size_t threads : {2U, 4U, 8U}) {
      runtime::ThreadPool pool({.num_threads = threads, .spin_iterations = 0});
      const std::size_t rounds = 10 * scale();
      static constexpr std::size_t burst = 2000;
      for (std::size_t r = 0; r < rounds; ++r) {
        std::vector<std::atomic<std::uint8_t>> hits(burst * 4);
        runtime::TaskGroup outer(pool);
        for (std::size_t q = 0; q < 4; ++q) {
          outer.run([&, q] {
            runtime::TaskGroup inner(pool);  // children go to this worker's deque
            for (std::size_t i = 0; i < burst; ++i) {
              inner.run(
                  [&hits, q, i] { hits[q * burst + i].fetch_add(1, std::memory_order_relaxed); });
            }
            inner.wait();
          });
        }
        outer.wait();  // this (non-worker) thread helps by stealing
        for (std::size_t k = 0; k < hits.size(); ++k) {
          ASSERT_EQ(hits[k].load(), 1U) << "task " << k << " threads " << threads;
        }
      }
      std::uint64_t peak = 0;
      for (const auto& w : pool.stats().workers) {
        peak = std::max(peak, w.peak_queue_depth);
      }
      EXPECT_GT(peak, 256U) << "the growth path was not exercised";
    }
  });
}

TEST(Stress, OversubscribedPoolMakesProgressOnAllAlgorithms) {
  with_watchdog(300s, [] {
    runtime::ThreadPool pool({.num_threads = 64});
    const runtime::ExecutionPolicy par(pool, {.schedule = runtime::Schedule::recursive});
    for (std::uint64_t round = 0; round < 20 * scale(); ++round) {
      const compute::Vector x = compute::random_vector(100000, round + 1);
      EXPECT_EQ(compute::dot(par, x, x), compute::dot(runtime::seq, x, x));
      const auto g =
          graph::CsrGraph::from_edge_list(graph::make_rmat(12, 6, round + 1), {.symmetrize = true});
      EXPECT_EQ(graph::bfs(par, g, 0), graph::bfs(g, 0));
      EXPECT_EQ(graph::connected_components(par, g), graph::connected_components(g));
    }
  });
}

TEST(Stress, ManyThreadsRunIndependentOperationsOnOnePool) {
  with_watchdog(300s, [] {
    runtime::ThreadPool pool({.num_threads = 4});
    std::atomic<int> failures{0};
    std::vector<std::thread> clients;
    for (int c = 0; c < 8; ++c) {
      clients.emplace_back([&, c] {
        Rng rng(static_cast<std::uint64_t>(c) + 100);
        for (std::uint64_t i = 0; i < 200 * scale(); ++i) {
          const auto schedule = static_cast<runtime::Schedule>(rng.uniform_below(4));
          const std::size_t n = 1 + rng.uniform_below(5000);
          const runtime::ExecutionPolicy par(
              pool, {.schedule = schedule, .grain = rng.uniform_below(100)});
          const std::uint64_t got = runtime::parallel_reduce(
              par, 0, n, std::uint64_t{0},
              [](std::size_t b, std::size_t e, std::uint64_t acc) {
                for (std::size_t k = b; k < e; ++k)
                  acc += k;
                return acc;
              },
              std::plus<>{});
          if (got != static_cast<std::uint64_t>(n) * (n - 1) / 2)
            failures.fetch_add(1);
          std::atomic<std::size_t> nodes{0};
          runtime::TaskGraph g;
          std::vector<runtime::TaskGraph::NodeId> ids;
          for (int k = 0; k < 20; ++k) {
            ids.push_back(g.add_task([&nodes] { nodes.fetch_add(1); }));
            if (k > 1)
              g.add_dependency(ids[static_cast<std::size_t>(k) / 2], ids.back());
          }
          g.run(pool);
          if (nodes.load() != 20)
            failures.fetch_add(1);
        }
      });
    }
    for (auto& t : clients)
      t.join();
    EXPECT_EQ(failures.load(), 0);
  });
}

TEST(Stress, RandomCancellationAndExceptionsNeverHangOrLeakWork) {
  with_watchdog(300s, [] {
    runtime::ThreadPool pool({.num_threads = 3});
    Rng rng(2026);
    for (std::uint64_t i = 0; i < 2000 * scale(); ++i) {
      const std::size_t n = 1 + rng.uniform_below(3000);
      const std::size_t trigger = rng.uniform_below(n);
      const int mode = static_cast<int>(rng.uniform_below(3));  // 0 none, 1 throw, 2 cancel
      runtime::CancellationSource source;
      std::atomic<std::size_t> ran{0};
      const runtime::ExecutionPolicy par(
          pool, {.schedule = static_cast<runtime::Schedule>(rng.uniform_below(4)),
                 .grain = 1 + rng.uniform_below(64),
                 .cancellation = source.token()});
      bool threw = false, cancelled = false;
      try {
        runtime::parallel_for(par, 0, n, [&](std::size_t k) {
          ran.fetch_add(1);
          if (k == trigger && mode == 1)
            throw std::runtime_error("boom");
          if (k == trigger && mode == 2)
            source.cancel();
        });
      } catch (const AtlasError& e) {  // derives from std::runtime_error: catch it first
        cancelled = e.code() == ErrorCode::cancelled;
      } catch (const std::runtime_error&) {
        threw = true;
      }
      ASSERT_LE(ran.load(), n);
      if (mode == 0) {
        ASSERT_EQ(ran.load(), n);
        ASSERT_FALSE(threw || cancelled);
      }
      if (mode == 1) {
        ASSERT_TRUE(threw);
      }
      // Cancellation may or may not skip work, depending on timing, but a
      // cancelled call must have skipped something, and a complete one must not throw.
      if (cancelled) {
        ASSERT_LT(ran.load(), n);
      }
      if (!cancelled && !threw) {
        ASSERT_EQ(ran.load(), n);
      }
    }
  });
}

TEST(Stress, MemoryAllocatorsUnderContentionKeepTheirContents) {
  with_watchdog(300s, [] {
    memory::FixedBlockPool blocks({.block_size = 48, .blocks_per_chunk = 128, .thread_safe = true});
    memory::BufferPool buffers(
        {.alignment = 64, .max_cached_buffer_bytes = 1 << 16, .max_total_cached_bytes = 1 << 20});
    std::atomic<int> corrupt{0};
    std::vector<std::thread> workers;
    for (int t = 0; t < 8; ++t) {
      workers.emplace_back([&, t] {
        Rng rng(static_cast<std::uint64_t>(t) + 1);
        memory::Arena arena(512);
        std::vector<std::pair<unsigned char*, unsigned char>> mine;
        for (std::uint64_t step = 0; step < 20000 * scale(); ++step) {
          const auto pat = static_cast<unsigned char>(static_cast<std::uint64_t>(t) * 16 + 1 +
                                                      rng.uniform_below(15));
          if (mine.size() < 50 && rng.uniform_below(2) == 0) {
            auto* p = static_cast<unsigned char*>(blocks.allocate());
            std::memset(p, pat, 48);
            mine.emplace_back(p, pat);
          } else if (!mine.empty()) {
            const auto [p, expected] = mine.back();
            for (int b = 0; b < 48; ++b) {
              if (p[b] != expected)
                corrupt.fetch_add(1);
            }
            blocks.deallocate(p);
            mine.pop_back();
          }
          if (step % 7 == 0) {
            memory::Buffer buf = buffers.acquire(1 + rng.uniform_below(70000));
            std::memset(buf.data(), pat, buf.size());
            if (static_cast<unsigned char>(buf.data()[buf.size() - 1]) != pat)
              corrupt.fetch_add(1);
          }
          if (step % 11 == 0) {
            auto* a = static_cast<unsigned char*>(arena.allocate(1 + rng.uniform_below(300), 16));
            *a = pat;
          }
          if (step % 5000 == 0)
            arena.reset();
        }
        for (const auto& [p, expected] : mine)
          blocks.deallocate(p);
      });
    }
    for (auto& w : workers)
      w.join();
    EXPECT_EQ(corrupt.load(), 0);
    EXPECT_EQ(blocks.stats().in_use, 0u);
    EXPECT_EQ(buffers.stats().outstanding, 0u);
  });
}

TEST(Stress, StatisticsCanBeReadWhileWorkRuns) {
  with_watchdog(300s, [] {
    runtime::ThreadPool pool({.num_threads = 4, .enable_timing = true});
    std::atomic<bool> stop{false};
    std::thread reader([&] {
      std::uint64_t last = 0;
      while (!stop.load()) {
        const auto s = pool.stats();
        ASSERT_GE(s.tasks_executed, 0u);
        (void)last;
        last = s.tasks_submitted;
        (void)s.utilization();
      }
    });
    std::atomic<std::uint64_t> n{0};
    for (std::uint64_t i = 0; i < 200 * scale(); ++i) {
      runtime::parallel_for(pool, 0, 5000,
                            [&](std::size_t) { n.fetch_add(1, std::memory_order_relaxed); });
    }
    stop = true;
    reader.join();
    pool.wait_idle();
    EXPECT_EQ(n.load(), 200 * scale() * 5000);
    EXPECT_EQ(pool.stats().tasks_executed, pool.stats().tasks_submitted);
  });
}

TEST(Stress, RepeatedPoolCreationAndDestructionWithWorkInFlight) {
  with_watchdog(300s, [] {
    for (std::uint64_t it = 0; it < 1000 * scale(); ++it) {
      Rng rng(it + 7);
      std::atomic<int> count{0};
      const int tasks = static_cast<int>(rng.uniform_below(200));
      {
        runtime::ThreadPool pool({.num_threads = 1 + rng.uniform_below(6)});
        for (int k = 0; k < tasks; ++k) {
          pool.post([&count, &pool, k] {
            count.fetch_add(1);
            if (k % 10 == 0)
              pool.post([&count] { count.fetch_add(1); });  // nested post while draining
          });
        }
      }  // destructor drains everything, including nested posts
      ASSERT_EQ(count.load(), tasks + (tasks + 9) / 10) << "iteration " << it;
    }
  });
}
