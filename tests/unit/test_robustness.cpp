// Robustness tests: invalid inputs, parser fuzzing, configuration properties,
// and core-module edge cases (platform, version, logging, RNG, timing).

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <numeric>
#include <set>
#include <sstream>
#include <thread>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "property.hpp"

using namespace atlas;
using atlas_test::property_cases;

namespace {
constexpr std::size_t huge = std::numeric_limits<std::size_t>::max();

template <class F>
void expect_code(F&& f, ErrorCode code, const char* what) {
  try {
    f();
    ADD_FAILURE() << what << ": no exception";
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), code) << what << ": " << e.what();
  } catch (const std::exception& e) {
    ADD_FAILURE() << what << ": unexpected exception type: " << e.what();
  }
}
}  // namespace

// ------------------------------------------------------- invalid arguments

TEST(InvalidInput, VectorAndMatrixShapeMismatchesReportDimensionMismatch) {
  using namespace compute;
  Vector a(3), b(4);
  Matrix m(2, 3);
  const auto dm = ErrorCode::dimension_mismatch;
  expect_code([&] { (void)dot(seq, a, b); }, dm, "dot");
  expect_code([&] { axpy(seq, 1.0, a, b); }, dm, "axpy");
  expect_code([&] { xpby(seq, a, 1.0, b); }, dm, "xpby");
  expect_code([&] { copy(seq, a, b); }, dm, "copy");
  expect_code([&] { gemv(seq, m, b, a); }, dm, "gemv x");
  expect_code(
      [&] {
        Vector y(3);
        gemv(seq, m, a, y);
      },
      dm, "gemv y");
  expect_code(
      [&] {
        Matrix c(2, 2);
        gemm(seq, m, m, c);
      },
      dm, "gemm inner");
  expect_code([&] { (void)max_abs_diff(m, Matrix(3, 2)); }, dm, "max_abs_diff");
  expect_code([&] { (void)m.at(2, 0); }, ErrorCode::out_of_range, "Matrix::at row");
  expect_code([&] { (void)m.at(0, 3); }, ErrorCode::out_of_range, "Matrix::at col");
  const CsrMatrix csr = poisson_1d(3);
  Vector x3(3), y2(2);
  expect_code([&] { spmv(seq, csr, x3, y2); }, dm, "spmv y");
  expect_code([&] { spmv(seq, csr, y2, x3); }, dm, "spmv x");
  expect_code([&] { spmv(CscMatrix::from_csr(csr), y2, x3); }, dm, "spmv csc");
  JacobiPreconditioner jac(csr);
  expect_code([&] { jac.apply(seq, y2, x3); }, dm, "jacobi apply");
  expect_code([&] { JacobiPreconditioner(CsrMatrix::from_coo(CooMatrix(2, 3))); },
              ErrorCode::invalid_argument, "jacobi non-square");
  EXPECT_DOUBLE_EQ(norm2(seq, Vector{}), 0.0);
  EXPECT_DOUBLE_EQ(sum(seq, Vector{}), 0.0);
  EXPECT_DOUBLE_EQ(norm_inf(seq, Vector{}), 0.0);
}

TEST(InvalidInput, SolverOptionsAreValidated) {
  using namespace compute;
  const CsrMatrix a = poisson_1d(5);
  Vector b(5, 1.0), x(5, 0.0);
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const auto bad = ErrorCode::invalid_argument;
  expect_code([&] { conjugate_gradient(seq, CsrOperator(a), b, x, {.relative_tolerance = nan}); },
              bad, "nan rtol");
  expect_code([&] { conjugate_gradient(seq, CsrOperator(a), b, x, {.absolute_tolerance = -1.0}); },
              bad, "negative atol");
  expect_code([&] { gmres(seq, CsrOperator(a), b, x, {.restart = 0}); }, bad, "restart 0");
  // max_iterations = 0 is legal: the report says not converged and x is untouched.
  const auto r = conjugate_gradient(seq, CsrOperator(a), b, x, {.max_iterations = 0});
  EXPECT_EQ(r.status, SolverStatus::max_iterations_reached);
  EXPECT_EQ(r.iterations, 0u);
  EXPECT_EQ(x, Vector(5, 0.0));
}

TEST(InvalidInput, RuntimeMisuseIsRejected) {
  runtime::ThreadPool pool({.num_threads = 2});
  expect_code([&] { pool.post(runtime::Task{}); }, ErrorCode::invalid_argument, "empty task");
  runtime::TaskGraph g;
  expect_code([&] { g.add_task(nullptr); }, ErrorCode::invalid_argument, "null fn");
  const auto a = g.add_task([] {});
  expect_code([&] { g.add_dependency(a, 5); }, ErrorCode::invalid_argument, "bad id");
  expect_code([&] { (void)g.name(9); }, ErrorCode::invalid_argument, "name id");
  expect_code([&] { (void)g.successors(9); }, ErrorCode::invalid_argument, "successors id");
  std::vector<int> in(3);
  std::vector<int> out(2);
  expect_code(
      [&] {
        runtime::parallel_transform<int, int>(runtime::seq, in, out, [](int v) { return v; });
      },
      ErrorCode::dimension_mismatch, "transform sizes");
  // Empty ranges are fine, reversed ranges are treated as empty.
  runtime::parallel_for(pool, 5, 5, [](std::size_t) { FAIL(); });
  runtime::parallel_for(pool, 9, 3, [](std::size_t) { FAIL(); });
  EXPECT_EQ(runtime::parallel_reduce(
                runtime::ExecutionPolicy(pool), 7, 7, 11,
                [](std::size_t, std::size_t, int acc) { return acc; }, std::plus<>{}),
            11);
}

TEST(InvalidInput, FileErrorsAreReportedNotThrown) {
  const std::filesystem::path missing = "definitely/not/a/real/dir/file.txt";
  EXPECT_EQ(Config::load_file(missing).error().code(), ErrorCode::io_error);
  EXPECT_EQ(compute::read_matrix_market(missing).error().code(), ErrorCode::io_error);
  EXPECT_EQ(graph::read_edge_list(missing).error().code(), ErrorCode::io_error);
  EXPECT_EQ(compute::write_matrix_market(missing, compute::CooMatrix(1, 1)).error().code(),
            ErrorCode::io_error);
  EXPECT_EQ(graph::write_edge_list(missing, graph::EdgeList{}).error().code(), ErrorCode::io_error);
  // A directory is not a readable file; whatever the platform does, no throw and no success.
  const auto dir = std::filesystem::temp_directory_path();
  EXPECT_FALSE(Config::load_file(dir).has_value() &&
               !Config::load_file(dir).value().entries().empty());
  EXPECT_FALSE(compute::read_matrix_market(dir));
}

TEST(InvalidInput, ConfigTypedGettersValidate) {
  auto cfg = Config::parse(
      "i = 12\nneg = -7\nplus = +3\nhex = 0x10\nbig = 99999999999999999999\n"
      "d = 1e3\nbadd = 1e999\nname = abc\nempty =\nb1 = YES\nb2 = off\nb3 = maybe\n");
  ASSERT_TRUE(cfg);
  const Config& c = cfg.value();
  EXPECT_EQ(c.get_int("i").value(), 12);
  EXPECT_EQ(c.get_int("neg").value(), -7);
  EXPECT_EQ(c.get_int("plus").value(), 3);
  for (const char* k : {"hex", "big", "d", "name", "empty", "missing"}) {
    EXPECT_FALSE(c.get_int(k)) << k;
  }
  EXPECT_EQ(c.get_double("d").value(), 1000.0);
  EXPECT_EQ(c.get_double("i").value(), 12.0);
  for (const char* k : {"badd", "name", "empty", "hex"}) {
    EXPECT_FALSE(c.get_double(k)) << k;
  }
  EXPECT_TRUE(c.get_bool("b1").value());
  EXPECT_FALSE(c.get_bool("b2").value());
  EXPECT_FALSE(c.get_bool("b3"));
  EXPECT_EQ(c.get_string_or("name", "x"), "abc");
  EXPECT_EQ(c.get_string_or("nope", "x"), "x");
  EXPECT_TRUE(c.get_list("empty").empty());
  EXPECT_EQ(c.get_int_or("name", 5), 5);  // unparsable -> fallback
}

// ----------------------------------------------------------- config property

TEST(PropertyConfig, RandomFilesParseToTheExpectedEntries) {
  ATLAS_PROPERTY(seed, property_cases()) {
    Rng rng(seed);
    const auto word = [&](std::size_t min_len) {
      static const char alphabet[] = "abcXYZ019_.-/:@!$%^&*()[]{}<>?|~`\"'\\ ";
      std::string w;
      const std::size_t len = min_len + rng.uniform_below(8);
      for (std::size_t i = 0; i < len; ++i)
        w += alphabet[rng.uniform_below(sizeof(alphabet) - 1)];
      // keys/values are compared trimmed; also avoid characters with special meaning
      while (!w.empty() && w.front() == ' ')
        w.erase(w.begin());
      while (!w.empty() && w.back() == ' ')
        w.pop_back();
      for (char& c : w) {
        if (c == '#' || c == ';' || c == '=' || c == '[' || c == ']')
          c = '_';
      }
      return w.empty() ? std::string("k") : w;
    };
    const std::string eol = rng.uniform_below(2) == 0 ? "\n" : "\r\n";
    std::string text;
    std::map<std::string, std::string> expected;
    std::string section;
    for (int line = 0; line < 12; ++line) {
      switch (rng.uniform_below(5)) {
        case 0:
          text += "# a comment with = and [brackets]" + eol;
          break;
        case 1:
          text += "   " + eol;
          break;
        case 2:  // a section header applies to all keys that follow it
          section = word(1);
          text += "[" + section + "]  " + eol;
          break;
        default: {
          const std::string k = word(1), v = word(0);
          const std::string pad_l(rng.uniform_below(3), ' '), pad_r(rng.uniform_below(3), '\t');
          text += pad_l + k + pad_r + " = " + pad_l + v + pad_r + eol;
          expected[section.empty() ? k : section + "." + k] = v;
        }
      }
    }
    auto cfg = Config::parse(text);
    ASSERT_TRUE(cfg) << cfg.error().describe() << "\n" << text;
    EXPECT_EQ(cfg.value().size(), expected.size());
    for (const auto& [k, v] : expected) {
      const auto got = cfg.value().get_string(k);
      ASSERT_TRUE(got.has_value()) << "missing key '" << k << "'\n" << text;
      EXPECT_EQ(*got, v) << "key '" << k << "'";
    }
  }
}

TEST(PropertyConfig, MalformedLinesAreReportedWithTheirLineNumber) {
  for (const char* bad : {"novalue", "= nokey", "[unterminated", "[]", "a = 1\n  just text\n"}) {
    auto r = Config::parse(bad);
    ASSERT_FALSE(r) << bad;
    EXPECT_EQ(r.error().code(), ErrorCode::parse_error);
    EXPECT_NE(r.error().message().find("line"), std::string::npos) << r.error().message();
  }
  EXPECT_TRUE(Config::parse("").has_value());
  EXPECT_TRUE(Config::parse("\n\n# only comments\n; and more\n").has_value());
}

// ---------------------------------------------------------------- fuzz-lite

namespace {
std::string mutate(Rng& rng, std::string text) {
  const std::uint64_t edits = 1 + rng.uniform_below(4);
  for (std::uint64_t e = 0; e < edits; ++e) {
    if (text.empty()) {
      text.push_back(static_cast<char>(rng.uniform_below(256)));
      continue;
    }
    const std::size_t pos = rng.uniform_below(text.size());
    switch (rng.uniform_below(6)) {
      case 0:
        text.erase(pos, 1 + rng.uniform_below(5));
        break;
      case 1:
        text[pos] = static_cast<char>(rng.uniform_below(256));
        break;
      case 2:
        text.insert(pos, 1, static_cast<char>(rng.uniform_below(256)));
        break;
      case 3:
        text.resize(pos);  // truncate
        break;
      case 4: {  // duplicate a slice
        const std::size_t len = std::min<std::size_t>(rng.uniform_below(20), text.size() - pos);
        text.insert(pos, text.substr(pos, len));
        break;
      }
      default: {  // replace a digit by an extreme number
        const char* extremes[] = {"-1",  "0", "99999999999999999999", "4294967295", "1e999",
                                  "nan", "-0"};
        text.insert(pos, extremes[rng.uniform_below(7)]);
      }
    }
  }
  return text;
}
}  // namespace

TEST(Fuzz, MatrixMarketReaderNeverThrowsOrReturnsInconsistentMatrices) {
  compute::CooMatrix base(20, 20);
  Rng seed_rng(5);
  for (int i = 0; i < 30; ++i)
    base.add(seed_rng.uniform_below(20), seed_rng.uniform_below(20), 0.5 * i);
  std::stringstream valid;
  ASSERT_TRUE(compute::write_matrix_market(valid, base).ok());
  const std::string valid_text = valid.str();
  ATLAS_PROPERTY(seed, property_cases(400)) {
    Rng rng(seed);
    const std::string text =
        rng.uniform_below(4) == 0
            ? mutate(rng, "%%MatrixMarket matrix coordinate real symmetric\n3 3 2\n1 1 1\n2 1 2\n")
            : mutate(rng, valid_text);
    std::istringstream in(text);
    Result<compute::CooMatrix> r = Error{};
    ASSERT_NO_THROW(r = compute::read_matrix_market(in)) << text;
    if (r) {
      const auto& m = r.value();
      for (const auto& t : m.entries()) {
        ASSERT_LT(t.row, m.rows());
        ASSERT_LT(t.col, m.cols());
        ASSERT_TRUE(std::isfinite(t.value));
      }
      if (m.rows() <= 10000 && m.cols() <= 10000) {
        ASSERT_NO_THROW((void)compute::CsrMatrix::from_coo(m));
      }
    } else {
      EXPECT_TRUE(r.error().code() == ErrorCode::parse_error ||
                  r.error().code() == ErrorCode::unsupported)
          << to_string(r.error().code());
    }
  }
}

TEST(Fuzz, EdgeListReaderNeverThrowsOrReturnsOutOfRangeIds) {
  const std::string valid_text = "# vertices: 12\n0 1\n1 2 0.5\n2 3\n10 11\n% comment\n\n5\t6\n";
  ATLAS_PROPERTY(seed, property_cases(400)) {
    Rng rng(seed);
    const std::string text = mutate(rng, valid_text);
    std::istringstream in(text);
    Result<graph::EdgeList> r = Error{};
    ASSERT_NO_THROW(r = graph::read_edge_list(in)) << text;
    if (r) {
      const auto& e = r.value();
      ASSERT_LT(e.num_vertices, graph::invalid_vertex);
      for (const auto& [u, v] : e.edges) {
        ASSERT_LT(u, e.num_vertices);
        ASSERT_LT(v, e.num_vertices);
      }
      if (e.num_vertices < 2'000'000) {
        ASSERT_NO_THROW((void)graph::CsrGraph::from_edge_list(e));
      }
    } else {
      EXPECT_EQ(r.error().code(), ErrorCode::parse_error);
    }
  }
}

TEST(Fuzz, ConfigParserNeverThrows) {
  const std::string valid_text =
      "# c\nthreads = 1,2,4\n[runtime]\nscheduler = work_stealing\nx = 1.5\n";
  ATLAS_PROPERTY(seed, property_cases(400)) {
    Rng rng(seed);
    std::string text;
    if (rng.uniform_below(3) == 0) {
      const std::uint64_t len = rng.uniform_below(120);
      for (std::uint64_t i = 0; i < len; ++i)
        text.push_back(static_cast<char>(rng.uniform_below(256)));
    } else {
      text = mutate(rng, valid_text);
    }
    Result<Config> r = Error{};
    ASSERT_NO_THROW(r = Config::parse(text));
    if (r) {
      for (const auto& [k, v] : r.value().entries()) {
        ASSERT_NO_THROW((void)r.value().get_int(k));
        ASSERT_NO_THROW((void)r.value().get_double(k));
        ASSERT_NO_THROW((void)r.value().get_bool(k));
        ASSERT_NO_THROW((void)r.value().get_list(k));
      }
    } else {
      EXPECT_EQ(r.error().code(), ErrorCode::parse_error);
    }
  }
}

// ------------------------------------------------------------ core module

TEST(CoreEdge, ErrorCodeNamesAreUniqueAndComplete) {
  std::set<std::string> names;
  for (int c = static_cast<int>(ErrorCode::ok); c <= static_cast<int>(ErrorCode::internal); ++c) {
    const std::string name(to_string(static_cast<ErrorCode>(c)));
    EXPECT_NE(name, "unknown") << c;
    EXPECT_TRUE(names.insert(name).second) << "duplicate name " << name;
  }
  EXPECT_EQ(to_string(static_cast<ErrorCode>(9999)), "unknown");
}

TEST(CoreEdge, ResultAndStatusSemantics) {
  Result<std::string> ok = std::string("value");
  EXPECT_EQ(std::move(ok).value(), "value");
  Result<std::string> bad = Error{ErrorCode::io_error, "disk"};
  EXPECT_EQ(bad.value_or("fallback"), "fallback");
  EXPECT_EQ(bad.error().code(), ErrorCode::io_error);
  EXPECT_EQ(bad.status().error().message(), "disk");
  EXPECT_TRUE(Status::success().ok());
  EXPECT_TRUE(Result<int>(3).status().ok());
  try {
    (void)bad.value();
    FAIL();
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::io_error);
    EXPECT_NE(std::string(e.what()).find("disk"), std::string::npos);
  }
}

TEST(CoreEdge, CheckedArithmeticHelpers) {
  std::size_t out = 0;
  EXPECT_TRUE(checked_mul(0, huge, out));
  EXPECT_EQ(out, 0u);
  EXPECT_TRUE(checked_mul(huge, 1, out));
  EXPECT_EQ(out, huge);
  EXPECT_FALSE(checked_mul(huge, 2, out));
  EXPECT_FALSE(checked_mul(std::size_t{1} << 40, std::size_t{1} << 40, out));
  EXPECT_TRUE(checked_add(huge - 1, 1, out));
  EXPECT_FALSE(checked_add(huge, 1, out));
  EXPECT_TRUE(checked_align_up(65, 64, out));
  EXPECT_EQ(out, 128u);
  EXPECT_FALSE(checked_align_up(huge - 3, 64, out));
  EXPECT_TRUE(is_power_of_two(1));
  EXPECT_FALSE(is_power_of_two(0));
  EXPECT_FALSE(is_power_of_two(6));
  EXPECT_EQ(ceil_div(huge, huge), 1u);
  EXPECT_EQ(ceil_div(huge, 1), huge);
#ifdef __SIZEOF_INT128__
  __extension__ using u128 = unsigned __int128;  // GCC/Clang only; -Wpedantic-clean
  Rng rng(11);
  for (int i = 0; i < 2000; ++i) {
    const std::size_t d = 1 + rng.uniform_below(1000), n = rng.next();
    const std::size_t t = rng.uniform_below(d + 1);
    EXPECT_EQ(scaled_floor(n, t, d), static_cast<std::size_t>(static_cast<u128>(n) * t / d));
  }
#endif
}

TEST(CoreEdge, RngStatisticalSanityAndReproducibility) {
  Rng a(0), b(0), c(1);
  EXPECT_EQ(a.next(), b.next());  // seed 0 is valid and reproducible
  EXPECT_NE(a.next(), c.next());
  Rng r(77);
  std::vector<int> buckets(7, 0);
  double mean = 0.0;
  constexpr int n = 70000;
  for (int i = 0; i < n; ++i) {
    ++buckets[r.uniform_below(7)];
    mean += r.uniform_double();
  }
  for (const int count : buckets)
    EXPECT_NEAR(count, n / 7, 0.05 * n / 7);
  EXPECT_NEAR(mean / n, 0.5, 0.01);
  for (int i = 0; i < 1000; ++i) {
    const double u = r.uniform_double();
    ASSERT_GE(u, 0.0);
    ASSERT_LT(u, 1.0);
  }
  EXPECT_EQ(r.uniform_below(1), 0u);
  // The generator works with standard algorithms.
  std::vector<int> v(20);
  std::iota(v.begin(), v.end(), 0);
  Rng shuffler(3);
  std::shuffle(v.begin(), v.end(), shuffler);
  std::sort(v.begin(), v.end());
  for (int i = 0; i < 20; ++i)
    EXPECT_EQ(v[static_cast<std::size_t>(i)], i);
}

TEST(CoreEdge, StopwatchIsMonotonicAndMeasuresSleeps) {
  Stopwatch sw;
  std::int64_t last = 0;
  for (int i = 0; i < 1000; ++i) {
    const std::int64_t now = sw.elapsed_ns();
    ASSERT_GE(now, last);
    last = now;
  }
  Stopwatch timer;
  std::this_thread::sleep_for(std::chrono::milliseconds(30));
  // Lower bound only: upper bounds are flaky on loaded CI machines.
  EXPECT_GE(timer.elapsed_seconds(), 0.025);
  timer.restart();
  EXPECT_LT(timer.elapsed_seconds(), 5.0);
}

TEST(CoreEdge, PlatformReportIsInternallyConsistent) {
  const PlatformInfo p = platform_info();
  EXPECT_EQ(p.logical_cores, std::thread::hardware_concurrency());
  EXPECT_FALSE(p.compiler.empty());
  EXPECT_FALSE(p.cpu_model.empty());
  EXPECT_TRUE(p.os == "windows" || p.os == "linux" || p.os == "macos") << p.os;
  EXPECT_TRUE(p.arch == "x86_64" || p.arch == "arm64") << p.arch;
  EXPECT_GT(p.total_memory_bytes, 0u);
  EXPECT_TRUE(p.cache_line_bytes == 0 || p.cache_line_bytes == 32 || p.cache_line_bytes == 64 ||
              p.cache_line_bytes == 128 || p.cache_line_bytes == 256)
      << p.cache_line_bytes;
  const std::set<std::string> f(p.cpu_features.begin(), p.cpu_features.end());
  EXPECT_EQ(f.size(), p.cpu_features.size()) << "duplicate feature names";
  if (p.arch == "x86_64") {
    EXPECT_TRUE(f.count("sse2")) << "SSE2 is part of the x86-64 baseline";
    // Implications that must hold for any real CPU and OS configuration.
    if (f.count("avx2")) {
      EXPECT_TRUE(f.count("avx"));
    }
    if (f.count("fma")) {
      EXPECT_TRUE(f.count("avx"));
    }
    if (f.count("avx512f")) {
      EXPECT_TRUE(f.count("avx2"));
    }
    if (f.count("sse4.2")) {
      EXPECT_TRUE(f.count("sse4.1"));
    }
  }
}

TEST(CoreEdge, VersionInformationIsConsistent) {
  const std::string expected = std::to_string(ATLAS_VERSION_MAJOR) + "." +
                               std::to_string(ATLAS_VERSION_MINOR) + "." +
                               std::to_string(ATLAS_VERSION_PATCH);
  EXPECT_EQ(std::string(ATLAS_VERSION_STRING), expected);
  EXPECT_EQ(version_string(), expected);
  EXPECT_EQ(header_version.major, ATLAS_VERSION_MAJOR);
  const BuildInfo b = build_info();
  EXPECT_EQ(b.version, expected);
  EXPECT_FALSE(b.git_commit.empty());
  EXPECT_FALSE(b.build_type.empty());
  EXPECT_FALSE(b.compiler.empty());
  EXPECT_GE(b.cxx_standard, 202002L);
}

TEST(CoreEdge, LoggerLinesAreNeverInterleavedAndLevelsFilter) {
  std::ostringstream out;
  Logger logger(std::make_shared<StreamSink>(out), LogLevel::info);
  std::vector<std::thread> threads;
  for (int t = 0; t < 6; ++t) {
    threads.emplace_back([&logger, t] {
      for (int i = 0; i < 500; ++i) {
        logger.logf(LogLevel::info, "thread-", t, "-message-", i, "-end");
        logger.logf(LogLevel::debug, "filtered-out");
      }
    });
  }
  for (auto& th : threads)
    th.join();
  std::istringstream lines(out.str());
  std::string line;
  std::size_t count = 0;
  while (std::getline(lines, line)) {
    ++count;
    ASSERT_EQ(line.rfind("[atlas:info] thread-", 0), 0u) << line;
    ASSERT_EQ(line.substr(line.size() - 4), "-end") << "interleaved line: " << line;
  }
  EXPECT_EQ(count, 3000u);
  logger.set_level(LogLevel::off);
  logger.logf(LogLevel::error, "nothing");
  EXPECT_EQ(out.str().find("nothing"), std::string::npos);
  logger.set_sink(nullptr);  // must not crash
  logger.set_level(LogLevel::trace);
  logger.logf(LogLevel::error, "dropped");
  EXPECT_EQ(parse_log_level("TRACE", LogLevel::warn), LogLevel::warn);  // names are lower case
  EXPECT_EQ(parse_log_level("off", LogLevel::warn), LogLevel::off);
}
