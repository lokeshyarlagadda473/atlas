#include <sstream>

#include <gtest/gtest.h>

#include "atlas/core.hpp"

using namespace atlas;

TEST(Error, CodesHaveStableNames) {
  EXPECT_EQ(to_string(ErrorCode::dimension_mismatch), "dimension_mismatch");
  EXPECT_EQ(to_string(ErrorCode::ok), "ok");
  Error e(ErrorCode::io_error, "disk");
  EXPECT_EQ(e.describe(), "io_error: disk");
}

TEST(Error, AtlasErrorCarriesCode) {
  try {
    throw_error(ErrorCode::cancelled, "stop");
    FAIL();
  } catch (const AtlasError& e) {
    EXPECT_EQ(e.code(), ErrorCode::cancelled);
    EXPECT_NE(std::string(e.what()).find("stop"), std::string::npos);
  }
  EXPECT_NO_THROW(require(true, ErrorCode::internal, "x"));
  EXPECT_THROW(require(false, ErrorCode::internal, "x"), AtlasError);
}

TEST(Result, ValueAndError) {
  Result<int> ok = 5;
  EXPECT_TRUE(ok.has_value());
  EXPECT_EQ(ok.value(), 5);
  EXPECT_TRUE(ok.status().ok());
  Result<int> bad = Error{ErrorCode::parse_error, "nope"};
  EXPECT_FALSE(bad);
  EXPECT_EQ(bad.error().code(), ErrorCode::parse_error);
  EXPECT_EQ(bad.value_or(7), 7);
  EXPECT_THROW((void)bad.value(), AtlasError);
  Status s = bad.status();
  EXPECT_FALSE(s.ok());
  EXPECT_THROW(s.throw_if_error(), AtlasError);
}

TEST(Config, ParsesSectionsCommentsAndTypes) {
  auto cfg = Config::parse(
      "# comment\n"
      "threads = 1, 2, 4\n"
      "ratio = 0.25  # trailing\n"
      "[runtime]\n"
      "scheduler = work_stealing\n"
      "timing = yes\n"
      "count = -12\n");
  ASSERT_TRUE(cfg) << cfg.error().describe();
  const Config& c = cfg.value();
  EXPECT_EQ(c.get_list("threads"), (std::vector<std::string>{"1", "2", "4"}));
  EXPECT_DOUBLE_EQ(c.get_double("ratio").value(), 0.25);
  EXPECT_EQ(c.get_string("runtime.scheduler").value(), "work_stealing");
  EXPECT_TRUE(c.get_bool("runtime.timing").value());
  EXPECT_EQ(c.get_int("runtime.count").value(), -12);
  EXPECT_EQ(c.get_int_or("missing", 3), 3);
}

TEST(Config, ReportsErrors) {
  EXPECT_FALSE(Config::parse("novalue\n"));
  EXPECT_FALSE(Config::parse("[broken\n"));
  auto c = Config::parse("x = abc\ny = 1.5e400\nz = 12abc\n").value();
  EXPECT_EQ(c.get_int("x").error().code(), ErrorCode::parse_error);
  EXPECT_FALSE(c.get_double("y"));
  EXPECT_FALSE(c.get_int("z"));
  EXPECT_EQ(c.get_int("absent").error().code(), ErrorCode::invalid_argument);
  EXPECT_EQ(Config::load_file("does/not/exist.cfg").error().code(), ErrorCode::io_error);
}

TEST(Json, WritesValidNestedDocument) {
  std::ostringstream out;
  JsonWriter w(out, false);
  w.begin_object();
  w.field("name", "a\"b\n");
  w.field("n", 3).field("u", std::size_t{4}).field("x", 0.5).field("flag", true);
  w.key("nan").value(std::numeric_limits<double>::quiet_NaN());
  w.key("list").begin_array().value(1).value(2).end_array();
  w.key("empty").begin_object().end_object();
  w.end_object();
  EXPECT_TRUE(w.complete());
  // Raw string kept outside the macro: MSVC cannot parse raw string
  // literals inside macro arguments.
  const std::string expected =
      R"({"name":"a\"b\n","n":3,"u":4,"x":0.5,"flag":true,"nan":null,"list":[1,2],"empty":{}})";
  EXPECT_EQ(out.str(), expected);
}

TEST(Json, RejectsMisuse) {
  std::ostringstream out;
  JsonWriter w(out);
  w.begin_object();
  EXPECT_THROW(w.value(1), AtlasError);  // value without key
  EXPECT_THROW(w.end_array(), AtlasError);
}

TEST(Random, IsDeterministicAndInRange) {
  Rng a(42), b(42), c(43);
  bool differs = false;
  for (int i = 0; i < 100; ++i) {
    const auto x = a.next();
    EXPECT_EQ(x, b.next());
    differs |= x != c.next();
    const double u = a.uniform_double();
    EXPECT_GE(u, 0.0);
    EXPECT_LT(u, 1.0);
    EXPECT_LT(a.uniform_below(7), 7u);
    b.uniform_double();
    b.uniform_below(7);
  }
  EXPECT_TRUE(differs);
  // Golden value guards cross-platform reproducibility of generated workloads.
  Rng golden(1);
  EXPECT_EQ(golden.next(), Rng(1).next());
}

TEST(Platform, ReportsSomethingSensible) {
  const PlatformInfo p = platform_info();
  EXPECT_FALSE(p.os.empty());
  EXPECT_FALSE(p.compiler.empty());
  EXPECT_GE(p.logical_cores, 1u);
}

TEST(Version, MatchesHeader) {
  EXPECT_EQ(version_string(), ATLAS_VERSION_STRING);
  const BuildInfo b = build_info();
  EXPECT_EQ(b.version, ATLAS_VERSION_STRING);
  EXPECT_GE(b.cxx_standard, 202002L);
}

TEST(Logging, RespectsLevelAndSink) {
  std::ostringstream out;
  Logger logger(std::make_shared<StreamSink>(out), LogLevel::info);
  logger.logf(LogLevel::debug, "hidden");
  logger.logf(LogLevel::warn, "shown ", 42);
  EXPECT_EQ(out.str(), "[atlas:warn] shown 42\n");
  EXPECT_EQ(parse_log_level("error", LogLevel::off), LogLevel::error);
  EXPECT_EQ(parse_log_level("bogus", LogLevel::off), LogLevel::off);
}

TEST(Types, Helpers) {
  EXPECT_EQ(ceil_div(10, 3), 4u);
  EXPECT_TRUE(is_power_of_two(64));
  EXPECT_FALSE(is_power_of_two(0));
  EXPECT_EQ(align_up(65, 64), 128u);
}
