#include "atlas/profiling/profiler.hpp"

#include <algorithm>
#include <atomic>

namespace atlas::profiling {
namespace {

std::uint32_t thread_number() {
  static std::atomic<std::uint32_t> next{0};
  thread_local const std::uint32_t id = next.fetch_add(1, std::memory_order_relaxed);
  return id;
}

}  // namespace

Profiler::Profiler(bool enabled) : enabled_(enabled), origin_(clock::now()) {}

void Profiler::record(std::string_view name, clock::time_point start, clock::time_point end) {
  if (!enabled_) {
    return;
  }
  RegionEvent e;
  e.name = std::string(name);
  e.start_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(start - origin_).count();
  e.end_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - origin_).count();
  e.thread = thread_number();
  std::lock_guard<std::mutex> lock(mutex_);
  events_.push_back(std::move(e));
}

void Profiler::set_metadata(std::string key, std::string value) {
  std::lock_guard<std::mutex> lock(mutex_);
  metadata_.insert_or_assign(std::move(key), std::move(value));
}

std::vector<RegionEvent> Profiler::events() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return events_;
}

std::vector<RegionSummary> Profiler::summary() const {
  std::map<std::string, RegionSummary> by_name;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& e : events_) {
      const std::int64_t d = e.end_ns - e.start_ns;
      auto [it, inserted] = by_name.try_emplace(e.name);
      RegionSummary& s = it->second;
      if (inserted) {
        s.name = e.name;
        s.min_ns = d;
        s.max_ns = d;
      }
      ++s.count;
      s.total_ns += d;
      s.min_ns = std::min(s.min_ns, d);
      s.max_ns = std::max(s.max_ns, d);
    }
  }
  std::vector<RegionSummary> out;
  out.reserve(by_name.size());
  for (auto& [name, s] : by_name) {
    out.push_back(s);
  }
  std::sort(out.begin(), out.end(),
            [](const RegionSummary& a, const RegionSummary& b) { return a.total_ns > b.total_ns; });
  return out;
}

void Profiler::clear() {
  std::lock_guard<std::mutex> lock(mutex_);
  events_.clear();
}

void Profiler::write_json(std::ostream& out) const {
  JsonWriter w(out);
  w.begin_object();
  w.key("metadata").begin_object();
  {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [k, v] : metadata_) {
      w.field(k, v);
    }
  }
  w.end_object();
  w.key("regions").begin_array();
  for (const auto& s : summary()) {
    w.begin_object();
    w.field("name", s.name).field("count", s.count).field("total_ns", s.total_ns);
    w.field("min_ns", s.min_ns).field("max_ns", s.max_ns).field("mean_ns", s.mean_ns());
    w.end_object();
  }
  w.end_array();
  w.end_object();
  out << '\n';
}

void Profiler::write_chrome_trace(std::ostream& out) const {
  JsonWriter w(out, false);
  w.begin_object();
  w.key("traceEvents").begin_array();
  for (const auto& e : events()) {
    w.begin_object();
    w.field("name", e.name).field("ph", "X").field("pid", 0).field("tid", e.thread);
    w.field("ts", static_cast<double>(e.start_ns) / 1000.0);
    w.field("dur", static_cast<double>(e.end_ns - e.start_ns) / 1000.0);
    w.end_object();
  }
  w.end_array();
  w.field("displayTimeUnit", "ns");
  w.end_object();
  out << '\n';
}

}  // namespace atlas::profiling
