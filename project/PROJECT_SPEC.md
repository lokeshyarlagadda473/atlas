# Atlas Project Specification (v0.1.0)

## Identity

- **Name**: Atlas — Atlas Open High-Performance Computing Infrastructure
- **Language**: C++20 (standard-library first), CMake ≥ 3.21 (presets need 3.25)
- **License**: Apache-2.0 (recommended for its explicit patent grant and permissive terms; see "License rationale")

## Mission

Provide high-quality, extensible, reproducible computing infrastructure that lets developers and researchers express workloads, execute them efficiently on CPU cores, investigate scheduling and memory strategies, evaluate numerical and graph algorithms, and measure performance reproducibly — and later, run supported workloads on heterogeneous hardware.

## v0.1.0 scope (definition of done)

| # | Requirement | Acceptance criterion |
|---|---|---|
| 1 | Builds from a clean checkout | `cmake --preset release && cmake --build --preset release` succeeds on a fresh copy |
| 2 | Core architecture | Seven component libraries with acyclic dependencies, exported as `Atlas::<component>` |
| 3 | CPU parallel runtime | Thread pool, futures, task groups, parallel loops/reductions; tests pass under repetition |
| 4 | Scheduling and task graphs | ≥ 3 loop schedules, work stealing, DAG execution with cycle detection |
| 5 | Memory module | Aligned allocation, pools, arena, tracking; unit + concurrency tests |
| 6 | Numerical module | Dense/sparse kernels, CG, GMRES validated against direct solves and analytic solutions |
| 7 | Graph module | BFS, connected components, PageRank validated against sequential/closed-form results |
| 8 | Profiling | Opt-in regions, structured JSON and trace export |
| 9 | Benchmarks | Verified workloads, raw samples + metadata stored, reports generated from files |
| 10 | Automated tests | All tests pass on the supported local configuration; CI defined for others |
| 11 | API documentation | Doxygen configuration; headers documented |
| 12 | Tutorials | Runtime, memory, numerical, graph, benchmarking tutorials |
| 13 | Website builds locally | `python website/build.py` produces a site with no broken internal links |
| 14 | Contribution infrastructure | CONTRIBUTING, templates, governance, CoC, security policy |
| 15 | Research templates | Research questions, hypotheses, configs, scripts, report templates |
| 16 | Install verified | Install tree consumed by an external CMake project |
| 17 | Security/license docs | SECURITY.md, dependency and license inventory |
| 18 | Final audit | reports/FINAL_AUDIT.md with honest status |

## Non-goals for v0.1.0

GPU execution, distributed execution, NUMA placement, lock-free queues, auto-tuning, package-manager publication, competitive claims against external libraries.

## Engineering principles

Correctness → reliability → performance. Prefer a small, complete, tested feature over a broad, partial one. Never fabricate results; never document unimplemented behaviour.

## License rationale

Apache-2.0 permits commercial and academic use, modification and redistribution; it includes an express patent license from contributors and a patent-retaliation clause, which matters for infrastructure that companies may adopt; it requires preserving notices and stating changes. It is compatible with GPLv3 (one direction) but not GPLv2-only. This is a recommendation, not legal advice; maintainers should seek professional review before forming any legal entity or accepting corporate contributions under special terms.
