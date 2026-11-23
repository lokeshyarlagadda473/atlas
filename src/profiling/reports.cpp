#include "atlas/profiling/profiler.hpp"

namespace atlas::profiling {

void write_json(JsonWriter& w, const runtime::RuntimeStats& s) {
  w.begin_object();
  w.field("num_workers", s.num_workers);
  w.field("scheduler", runtime::to_string(s.scheduler));
  w.field("timing_enabled", s.timing_enabled);
  w.field("tasks_submitted", s.tasks_submitted);
  w.field("tasks_executed", s.tasks_executed);
  w.field("tasks_executed_by_helpers", s.tasks_executed_by_helpers);
  w.field("uncaught_exceptions", s.uncaught_exceptions);
  w.field("global_queue_peak_depth", s.global_queue_peak_depth);
  w.field("uptime_ns", static_cast<std::int64_t>(s.uptime.count()));
  w.key("utilization");
  if (auto u = s.utilization()) {
    w.value(*u);
  } else {
    w.null();
  }
  w.key("workers").begin_array();
  for (const auto& ws : s.workers) {
    w.begin_object();
    w.field("tasks_executed", ws.tasks_executed).field("tasks_stolen", ws.tasks_stolen);
    w.field("steal_attempts", ws.steal_attempts).field("failed_steals", ws.failed_steals);
    w.field("sleeps", ws.sleeps).field("peak_queue_depth", ws.peak_queue_depth);
    w.field("busy_ns", static_cast<std::int64_t>(ws.busy_time.count()));
    w.end_object();
  }
  w.end_array();
  w.end_object();
}

void write_json(JsonWriter& w, const memory::AllocationStats& s) {
  w.begin_object();
  w.field("allocations", s.allocations).field("deallocations", s.deallocations);
  w.field("bytes_allocated", s.bytes_allocated).field("bytes_deallocated", s.bytes_deallocated);
  w.field("current_bytes", s.current_bytes).field("peak_bytes", s.peak_bytes);
  w.end_object();
}

void write_json(JsonWriter& w, const MemoryUsage& u) {
  w.begin_object();
  w.key("resident_bytes");
  u.resident_bytes ? static_cast<void>(w.value(*u.resident_bytes)) : static_cast<void>(w.null());
  w.key("peak_resident_bytes");
  u.peak_resident_bytes ? static_cast<void>(w.value(*u.peak_resident_bytes))
                        : static_cast<void>(w.null());
  w.end_object();
}

}  // namespace atlas::profiling
