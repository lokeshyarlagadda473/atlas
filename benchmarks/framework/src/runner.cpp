#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <numeric>
#include <sstream>
#include <thread>

#include "atlas/core/error.hpp"
#include "atlas/core/json.hpp"
#include "atlas/core/platform.hpp"
#include "atlas/core/version.hpp"
#include "atlasbench/benchmark.hpp"
#include "atlasbench/build_config.hpp"

namespace atlasbench {

using atlas::runtime::SchedulerKind;

std::string Instance::param(const std::string& key, const std::string& fallback) const {
  const auto it = params.find(key);
  return it == params.end() ? fallback : it->second;
}

atlas::runtime::ExecutionPolicy Instance::policy() const {
  if (pool == nullptr) {
    return {};
  }
  atlas::runtime::ParallelOptions opt;
  const std::string schedule = param("schedule", "static");
  if (schedule == "dynamic") {
    opt.schedule = atlas::runtime::Schedule::dynamic;
  } else if (schedule == "guided") {
    opt.schedule = atlas::runtime::Schedule::guided;
  } else if (schedule == "recursive") {
    opt.schedule = atlas::runtime::Schedule::recursive;
  } else {
    opt.schedule = atlas::runtime::Schedule::static_block;
  }
  const std::string grain = param("grain", "0");
  opt.grain = grain == "auto" ? 0 : static_cast<std::size_t>(std::stoull(grain));
  return atlas::runtime::ExecutionPolicy(*pool, opt);
}

namespace {
std::map<std::string, std::string>& metadata_store() {
  static std::map<std::string, std::string> store;
  return store;
}
std::vector<Unavailable>& unavailable_store() {
  static std::vector<Unavailable> store;
  return store;
}
}  // namespace

void set_metadata(const std::string& key, const std::string& value) {
  metadata_store().insert_or_assign(key, value);
}
const std::map<std::string, std::string>& metadata() {
  return metadata_store();
}
void report_unavailable(const std::string& what, const std::string& reason) {
  unavailable_store().push_back({what, reason});
}
const std::vector<Unavailable>& unavailable() {
  return unavailable_store();
}

void Registry::add(Spec spec) {
  atlas::require(static_cast<bool>(spec.make), atlas::ErrorCode::invalid_argument,
                 "benchmark '" + spec.name + "' has no factory");
  atlas::require(!spec.sizes.empty(), atlas::ErrorCode::invalid_argument,
                 "benchmark '" + spec.name + "' has no sizes");
  specs_.push_back(std::move(spec));
}

void register_all(Registry& registry) {
  register_runtime_benchmarks(registry);
  register_memory_benchmarks(registry);
  register_numerical_benchmarks(registry);
  register_graph_benchmarks(registry);
}

Statistics summarize(std::vector<double> samples) {
  Statistics s;
  s.count = samples.size();
  if (samples.empty()) {
    return s;
  }
  std::sort(samples.begin(), samples.end());
  auto percentile = [&](double p) {
    const double pos = p * static_cast<double>(samples.size() - 1);
    const auto lo = static_cast<std::size_t>(std::floor(pos));
    const std::size_t hi = std::min(lo + 1, samples.size() - 1);
    const double frac = pos - static_cast<double>(lo);
    return samples[lo] + (samples[hi] - samples[lo]) * frac;
  };
  s.min = samples.front();
  s.max = samples.back();
  s.mean =
      std::accumulate(samples.begin(), samples.end(), 0.0) / static_cast<double>(samples.size());
  if (samples.size() > 1) {
    double ss = 0.0;
    for (const double x : samples)
      ss += (x - s.mean) * (x - s.mean);
    s.stddev = std::sqrt(ss / static_cast<double>(samples.size() - 1));
  }
  s.median = percentile(0.5);
  s.p10 = percentile(0.10);
  s.p90 = percentile(0.90);
  s.p95 = percentile(0.95);
  s.cv = s.mean > 0 ? s.stddev / s.mean : 0.0;
  return s;
}

namespace {

std::vector<std::string> split_list(const std::string& text) {
  std::vector<std::string> out;
  std::stringstream ss(text);
  std::string item;
  while (std::getline(ss, item, ',')) {
    item.erase(0, item.find_first_not_of(" \t"));
    item.erase(item.find_last_not_of(" \t") + 1);
    if (!item.empty())
      out.push_back(item);
  }
  return out;
}

SchedulerKind parse_scheduler(const std::string& s) {
  if (s == "central" || s == "central_queue")
    return SchedulerKind::central_queue;
  if (s == "ws" || s == "work_stealing")
    return SchedulerKind::work_stealing;
  atlas::throw_error(atlas::ErrorCode::invalid_argument, "unknown scheduler '" + s + "'");
}

std::vector<std::size_t> default_threads() {
  const std::size_t hw = std::max(1U, std::thread::hardware_concurrency());
  std::vector<std::size_t> t;
  for (std::size_t k = 1; k < hw; k *= 2)
    t.push_back(k);
  t.push_back(hw);
  return t;
}

std::string params_string(const Params& p) {
  std::string out;
  for (const auto& [k, v] : p) {
    if (!out.empty())
      out += ';';
    out += k + "=" + v;
  }
  return out;
}

std::string utc_timestamp() {
  const std::time_t now = std::time(nullptr);
  std::tm tm{};
#if defined(_WIN32)
  gmtime_s(&tm, &now);
#else
  gmtime_r(&now, &tm);
#endif
  std::ostringstream out;
  out << std::put_time(&tm, "%Y-%m-%dT%H:%M:%SZ");
  return out.str();
}

std::string csv_escape(const std::string& s) {
  if (s.find_first_of(",\"\n") == std::string::npos)
    return s;
  std::string out = "\"";
  for (const char c : s) {
    if (c == '"')
      out += '"';
    out += c;
  }
  return out + "\"";
}

}  // namespace

void Settings::apply(const atlas::Config& config) {
  filter = config.get_string_or("filter", filter);
  if (auto v = config.get_string("sizes"))
    sizes = split_list(*v);
  if (auto v = config.get_string("threads")) {
    threads.clear();
    for (const auto& t : split_list(*v))
      threads.push_back(static_cast<std::size_t>(std::stoull(t)));
  }
  if (auto v = config.get_string("schedulers")) {
    schedulers.clear();
    for (const auto& s : split_list(*v))
      schedulers.push_back(parse_scheduler(s));
  }
  warmup = static_cast<std::size_t>(config.get_int_or("warmup", static_cast<std::int64_t>(warmup)));
  repetitions = static_cast<std::size_t>(
      config.get_int_or("repetitions", static_cast<std::int64_t>(repetitions)));
  output_dir = config.get_string_or("output_dir", output_dir);
  label = config.get_string_or("label", label);
}

std::vector<InstanceResult> run(const Registry& registry, const Settings& settings) {
  atlas::require(settings.repetitions >= 1, atlas::ErrorCode::invalid_argument,
                 "repetitions must be >= 1");
  const std::vector<std::size_t> thread_list =
      settings.threads.empty() ? default_threads() : settings.threads;
  std::vector<InstanceResult> results;

  for (const Spec& spec : registry.specs()) {
    if (!settings.filter.empty() && spec.name.find(settings.filter) == std::string::npos) {
      continue;
    }
    for (const std::string& size_label : settings.sizes) {
      const auto size_it = spec.sizes.find(size_label);
      if (size_it == spec.sizes.end())
        continue;
      const std::vector<std::size_t> threads_for_spec =
          spec.parallel ? thread_list : std::vector<std::size_t>{0};
      const std::vector<SchedulerKind> schedulers_for_spec =
          spec.parallel ? settings.schedulers
                        : std::vector<SchedulerKind>{SchedulerKind::work_stealing};
      for (const SchedulerKind scheduler : schedulers_for_spec) {
        for (const std::size_t threads : threads_for_spec) {
          std::unique_ptr<atlas::runtime::ThreadPool> pool;
          if (threads > 0 && !spec.manages_threads) {
            pool = std::make_unique<atlas::runtime::ThreadPool>(
                atlas::runtime::ThreadPoolOptions{.num_threads = threads, .scheduler = scheduler});
          }
          for (const Params& variant : spec.variants) {
            InstanceResult r;
            r.name = spec.name;
            r.group = spec.group;
            r.instance.size_label = size_label;
            r.instance.n = size_it->second;
            r.instance.threads = threads;
            r.instance.scheduler = scheduler;
            r.instance.params = variant;
            r.instance.pool = pool.get();
            try {
              std::unique_ptr<Case> c = spec.make(r.instance);
              c->setup();
              const bool inside = pool && spec.run_inside_pool;
              // Timing is taken inside the worker so that the submit/future
              // hand-off is not part of the measurement.
              auto timed_run = [&c]() {
                const auto t0 = std::chrono::steady_clock::now();
                c->run();
                const auto t1 = std::chrono::steady_clock::now();
                return std::chrono::duration<double>(t1 - t0).count();
              };
              auto execute = [&]() { return inside ? pool->submit(timed_run).get() : timed_run(); };
              for (std::size_t w = 0; w < settings.warmup; ++w)
                (void)execute();
              r.samples_s.reserve(settings.repetitions);
              for (std::size_t k = 0; k < settings.repetitions; ++k) {
                r.samples_s.push_back(execute());
              }
              r.verified = c->verify();
              r.items_per_run = c->items_per_run;
              r.items_unit = c->items_unit;
            } catch (const std::exception& e) {
              r.error = e.what();
              r.verified = false;
            }
            r.stats = summarize(r.samples_s);
            r.instance.pool = nullptr;
            if (!settings.quiet) {
              std::cout << std::left << std::setw(30) << r.name << ' ' << std::setw(6) << size_label
                        << " threads=" << std::setw(3) << threads << ' '
                        << (threads > 0 ? std::string(atlas::runtime::to_string(scheduler))
                                        : std::string("-"))
                        << ' ' << params_string(variant) << "  median=" << std::scientific
                        << std::setprecision(3) << r.stats.median << " s  cv=" << std::fixed
                        << std::setprecision(3) << r.stats.cv
                        << (r.verified
                                ? ""
                                : (r.error.empty() ? "  VERIFY FAILED" : "  ERROR: " + r.error))
                        << std::defaultfloat << '\n';
            }
            results.push_back(std::move(r));
          }
        }
      }
    }
  }
  return results;
}

void write_csv(const std::string& path, const std::vector<InstanceResult>& results) {
  std::ofstream out(path);
  atlas::require(static_cast<bool>(out), atlas::ErrorCode::io_error, "cannot write " + path);
  out.imbue(std::locale::classic());  // numbers must not follow the global locale
  out << "name,group,size,n,threads,scheduler,params,repetitions,median_s,mean_s,stddev_s,min_s,"
         "max_s,"
         "p10_s,p90_s,p95_s,cv,items_per_run,items_unit,throughput_per_s,verified,error\n";
  out << std::setprecision(9);
  for (const auto& r : results) {
    const double throughput =
        r.items_per_run > 0 && r.stats.median > 0 ? r.items_per_run / r.stats.median : 0.0;
    out << r.name << ',' << r.group << ',' << r.instance.size_label << ',' << r.instance.n << ','
        << r.instance.threads << ','
        << (r.instance.threads > 0 ? atlas::runtime::to_string(r.instance.scheduler) : "sequential")
        << ',' << csv_escape(params_string(r.instance.params)) << ',' << r.stats.count << ','
        << r.stats.median << ',' << r.stats.mean << ',' << r.stats.stddev << ',' << r.stats.min
        << ',' << r.stats.max << ',' << r.stats.p10 << ',' << r.stats.p90 << ',' << r.stats.p95
        << ',' << r.stats.cv << ',' << r.items_per_run << ',' << r.items_unit << ',' << throughput
        << ',' << (r.verified ? "true" : "false") << ',' << csv_escape(r.error) << '\n';
  }
}

void write_json(const std::string& path, const Settings& settings,
                const std::vector<InstanceResult>& results) {
  std::ofstream out(path);
  atlas::require(static_cast<bool>(out), atlas::ErrorCode::io_error, "cannot write " + path);
  atlas::JsonWriter w(out);
  const atlas::BuildInfo build = atlas::build_info();
  const atlas::PlatformInfo platform = atlas::platform_info();
  w.begin_object();
  w.field("schema", "atlasbench/1");
  w.key("metadata").begin_object();
  w.field("timestamp_utc", utc_timestamp());
  w.field("label", settings.label);
  w.key("atlas").begin_object();
  w.field("version", build.version).field("git_commit", build.git_commit);
  w.field("build_type", build.build_type).field("compiler", build.compiler);
  w.field("sanitizer", build.sanitizer)
      .field("cxx_standard", static_cast<std::int64_t>(build.cxx_standard));
  w.end_object();
  w.key("platform").begin_object();
  w.field("os", platform.os).field("arch", platform.arch).field("cpu_model", platform.cpu_model);
  w.field("logical_cores", platform.logical_cores);
  w.field("cache_line_bytes", platform.cache_line_bytes);
  w.field("total_memory_bytes", platform.total_memory_bytes);
  w.key("cpu_features").begin_array();
  for (const auto& f : platform.cpu_features)
    w.value(f);
  w.end_array();
  w.end_object();
  w.key("settings").begin_object();
  w.field("filter", settings.filter).field("warmup", settings.warmup);
  w.field("repetitions", settings.repetitions);
  w.end_object();
  w.key("build").begin_object();
  w.field("cxx_flags", build_config::cxx_flags).field("configure_notes", build_config::notes);
  w.end_object();
  w.key("libraries").begin_object();
  for (const auto& [k, v] : metadata()) {
    w.field(k, v);
  }
  w.end_object();
  w.key("unavailable").begin_array();
  for (const auto& u : unavailable()) {
    w.begin_object().field("what", u.what).field("reason", u.reason).end_object();
  }
  w.end_array();
  w.end_object();
  w.key("results").begin_array();
  for (const auto& r : results) {
    w.begin_object();
    w.field("name", r.name).field("group", r.group).field("size", r.instance.size_label);
    w.field("n", r.instance.n).field("threads", r.instance.threads);
    w.field("scheduler", r.instance.threads > 0
                             ? std::string(atlas::runtime::to_string(r.instance.scheduler))
                             : std::string("sequential"));
    w.key("params").begin_object();
    for (const auto& [k, v] : r.instance.params)
      w.field(k, v);
    w.end_object();
    w.key("samples_s").begin_array();
    for (const double s : r.samples_s)
      w.value(s);
    w.end_array();
    w.key("stats").begin_object();
    w.field("count", r.stats.count).field("median", r.stats.median).field("mean", r.stats.mean);
    w.field("stddev", r.stats.stddev).field("min", r.stats.min).field("max", r.stats.max);
    w.field("p10", r.stats.p10)
        .field("p90", r.stats.p90)
        .field("p95", r.stats.p95)
        .field("cv", r.stats.cv);
    w.end_object();
    w.field("items_per_run", r.items_per_run).field("items_unit", r.items_unit);
    w.field("verified", r.verified).field("error", r.error);
    w.end_object();
  }
  w.end_array();
  w.end_object();
  out << '\n';
}

}  // namespace atlasbench
