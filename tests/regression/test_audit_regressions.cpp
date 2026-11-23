// Regression tests R-010 ... R-020, found by the release-readiness audit.
// Each of these failed on the code as it was before the audit; see
// QUALITY_AUDIT.md for the defect each one guards against.

#include <atomic>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

using namespace atlas;

namespace {
constexpr std::size_t huge = std::numeric_limits<std::size_t>::max();
}

// R-010: ceil_div wrapped for huge denominators, so an enormous grain made
// parallel_for / parallel_reduce silently do nothing (0 chunks).
TEST(AuditRegression, R010_HugeGrainDoesNotDropWork) {
  EXPECT_EQ(ceil_div(10, huge), 1u);
  EXPECT_EQ(ceil_div(huge, 2), huge / 2 + 1);
  EXPECT_EQ(ceil_div(0, 7), 0u);
  runtime::ThreadPool pool({.num_threads = 3});
  for (auto s : {runtime::Schedule::static_block, runtime::Schedule::dynamic,
                 runtime::Schedule::guided, runtime::Schedule::recursive}) {
    for (std::size_t begin : {std::size_t{0}, std::size_t{5}}) {
      std::vector<std::atomic<int>> hits(100);
      runtime::parallel_for(runtime::ExecutionPolicy(pool, {.schedule = s, .grain = huge}), begin,
                            begin + 100, [&](std::size_t i) { hits[i - begin].fetch_add(1); });
      for (auto& h : hits) {
        ASSERT_EQ(h.load(), 1) << runtime::to_string(s) << " begin=" << begin;
      }
    }
  }
  const int sum = runtime::parallel_reduce(
      runtime::ExecutionPolicy(pool, {.grain = huge}), 0, 100, 0,
      [](std::size_t b, std::size_t e, int acc) { return acc + static_cast<int>(e - b); },
      std::plus<>{});
  EXPECT_EQ(sum, 100);
}

// R-011: FixedBlockPool multiplied block_size * blocks_per_chunk (and rounded
// block_size up to the alignment) without overflow checks, handing out
// pointers beyond a tiny allocation.
TEST(AuditRegression, R011_FixedBlockPoolRejectsOverflowingGeometry) {
  EXPECT_THROW(memory::FixedBlockPool(
                   {.block_size = std::size_t{1} << 40, .blocks_per_chunk = std::size_t{1} << 30}),
               AtlasError);
  EXPECT_THROW(memory::FixedBlockPool({.block_size = huge - 1}), AtlasError);
  EXPECT_THROW(memory::FixedBlockPool({.block_size = 64, .blocks_per_chunk = huge}), AtlasError);
}

// R-012: Arena::allocate added alignment slack to the request and
// allocate_array computed sizeof(T) * n, both without overflow checks.
TEST(AuditRegression, R012_ArenaRejectsOverflowingRequests) {
  memory::Arena arena(4096);
  EXPECT_THROW((void)arena.allocate(huge - 8, 8), std::bad_alloc);
  EXPECT_THROW((void)arena.allocate_array<double>(huge / 4), std::bad_alloc);
  // The arena remains usable after a rejected request.
  void* p = arena.allocate(64, 64);
  EXPECT_NE(p, nullptr);
  EXPECT_TRUE(memory::is_aligned(p, 64));
}

// R-013: Matrix computed rows * cols in a member initializer, before its own
// overflow check; the wrapped product could be allocated (or throw a
// different exception type) first.
TEST(AuditRegression, R013_MatrixOverflowAlwaysThrowsAtlasError) {
  const std::pair<std::size_t, std::size_t> cases[] = {{std::size_t{1} << 33, std::size_t{1} << 33},
                                                       {huge, 2},
                                                       {(huge / 2) + 1, 2},
                                                       {std::size_t{3} << 62, 8}};
  for (const auto& [r, c] : cases) {
    try {
      compute::Matrix m(r, c);
      FAIL() << "expected overflow error for " << r << " x " << c;
    } catch (const AtlasError& e) {
      EXPECT_EQ(e.code(), ErrorCode::invalid_argument);
    }
  }
  EXPECT_NO_THROW(compute::Matrix(0, 5));
}

// R-014: a one-line edge list naming vertex 4294967294 inferred a vertex
// count equal to the invalid-vertex sentinel (and implied a ~32 GB array).
TEST(AuditRegression, R014_EdgeListRejectsOversizedInferredVertexCount) {
  std::istringstream in("0 4294967294\n");
  auto r = graph::read_edge_list(in);
  ASSERT_FALSE(r);
  EXPECT_EQ(r.error().code(), ErrorCode::parse_error);
}

// R-015: GMRES on non-finite input iterated to max_iterations and reported a
// misleading status; non-finite data must be reported as a breakdown at once.
TEST(AuditRegression, R015_NonFiniteInputIsBreakdown) {
  const auto a = compute::poisson_1d(20);
  compute::Vector b(20, 1.0), x(20, 0.0);
  b[3] = std::numeric_limits<double>::quiet_NaN();
  const auto r =
      compute::gmres(runtime::seq, compute::CsrOperator(a), b, x, {.max_iterations = 500});
  EXPECT_EQ(r.status, compute::SolverStatus::breakdown);
  EXPECT_EQ(r.iterations, 0u);

  compute::Vector b2(20, 1.0), x2(20, 0.0);
  x2[0] = std::numeric_limits<double>::infinity();
  EXPECT_EQ(compute::gmres(runtime::seq, compute::CsrOperator(a), b2, x2).status,
            compute::SolverStatus::breakdown);

  compute::Vector x3(20, 0.0);
  const auto cg = compute::conjugate_gradient(runtime::seq, compute::CsrOperator(a), b, x3);
  EXPECT_EQ(cg.status, compute::SolverStatus::breakdown);
  EXPECT_EQ(cg.iterations, 0u);
}

// R-016: JsonWriter copied invalid UTF-8 through, producing text that is not
// valid JSON (RFC 8259 requires UTF-8).
TEST(AuditRegression, R016_JsonWriterEmitsOnlyValidUtf8) {
  std::string bad = "a";
  bad += '\xFF';
  bad += "b";
  bad += '\xC3';
  bad += '(';
  bad += "\xE2\x82";
  bad += "z";
  const std::string escaped = JsonWriter::escape(bad);
  for (std::size_t i = 0; i < escaped.size(); ++i) {
    const auto c = static_cast<unsigned char>(escaped[i]);
    if (c < 0x80)
      continue;
    const std::size_t len = (c >= 0xF0) ? 4 : (c >= 0xE0) ? 3 : (c >= 0xC2) ? 2 : 0;
    ASSERT_NE(len, 0u) << "stray byte at " << i;
    ASSERT_LE(i + len, escaped.size());
    for (std::size_t k = 1; k < len; ++k) {
      ASSERT_EQ(static_cast<unsigned char>(escaped[i + k]) & 0xC0U, 0x80U) << "at " << i;
    }
    i += len - 1;
  }
  EXPECT_EQ(JsonWriter::escape("caf\xC3\xA9 \xE2\x82\xAC"), "caf\xC3\xA9 \xE2\x82\xAC");
}

// R-017: absurd thread counts reached the OS thread-creation path.
TEST(AuditRegression, R017_ThreadPoolRejectsAbsurdThreadCounts) {
  try {
    runtime::ThreadPool pool({.num_threads = 1'000'000});
    FAIL() << "expected invalid_argument";
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::invalid_argument);
  }
}

// R-018: make_rmat multiplied edge_factor * 2^scale without an overflow check.
TEST(AuditRegression, R018_RmatRejectsOverflowingEdgeCount) {
  EXPECT_THROW((void)graph::make_rmat(20, huge / 1000, 1), AtlasError);
}

// R-019: parallel_for threw `cancelled` after finishing every chunk if the
// token was cancelled while the last chunk ran; it must throw only if work
// was actually skipped.
TEST(AuditRegression, R019_CancellationAfterCompletionIsNotAnError) {
  runtime::ThreadPool pool({.num_threads = 3});
  for (auto s : {runtime::Schedule::static_block, runtime::Schedule::dynamic,
                 runtime::Schedule::guided, runtime::Schedule::recursive}) {
    runtime::CancellationSource source;
    std::atomic<int> ran{0};
    EXPECT_NO_THROW(runtime::parallel_for(
        runtime::ExecutionPolicy(pool, {.schedule = s, .grain = 1, .cancellation = source.token()}),
        0, 1,
        [&](std::size_t) {
          ran.fetch_add(1);
          source.cancel();  // cancel from the only (hence last) iteration
        }))
        << runtime::to_string(s);
    EXPECT_EQ(ran.load(), 1);
  }
  // Cancelled before the call: nothing runs and the call reports it.
  runtime::CancellationSource pre;
  pre.cancel();
  EXPECT_THROW(runtime::parallel_for(runtime::ExecutionPolicy(pool, {.cancellation = pre.token()}),
                                     0, 10, [](std::size_t) {}),
               AtlasError);
}

// R-020: the docs promise bitwise-identical GMRES iterates for any thread
// count; this was previously untested.
TEST(AuditRegression, R020_GmresIsBitwiseDeterministicAcrossThreadCounts) {
  const auto a = compute::convection_diffusion_1d(3000, 1.5);
  const compute::Vector b = compute::random_vector(3000, 99);
  const compute::SolverOptions opt{
      .relative_tolerance = 1e-10, .max_iterations = 400, .restart = 25};
  compute::Vector ref(3000, 0.0);
  const auto rs = compute::gmres(runtime::seq, compute::CsrOperator(a), b, ref, opt);
  for (std::size_t t : {2u, 3u, 8u}) {
    runtime::ThreadPool pool({.num_threads = t});
    compute::Vector x(3000, 0.0);
    const auto rp =
        compute::gmres(runtime::ExecutionPolicy(pool), compute::CsrOperator(a), b, x, opt);
    EXPECT_EQ(rp.iterations, rs.iterations) << t << " threads";
    EXPECT_EQ(x, ref) << t << " threads";
  }
}
