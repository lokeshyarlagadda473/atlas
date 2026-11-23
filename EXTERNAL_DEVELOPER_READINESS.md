# External Developer Readiness — Atlas v0.1.0

*Method: the first-time developer experience was simulated by copying the source tree, without any build artefacts, to a fresh directory and following only the documentation (README → Installation → First program → Tutorials → CONTRIBUTING). Everything ran on the development machine (Windows 11, GCC 14.2 MSYS2, CMake 4.x from pip). **This is not a substitute for real external users**: same machine, same author, same pre-installed tools. Independent trials remain a release-blocking item for "adoption readiness" (not for v0.1.0 tagging).*

## Walkthrough results

| Step | Can a newcomer do it? | Evidence / problems found | Fixed? |
|---|---|---|---|
| Understand the purpose | Yes | README opening paragraph and status box; website home page; docs "What is Atlas" with explicit "what Atlas is not" | — |
| Install prerequisites | Mostly | Requirements table in docs/installation. Requires CMake ≥ 3.25 for presets (≥ 3.21 without); network access when building tests (GoogleTest download) | Documented, including the offline alternative (`ATLAS_USE_SYSTEM_GTEST`) |
| Build from a clean checkout | Yes | `cmake --preset release && cmake --build --preset release`: success, 0 warnings | — |
| Windows/MinGW pitfall | Fragile | With Git for Windows' `mingw64/bin` earlier on PATH, the linker exits with status 116 and no message | Documented in Troubleshooting and Building; cannot be fixed inside Atlas |
| Run tests | Yes | `ctest --preset release`: 285/285 passed on the clean copy | — |
| Run examples | Yes | All 8 examples are executed by CTest; tutorials reference them | — |
| Install and use from another project | **No → yes** | `find_package(Atlas COMPONENTS …)` failed: the package config never set per-component `_FOUND` variables (QUALITY_AUDIT Q-9) | **Fixed and re-verified** with `scripts/test/install_test.py`, plus a negative check for an unknown component |
| Use the public APIs | Yes | Tutorials cover each module; header map in docs/api; headers documented. One tutorial snippet had designated initializers out of declaration order (would not compile) | Fixed |
| Run benchmarks | Yes | `atlas-bench --list` explains every workload; `run_benchmarks.py` stores reproducible runs; a failed verification produces a non-zero exit status | — |
| Understand performance results | Yes, with caveats | Generated reports and results pages state the machine, noise and the lack of external baselines | — |
| Find technical documentation | Yes | MkDocs site (strict build, search), architecture pages, ADRs | API reference (Doxygen) could not be generated locally; CI does it |
| Report a bug | Partly | Issue forms exist (bug, feature, module proposal), plus a security policy | **Blocked on owner**: no public repository or contact addresses yet |
| Submit a contribution | Partly | CONTRIBUTING, developer guide, PR template, `format.py`, presets | Same blocker: no repository to open a PR against |

## Remaining friction (prioritized)

1. **No public repository yet.** Issue tracker, PRs, CI and the website's repository links all depend on it.
2. **Only one platform verified.** A Linux or macOS newcomer is the most likely first user; CI must be run there before inviting people.
3. **No binary packages and no vcpkg/Conan.** Building from source is the only path.
4. **Docs URLs**: the docs and website are built locally only; nothing is hosted.
5. **API reference not generated locally** (Doxygen missing on this machine).

## Verdict

An experienced C++ developer with CMake ≥ 3.25 and a C++20 compiler can understand, build, test, install, consume and benchmark Atlas from the documentation alone, as shown on Windows/GCC. Contributing and reporting issues become possible once the owner creates the public repository. Atlas is **ready for a small, invited group of external testers**, ideally on Linux and macOS, but **not yet ready for broad public promotion**.
