# Architecture Audit — Atlas v0.1.0

*Reviewer stance: an independent principal systems architect reviewing the repository as it stands. Each finding records its severity, what was done, and how the fix was verified.*

Severity: **High**: incorrect behaviour or blocks adoption; **Medium**: design weakness with user-visible impact; **Low**: hygiene or documentation.

## Summary

| Area | Assessment |
|---|---|
| Modular boundaries | Good. Seven libraries in an acyclic graph; CMake enforces it. |
| Circular dependencies | None. Each `atlas_add_component` links only lower layers (verified in `src/CMakeLists.txt`). |
| API consistency | Good. Policy-first data-parallel APIs, options structs, result structs, uniform error model (ADR-0004). |
| Ownership semantics | Clear, after documentation fixes A-4 and A-5. |
| Concurrency design | Sound for v0.1. Protocols documented and stress-tested; open performance issue in fork/join scaling (see PERFORMANCE_AUDIT P-4). |
| Memory management | RAII throughout; one robustness fix in parsers (A-3). |
| Numerical correctness | Validated against direct and analytic solutions; true residuals reported. |
| Dependencies | Minimal: GoogleTest (tests only, pinned by hash); MkDocs and mkdocs-material (docs only, pinned). No runtime dependencies besides the standard library and threads. |

## Findings

| ID | Severity | Finding | Action | Status |
|---|---|---|---|---|
| A-1 | Medium | **Benchmark harness semantics**: a measured `parallel_for` called from the external thread let that thread help execute tasks, so "p threads" meant p+1 for schedules that create many tasks. The architectural issue is that "who executes" was implicit. | `Spec::run_inside_pool` (default true) runs measured work inside a worker; semantics documented in benchmarking methodology. | **Fixed.** Superseded results archived with explanation; corrected runs stored. |
| A-2 | Medium | **Statistics visibility**: steal counters were updated after task execution, so callers synchronizing on task completion could miss them. | Count steals at acquisition; document that statistics are exact after `wait_idle()`. | **Fixed.** Regression R-007; 50× stress run clean. |
| A-3 | Medium | **Untrusted sizes**: the Matrix Market reader reserved memory from the header's entry count, so a crafted file could throw `std::length_error` out of a `Result`-returning API. | Cap the up-front reservation. | **Fixed.** Regression R-006. |
| A-4 | Low | `TaskGroup` holds a raw pool pointer; the requirement that the pool outlive the group was not stated. | Documented in the header. | Fixed (documentation). |
| A-5 | Low | `CsrMatrix::is_symmetric` silently assumed sorted column indices. | Contract documented in the header. | Fixed (documentation). |
| A-6 | Low | **Unnecessary abstraction**: `atlas::index_t` was declared but never used. | Removed. | Fixed. |
| A-7 | Low | `FixedBlockPool::deallocate` precondition (pointer belongs to this pool) was not checked. | Debug builds abort on violation (O(chunks) check). | Fixed. |
| A-8 | Medium | **Per-task heap allocation**: `Task` type erasure allocates once per task, and each `parallel_reduce` allocates its partials vector. This limits fine-grained parallelism (about 1 µs per task measured). | Not changed in v0.1. Candidates: small-buffer optimization in `Task`; caller-provided scratch for reductions. | Open (v0.2). |
| A-9 | Medium | **Fork/join latency grows with thread count** (2–3 µs at 1 thread, about 40 µs at 16 threads on the test machine, with a contention-free body). | Root cause not established; hypotheses recorded in PERFORMANCE_AUDIT P-4. | Open (v0.2). |
| A-10 | Low | `pagerank` rebuilds the transpose on every call. | A variant accepting a precomputed transpose is planned. | Open. |
| A-11 | Low | Default logger is process-global mutable state. | Justified: logging is inherently process-wide; the level is atomic and the sink is mutex-protected; it can be replaced via `set_sink`. | Accepted. |
| A-12 | Low | `Backend::parallel_for` takes `std::function`, which a GPU backend cannot execute. | Documented in `docs/architecture/backend.md` together with the required redesign (templated launch). Not built speculatively. | Accepted (documented). |
| A-13 | Low | `double` is the only numeric type in compute. | Documented limitation; templating is planned once a use case exists. | Accepted. |
| A-14 | Low | Sparse indices are 64-bit (`size_t`), which increases SpMV memory traffic compared with 32-bit indices. | Recorded as a roadmap item with a benchmark to justify it. | Open. |

## Verification of fixes

After A-1 to A-7 were applied, the full suite was rebuilt and run: all tests pass. The concurrency and regression labels were repeated 50×. Results are in `reports/QUALITY_AUDIT.md`.

## Scalability limitations (by design in v0.1)

Single process; no NUMA placement; lock-based queues; 32-bit vertex ids (fewer than 2³²−1 vertices); in-memory data only.
