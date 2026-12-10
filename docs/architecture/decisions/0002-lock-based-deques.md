# ADR-0002: Lock-based work-stealing deques

- Status: Superseded by [ADR-0005](0005-chase-lev-deques.md)
- Date: 2026-11-22

## Context

Work stealing needs per-worker double-ended queues that support concurrent owner and thief access. Lock-free Chase–Lev deques are standard in mature runtimes, but they are subtle: memory-ordering bugs on weakly ordered CPUs, and ABA and resize hazards. They are also hard to validate thoroughly.

## Decision

Use `std::deque<Task>` guarded by a `std::mutex` per worker, with cache-line-padded worker records. Revisit only when AtlasBench shows that queue operations dominate a relevant workload.

## Consequences

- The implementation is short and verifiable with ThreadSanitizer.
- Measured per-task overhead is on the order of 1 µs per empty task on the development machine (`runtime.task_overhead`), which includes a heap allocation per task. That is adequate for tasks of ≥ ~10 µs, but not for very fine-grained tasks.
- Owner and thief contend on one lock when the deque is short.

## Alternatives considered

- Chase–Lev lock-free deque: lower overhead, higher verification cost. Deferred pending measurements.
- A global queue only: kept as `SchedulerKind::central_queue` for comparison.
