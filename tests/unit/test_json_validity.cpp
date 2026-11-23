// JSON validity of everything Atlas emits, checked with a strict RFC 8259
// validator, plus tests of the validator itself.

#include <cmath>
#include <limits>
#include <sstream>
#include <string>

#include <gtest/gtest.h>

#include "atlas/atlas.hpp"

#include "json_validator.hpp"

using namespace atlas;
using atlas_test::is_valid_json;

TEST(JsonValidator, AcceptsAndRejectsKnownCases) {
  for (const char* good : {"null", "true", "0", "-0", "1.5e-10", "[]", "{}", "[1,2,3]",
                           "{\"a\":[true,null,{}]}", " \n\t[ 1 , 2 ] ", "\"\\u00e9\\n\\\"\"",
                           "\"caf\xC3\xA9\"", "1E+2", "[\"\\ud83d\\ude00\"]"}) {
    std::string err;
    EXPECT_TRUE(is_valid_json(good, &err)) << good << ": " << err;
  }
  for (const char* bad :
       {"",          "[1,]",   "{\"a\":1,}", "{'a':1}",  "01",        "1.",
        ".5",        "+1",     "NaN",        "Infinity", "[1 2]",     "{\"a\" 1}",
        "[\"\\x\"]", "\"\t\"", "\"abc",      "[1]x",     "{1:2}",     "\"\\u00zz\"",
        "[",         "tru",    "1e",         "\"\xFF\"", "\"\xC3(\"", "\"\xED\xA0\x80\""}) {
    EXPECT_FALSE(is_valid_json(bad)) << "accepted: " << bad;
  }
}

TEST(JsonWriter, PrettyAndCompactOutputIsValid) {
  for (const bool pretty : {true, false}) {
    std::ostringstream out;
    JsonWriter w(out, pretty);
    w.begin_object();
    w.field("empty_object", "x");
    w.key("o").begin_object().end_object();
    w.key("a").begin_array().end_array();
    w.key("nested").begin_array();
    for (int i = 0; i < 3; ++i) {
      w.begin_object().field("i", i).field("s", "t").end_object();
    }
    w.end_array();
    w.key("numbers").begin_array();
    for (const double d :
         {0.0, -0.0, 1.0, -1.5, 1e-300, 1e300, 5e-324, std::numeric_limits<double>::max(),
          std::numeric_limits<double>::lowest(), std::numeric_limits<double>::infinity(),
          -std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
      w.value(d);
    }
    w.end_array();
    w.key("ints").begin_array();
    w.value(std::numeric_limits<std::int64_t>::min())
        .value(std::numeric_limits<std::uint64_t>::max());
    w.value(true).value(false).null();
    w.end_array();
    w.end_object();
    ASSERT_TRUE(w.complete());
    std::string err;
    EXPECT_TRUE(is_valid_json(out.str(), &err)) << err << "\n" << out.str();
  }
}

TEST(JsonWriter, AnyByteSequenceInStringsProducesValidJson) {
  // Property: whatever bytes go into a string value or key, the output parses.
  Rng rng(2026);
  for (int iteration = 0; iteration < 500; ++iteration) {
    std::string raw;
    const auto len = rng.uniform_below(40);
    for (std::uint64_t i = 0; i < len; ++i) {
      raw += static_cast<char>(rng.uniform_below(256));
    }
    std::ostringstream out;
    JsonWriter w(out, false);
    w.begin_object().field(raw, raw).end_object();
    std::string err;
    ASSERT_TRUE(is_valid_json(out.str(), &err)) << "iteration " << iteration << ": " << err;
  }
}

TEST(JsonWriter, MisuseIsRejectedNotEmitted) {
  std::ostringstream out;
  JsonWriter w(out);
  EXPECT_THROW(w.end_object(), AtlasError);
  EXPECT_THROW(w.key("k"), AtlasError);  // key outside an object
  w.begin_array();
  EXPECT_THROW(w.key("k"), AtlasError);
  EXPECT_THROW(w.end_object(), AtlasError);
  w.end_array();
  EXPECT_THROW(w.value(1), AtlasError);  // second root value
}

TEST(ProfilerOutput, JsonAndChromeTraceAreValidWithHostileNames) {
  profiling::Profiler p;
  p.set_metadata("quote\"key", "line\nbreak\t\x01 \xFF bad utf8 \xE2\x82\xAC ok");
  for (const char* name : {"plain", "with \"quotes\"", "back\\slash", "new\nline", "\xFF\xFE",
                           "unicode \xE2\x82\xAC", ""}) {
    profiling::ScopedRegion r(&p, name);
  }
  std::ostringstream json, trace;
  p.write_json(json);
  p.write_chrome_trace(trace);
  std::string err;
  EXPECT_TRUE(is_valid_json(json.str(), &err)) << err << "\n" << json.str();
  EXPECT_TRUE(is_valid_json(trace.str(), &err)) << err << "\n" << trace.str();
  // The trace must be loadable by Perfetto/chrome://tracing: required keys present.
  EXPECT_NE(trace.str().find("\"traceEvents\""), std::string::npos);
  EXPECT_NE(trace.str().find("\"ph\":\"X\""), std::string::npos);
}

TEST(ProfilerOutput, EmptyProfilerProducesValidDocuments) {
  profiling::Profiler p;
  std::ostringstream json, trace;
  p.write_json(json);
  p.write_chrome_trace(trace);
  std::string err;
  EXPECT_TRUE(is_valid_json(json.str(), &err)) << err;
  EXPECT_TRUE(is_valid_json(trace.str(), &err)) << err;
}

TEST(StatsReports, RuntimeAllocationAndMemoryJsonAreValid) {
  runtime::ThreadPool pool({.num_threads = 3, .enable_timing = true});
  runtime::parallel_for(pool, 0, 1000, [](std::size_t) {});
  pool.wait_idle();
  memory::TrackingResource tracker;
  {
    std::pmr::vector<int> v(&tracker);
    v.resize(100);
  }
  std::ostringstream out;
  JsonWriter w(out);
  w.begin_object();
  w.key("runtime");
  profiling::write_json(w, pool.stats());
  w.key("allocations");
  profiling::write_json(w, tracker.stats());
  w.key("memory");
  profiling::write_json(w, profiling::process_memory_usage());
  w.end_object();
  std::string err;
  EXPECT_TRUE(is_valid_json(out.str(), &err)) << err << "\n" << out.str();
}

TEST(StatsReports, UtilizationIsNullWithoutTiming) {
  runtime::ThreadPool pool({.num_threads = 2, .enable_timing = false});
  pool.submit([] {}).get();
  std::ostringstream out;
  JsonWriter w(out);
  profiling::write_json(w, pool.stats());
  std::string err;
  ASSERT_TRUE(is_valid_json(out.str(), &err)) << err;
  EXPECT_NE(out.str().find("\"utilization\": null"), std::string::npos);
}
