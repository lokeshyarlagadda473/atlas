# Repository structure

| Path | Contents |
|---|---|
| `CMakeLists.txt`, `CMakePresets.json`, `cmake/` | build system, presets, compiler options, install/package config |
| `include/atlas/<module>/` | public headers; `include/atlas/<module>.hpp` and `atlas/atlas.hpp` are umbrella headers |
| `src/<module>/` | implementations |
| `tests/unit/` | per-module unit tests (core, memory, graph, profiling, backend) |
| `tests/concurrency/` | thread pool, parallel algorithms, task graphs (run repeatedly under stress) |
| `tests/numerical/` | dense, sparse, solver correctness against analytic and direct solutions |
| `tests/integration/` | modules working together (runtime + memory/compute/graph/profiling) |
| `tests/regression/` | one test per fixed defect or guaranteed property |
| `tests/data/` | small hand-written test inputs |
| `examples/` | runnable examples, executed by CTest |
| `benchmarks/framework/` | AtlasBench library and the `atlas-bench` driver |
| `benchmarks/{runtime,memory,numerical,graph}/` | workloads |
| `benchmarks/configs/` | named benchmark configurations |
| `benchmarks/baselines/` | description of baseline policy |
| `benchmarks/results/` | stored raw results with generated reports |
| `research/` | research questions, hypotheses, experiment configs/scripts, results, report templates |
| `docs/` | this MkDocs site; `docs/api/Doxyfile` for the API reference |
| `website/` | static project website and its generator |
| `scripts/` | build (format, tidy), test (install check), benchmark, documentation (links), release (version, package) |
| `.github/` | workflows, issue/PR templates |

Top-level documents: `README.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md`, `GOVERNANCE.md`, `CHANGELOG.md`, `ROADMAP.md`, `AUTHORS.md`, `CITATION.cff`, `project/PROJECT_SPEC.md`, `project/IMPLEMENTATION_PLAN.md`, `project/TASKS.md`, and the audit reports (`*_AUDIT.md`, `reports/EXTERNAL_DEVELOPER_READINESS.md`).
