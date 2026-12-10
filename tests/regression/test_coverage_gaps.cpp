// Tests for high-risk paths that coverage measurement (reports/QUALITY_AUDIT.md,
// 2026-11-27) found unexercised: solver failure exits, cancellation skip paths
// in every loop schedule, and Arena move assignment.

#include <atomic>
#include <cmath>
#include <limits>
#include <memory>
#include <utility>

#include <gtest/gtest.h>

#include "atlas/compute.hpp"
#include "atlas/core/error.hpp"
#include "atlas/memory/arena.hpp"
#include "atlas/runtime/parallel.hpp"
#include "atlas/runtime/task.hpp"
#include "atlas/runtime/thread_pool.hpp"

using namespace atlas;
using namespace atlas::compute;
using namespace atlas::runtime;

namespace {
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kInf = std::numeric_limits<double>::infinity();
}  // namespace

// --- Solver failure paths ---------------------------------------------------

TEST(SolverFailure, CgNonFiniteRhsIsBreakdown) {
  const CsrMatrix a = poisson_1d(10);
  Vector b(10, 1.0), x(10, 0.0);
  b[3] = kNaN;
  const auto r = conjugate_gradient(seq, CsrOperator(a), b, x);
  EXPECT_EQ(r.status, SolverStatus::breakdown);
  EXPECT_FALSE(r.converged());
}

TEST(SolverFailure, CgNonFiniteInitialGuessIsBreakdown) {
  const CsrMatrix a = poisson_1d(10);
  Vector b(10, 1.0), x(10, 0.0);
  x[0] = kInf;
  const auto r = conjugate_gradient(seq, CsrOperator(a), b, x);
  EXPECT_EQ(r.status, SolverStatus::breakdown);
}

TEST(SolverFailure, GmresNonFiniteRhsIsBreakdown) {
  const CsrMatrix a = poisson_1d(10);
  Vector b(10, 1.0), x(10, 0.0);
  b[9] = kInf;
  const auto r = gmres(seq, CsrOperator(a), b, x);
  EXPECT_EQ(r.status, SolverStatus::breakdown);
}

TEST(SolverFailure, GmresNonFiniteInitialGuessIsBreakdown) {
  const CsrMatrix a = poisson_1d(10);
  Vector b(10, 1.0), x(10, 0.0);
  x[5] = kNaN;
  const auto r = gmres(seq, CsrOperator(a), b, x);
  EXPECT_EQ(r.status, SolverStatus::breakdown);
}

TEST(SolverFailure, GmresMaxIterationsReportedNotThrown) {
  const CsrMatrix a = poisson_1d(400);
  Vector b(400, 1.0), x(400, 0.0);
  const auto r = gmres(seq, CsrOperator(a), b, x, {.max_iterations = 4, .restart = 2});
  EXPECT_EQ(r.status, SolverStatus::max_iterations_reached);
  EXPECT_FALSE(r.converged());
  EXPECT_LE(r.iterations, 4u);
  EXPECT_TRUE(std::isfinite(r.residual_norm));
}

TEST(SolverFailure, StatusNamesAreDistinct) {
  EXPECT_EQ(to_string(SolverStatus::converged), "converged");
  EXPECT_EQ(to_string(SolverStatus::max_iterations_reached), "max_iterations_reached");
  EXPECT_EQ(to_string(SolverStatus::breakdown), "breakdown");
}

// --- Cancellation skip paths, every schedule ---------------------------------

class CancellationBySchedule : public ::testing::TestWithParam<Schedule> {};

TEST_P(CancellationBySchedule, CancelBeforeChunksStartSkipsThemAndThrows) {
  ThreadPool pool({.num_threads = 4});
  CancellationSource source;
  const ExecutionPolicy policy(
      pool, {.schedule = GetParam(), .grain = 16, .cancellation = source.token()});
  std::atomic<std::size_t> visited{0};
  try {
    parallel_for(policy, 0, 1 << 16, [&](std::size_t) {
      if (visited.fetch_add(1) == 0)
        source.cancel();  // cancel from inside the first iteration that runs
    });
    FAIL() << "expected cancellation";
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::cancelled);
  }
  EXPECT_LT(visited.load(), std::size_t{1} << 16);
}

TEST_P(CancellationBySchedule, AlreadyCancelledTokenRunsNothing) {
  ThreadPool pool({.num_threads = 4});
  CancellationSource source;
  source.cancel();
  const ExecutionPolicy policy(
      pool, {.schedule = GetParam(), .grain = 16, .cancellation = source.token()});
  std::atomic<std::size_t> visited{0};
  EXPECT_THROW(parallel_for(policy, 0, 4096, [&](std::size_t) { visited.fetch_add(1); }),
               AtlasError);
  EXPECT_EQ(visited.load(), 0u);
}

INSTANTIATE_TEST_SUITE_P(AllSchedules, CancellationBySchedule,
                         ::testing::Values(Schedule::static_block, Schedule::dynamic,
                                           Schedule::guided, Schedule::recursive),
                         [](const ::testing::TestParamInfo<Schedule>& p) {
                           return std::string(to_string(p.param));
                         });

// --- Arena move assignment ---------------------------------------------------

TEST(ArenaMoveAssign, TransfersChunksAndReleasesOldOnes) {
  memory::Arena source(1024);
  (void)source.allocate(3000, 16);  // forces more than one chunk
  const std::size_t reserved = source.bytes_reserved();
  const std::size_t used = source.bytes_used();

  memory::Arena target(256);
  (void)target.allocate(100, 8);  // target owns memory that must be released
  target = std::move(source);

  EXPECT_EQ(target.bytes_reserved(), reserved);
  EXPECT_EQ(target.bytes_used(), used);
  EXPECT_EQ(source.chunk_count(), 0u);  // NOLINT(bugprone-use-after-move)
  EXPECT_EQ(source.bytes_used(), 0u);   // NOLINT(bugprone-use-after-move)

  // Both objects stay usable after the move.
  auto* p = target.create<int>(42);
  EXPECT_EQ(*p, 42);
  auto* q = source.create<int>(7);  // NOLINT(bugprone-use-after-move)
  EXPECT_EQ(*q, 7);
}

TEST(ArenaMoveAssign, SelfMoveIsANoOp) {
  memory::Arena arena(512);
  (void)arena.allocate(100, 8);
  const std::size_t used = arena.bytes_used();
  memory::Arena& alias = arena;
  arena = std::move(alias);
  EXPECT_EQ(arena.bytes_used(), used);
}

// --- Task small-buffer storage ------------------------------------------------

namespace {
struct Counted {
  static inline int alive = 0;
  int* hits;
  explicit Counted(int* h) : hits(h) { ++alive; }
  Counted(const Counted& o) : hits(o.hits) { ++alive; }
  Counted(Counted&& o) noexcept : hits(o.hits) { ++alive; }
  Counted& operator=(const Counted&) = delete;
  Counted& operator=(Counted&&) = delete;
  ~Counted() { --alive; }
  void operator()() const { ++*hits; }
};
struct Big {
  Counted c;
  char pad[256] = {};
  void operator()() const { c(); }
};
}  // namespace

TEST(TaskStorage, InlineAndHeapCallablesRunMoveAndDestroyOnce) {
  int hits = 0;
  {
    Task small(Counted{&hits});
    Task big(Big{Counted{&hits}});
    EXPECT_EQ(Counted::alive, 2);
    Task moved_small(std::move(small));
    Task moved_big(std::move(big));
    EXPECT_FALSE(small.valid());  // NOLINT(bugprone-use-after-move)
    EXPECT_FALSE(big.valid());    // NOLINT(bugprone-use-after-move)
    EXPECT_EQ(Counted::alive, 2);
    moved_small();
    moved_big();
    EXPECT_EQ(hits, 2);
    moved_small = std::move(moved_big);  // destroys the small callable
    EXPECT_EQ(Counted::alive, 1);
    moved_small();
    EXPECT_EQ(hits, 3);
  }
  EXPECT_EQ(Counted::alive, 0);
}

TEST(TaskStorage, MoveOnlyCaptureWorks) {
  auto p = std::make_unique<int>(5);
  int out = 0;
  Task t([q = std::move(p), &out] { out = *q; });
  Task u(std::move(t));
  u();
  EXPECT_EQ(out, 5);
}
