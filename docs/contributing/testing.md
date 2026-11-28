# Testing strategy

## Layers

| Layer | Directory | CTest label | What it proves |
|---|---|---|---|
| Unit | `tests/unit/` | `unit` | each public function's contract, including error paths |
| Concurrency | `tests/concurrency/` | `concurrency` | pool, task group, parallel algorithm and task graph guarantees under contention, shutdown and nesting |
| Numerical | `tests/numerical/` | `numerical` | kernels against references; solvers against direct and analytic solutions; determinism |
| Integration | `tests/integration/` | `integration` | modules cooperating on one pool |
| Regression | `tests/regression/` | `regression` | named defects (`R-NNN`) stay fixed |
| Examples | `examples/` | `examples` | every documented example builds and exits 0 |
| Benchmarks | `benchmarks/` | `benchmarks` | every workload runs once and passes its `verify()` |

```sh
ctest --preset release                       # everything
ctest --preset release -L concurrency        # one layer
ctest --preset release -L "concurrency|regression" --repeat until-fail:50   # stress
```

Tests are registered with `gtest_discover_tests`, so each `TEST` is a separate CTest entry with a 120 s timeout.

## Rules

- **Never weaken a test to make it pass.** If a test is flaky, find out why. Two flaky tests found during v0.1.0 development were traced to a real counter-visibility bug and to a test that asserted a scheduling outcome the runtime does not guarantee; both are recorded in `reports/QUALITY_AUDIT.md`.
- Every bug fix adds a regression test named `R<NNN>_<what>` in `tests/regression/`, or extends the closest existing test and references it in the PR.
- Concurrency tests must be deterministic in what they assert: assert guarantees (exactly-once execution, dependency order), never timings or particular interleavings.
- Numerical tests state their tolerance and why it is appropriate.

## Sanitizers

Linux CI runs ASan+UBSan on the whole suite and TSan on the concurrency, integration and regression labels (`.github/workflows/sanitizers.yml`). ASan with GCC is not supported for MinGW targets on Windows, and TSan is not supported on Windows at all.
