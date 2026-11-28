// Regression tests R-010 ... R-020, found by the release-readiness audit.
// Each of these failed on the code as it was before the audit; see
// reports/QUALITY_AUDIT.md for the defect each one guards against.

#include <atomic>
#include <cmath>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "json_validator.hpp"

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

// R-021: CsrGraph::is_symmetric is documented as "for every edge (u, v) the
// edge (v, u) exists", but compared edge multiplicities: a duplicated edge
// made a symmetric graph report false. Found by the graph property test.
TEST(AuditRegression, R021_SymmetryIgnoresEdgeMultiplicity) {
  const graph::EdgeList multi{3, {{0, 1}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 1}, {2, 1}}};
  EXPECT_TRUE(graph::CsrGraph::from_edge_list(multi).is_symmetric());
  const graph::EdgeList missing{3, {{0, 1}, {0, 1}, {1, 0}, {1, 2}}};  // 2 -> 1 absent
  EXPECT_FALSE(graph::CsrGraph::from_edge_list(missing).is_symmetric());
  EXPECT_TRUE(graph::CsrGraph::from_edge_list(graph::EdgeList{2, {{0, 0}, {1, 1}}}).is_symmetric());
  EXPECT_TRUE(graph::CsrGraph().is_symmetric());
  // Raw (unsorted) adjacency arrays are accepted by the constructor too.
  EXPECT_TRUE(graph::CsrGraph(3, {0, 2, 4, 6}, {2, 1, 2, 0, 1, 0}).is_symmetric());
}

// ---------------------------------------------------------------------------
// Locale independence and parser strictness (R-022 ... R-027)
// ---------------------------------------------------------------------------

namespace {
/// A hostile global locale: decimal comma and '.' thousands grouping. Any code
/// that formats or parses numbers through a default-constructed stream
/// misbehaves under it ("1.234.567", "1,5").
struct HostileNumpunct : std::numpunct<char> {
  char do_decimal_point() const override { return ','; }
  char do_thousands_sep() const override { return '.'; }
  std::string do_grouping() const override { return "\3"; }
};

class ScopedHostileLocale {
 public:
  ScopedHostileLocale()
      : old_(std::locale::global(std::locale(std::locale::classic(), new HostileNumpunct))) {}
  ~ScopedHostileLocale() { std::locale::global(old_); }
  ScopedHostileLocale(const ScopedHostileLocale&) = delete;
  ScopedHostileLocale& operator=(const ScopedHostileLocale&) = delete;

 private:
  std::locale old_;
};
}  // namespace

// R-022: JsonWriter wrote integers through the stream's locale, so a global
// locale with digit grouping produced invalid JSON such as 1.234.567.
TEST(AuditRegression, R022_JsonIsValidUnderAGroupingLocale) {
  ScopedHostileLocale locale;
  std::ostringstream out;
  JsonWriter w(out, false);
  w.begin_object()
      .field("big", std::int64_t{1234567})
      .field("neg", std::int64_t{-9876543210})
      .field("u", std::uint64_t{18446744073709551615ULL})
      .field("d", 1234.5);
  w.end_object();
  std::string err;
  EXPECT_TRUE(atlas_test::is_valid_json(out.str(), &err)) << err << "\n" << out.str();
  EXPECT_NE(out.str().find("\"big\":1234567"), std::string::npos) << out.str();
  EXPECT_NE(out.str().find("\"d\":1234.5"), std::string::npos) << out.str();
}

// R-023: Matrix Market and edge-list readers/writers followed the global
// locale: under a decimal-comma locale "1.5" was silently read as 1.
TEST(AuditRegression, R023_TextFormatsRoundTripUnderADecimalCommaLocale) {
  ScopedHostileLocale locale;
  compute::CooMatrix m(2000, 2000);
  m.add(1234, 1999, 1.5);
  m.add(0, 0, -0.25);
  std::stringstream mm;
  ASSERT_TRUE(compute::write_matrix_market(mm, m).ok());
  EXPECT_NE(mm.str().find("1235 2000 1.5"), std::string::npos) << mm.str();
  auto back = compute::read_matrix_market(mm);
  ASSERT_TRUE(back) << back.error().describe();
  const auto csr = compute::CsrMatrix::from_coo(back.value());
  EXPECT_EQ(csr.to_dense()(1234, 1999), 1.5);
  EXPECT_EQ(csr.to_dense()(0, 0), -0.25);

  std::istringstream hand("%%MatrixMarket matrix coordinate real general\n2 2 1\n1 2 1.5\n");
  auto hm = compute::read_matrix_market(hand);
  ASSERT_TRUE(hm);
  EXPECT_EQ(compute::CsrMatrix::from_coo(hm.value()).to_dense()(0, 1), 1.5);

  graph::EdgeList e{5000, {{1234, 4999}, {0, 1}}};
  std::stringstream el;
  ASSERT_TRUE(graph::write_edge_list(el, e).ok());
  auto eb = graph::read_edge_list(el);
  ASSERT_TRUE(eb) << eb.error().describe();
  EXPECT_EQ(eb.value().num_vertices, 5000u);
  EXPECT_EQ(eb.value().edges, e.edges);
}

// R-024: Config::get_double used strtod, which follows the C library's
// LC_NUMERIC; applications that call setlocale(LC_ALL, "") under a
// decimal-comma locale could not read "1.5".
TEST(AuditRegression, R024_ConfigDoublesAreLocaleIndependent) {
  const char* const candidates[] = {"de_DE.UTF-8", "de_DE.utf8", "de_DE",
                                    "fr_FR.UTF-8", "fr_FR.utf8", "German_Germany.1252"};
  const std::string previous = std::setlocale(LC_NUMERIC, nullptr);
  bool switched = false;
  for (const char* name : candidates) {
    if (std::setlocale(LC_NUMERIC, name) != nullptr && std::localeconv()->decimal_point[0] == ',') {
      switched = true;
      break;
    }
  }
  if (!switched) {
    std::setlocale(LC_NUMERIC, previous.c_str());
    GTEST_SKIP() << "no decimal-comma C locale installed on this machine";
  }
  auto cfg = Config::parse("x = 1.5\ny = 2.5e3\n");
  const auto x = cfg.value().get_double("x");
  const auto y = cfg.value().get_double("y");
  std::setlocale(LC_NUMERIC, previous.c_str());
  ASSERT_TRUE(x) << x.error().describe();
  EXPECT_EQ(x.value(), 1.5);
  ASSERT_TRUE(y);
  EXPECT_EQ(y.value(), 2500.0);
}

// R-025: Matrix Market headers and entries were parsed with stream
// extraction: negative sizes wrapped to huge unsigned values and trailing
// junk or non-finite numbers were accepted.
TEST(AuditRegression, R025_MatrixMarketIsStrict) {
  const std::string banner = "%%MatrixMarket matrix coordinate real general\n";
  for (const char* body : {"-1 5 3\n", "5 -1 3\n", "2 2 -1\n", "99999999999999999999 1 1\n",
                           "2 2 1\n1x 1 2.0\n", "2 2 1\n1 1 nan\n", "2 2 1\n1 1 inf\n",
                           "2 2 1\n1 1 1e999\n", "2 2 1\n-1 1 2.0\n", "2 2 1\n1 1\n", "2 x 1\n"}) {
    std::istringstream in(banner + body);
    auto r = compute::read_matrix_market(in);
    EXPECT_FALSE(r) << "accepted: " << body;
    if (!r) {
      EXPECT_EQ(r.error().code(), ErrorCode::parse_error) << body;
    }
  }
  std::istringstream good(banner + "2 2 2\n1 1 2.0\n2 2 -3.5e-2\n");
  EXPECT_TRUE(compute::read_matrix_market(good));
}

// R-026: a UTF-8 byte-order mark (added by common Windows editors) became part
// of the first key, so that key was silently unreachable.
TEST(AuditRegression, R026_ConfigIgnoresUtf8Bom) {
  auto cfg = Config::parse("\xEF\xBB\xBFthreads = 4\nname = atlas\r\n[sec]\r\nk = v\r\n");
  ASSERT_TRUE(cfg) << cfg.error().describe();
  EXPECT_EQ(cfg.value().get_int("threads").value(), 4);
  EXPECT_EQ(cfg.value().get_string("name").value(), "atlas");
  EXPECT_EQ(cfg.value().get_string("sec.k").value(), "v");
}

// R-027: the edge-list reader accepted partially numeric ids ("1x") through
// stream extraction; ids must be whole non-negative decimal integers.
TEST(AuditRegression, R027_EdgeListIdsMustBeWholeNumbers) {
  for (const char* line : {"1x 2\n", "1 2x\n", "-1 2\n", "1 -2\n", "1.5 2\n", "0x10 1\n", "1\n",
                           "99999999999999999999 1\n"}) {
    std::istringstream in(line);
    auto r = graph::read_edge_list(in);
    EXPECT_FALSE(r) << "accepted: " << line;
    if (!r) {
      EXPECT_EQ(r.error().code(), ErrorCode::parse_error) << line;
    }
  }
  std::istringstream weighted("0 1 0.5\n1\t2\t7\n  2   3  \n");  // extra columns are ignored
  auto ok = graph::read_edge_list(weighted);
  ASSERT_TRUE(ok) << ok.error().describe();
  EXPECT_EQ(ok.value().edges.size(), 3u);
}

// R-028: parse_double delegated its grammar to std::from_chars, which differs
// between standard libraries: Apple's libc++ accepted hexadecimal floats
// ("0x10"), so the same configuration file parsed on one platform and failed
// on another. The accepted grammar is now checked explicitly.
TEST(AuditRegression, R028_ParseDoubleGrammarIsIdenticalOnEveryPlatform) {
  for (const char* good : {"0", "1", "-1", "+1", ".5", "5.", "-.5", "1e3", "1E+3", "1.5e-3", "-0",
                           "+2.5e-3", "007", "123456789012345678901234567890"}) {
    EXPECT_TRUE(parse_double(good).has_value()) << "rejected: " << good;
  }
  for (const char* bad :
       {"",     " ",     "-",      "+",    ".",     "e5",  "1e",  "1e+",  "--1",      "+-1",
        "1..2", "1.2.3", "1_000",  "0x10", "0X1p3", "0x",  "inf", "-inf", "Infinity", "nan",
        "NaN",  "1e999", "-1e999", " 1",   "1 ",    "1,5", "1f",  "١٢٣",  "1e3.5",    "٣"}) {
    EXPECT_FALSE(parse_double(bad).has_value()) << "accepted: '" << bad << "'";
  }
  EXPECT_EQ(parse_double("1.5").value(), 1.5);
  EXPECT_EQ(parse_double("-2.5e2").value(), -250.0);
  EXPECT_TRUE(std::signbit(parse_double("-0").value()));
  EXPECT_EQ(parse_u64("18446744073709551615").value(), 18446744073709551615ULL);
  EXPECT_FALSE(parse_u64("18446744073709551616"));
  for (const char* bad : {"", "+1", "-1", " 1", "1 ", "0x1", "1.0", "1e3", "١"}) {
    EXPECT_FALSE(parse_u64(bad).has_value()) << "accepted: '" << bad << "'";
  }
  EXPECT_EQ(parse_i64("-9223372036854775808").value(), std::numeric_limits<std::int64_t>::min());
  EXPECT_FALSE(parse_i64("9223372036854775808"));
  EXPECT_FALSE(parse_i64("+-1"));
  EXPECT_FALSE(parse_i64("++1"));
}
