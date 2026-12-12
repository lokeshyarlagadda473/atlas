# Integration and distribution prospects

These are distribution channels that bring users continuously. All are public projects.

| # | Channel | Status | What's needed | Effort | Priority |
|---|---|---|---|---|---|
| 1 | vcpkg upstream registry | Overlay port works in CI | A PR to microsoft/vcpkg after v0.2.0 (port name `atlas-hpc`; `atlas` may collide) | Small | A |
| 2 | Conan Center | None | A `conanfile.py` recipe and a PR to conan-center-index | Medium | B |
| 3 | Spack | None | A `package.py` recipe as a PR to `spack/spack-packages`. Spack requires a maintainers directive and a license directive, and contributions are licensed MIT + Apache-2.0 | Small | A (RSE audience uses Spack) |
| 4 | Compiler Explorer (godbolt.org) libraries | None | Request to add the library | Small | B: lets people try Atlas with no install |
| 5 | GitHub template repository "atlas-starter" | None | A minimal FetchContent project | Small | A: zero-friction activation |
| 6 | Homebrew / distro packages | None | Only after demand | — | C |
| 7 | Eigen interoperability (views over `Eigen::Map` / CSR) | None | An adapter header plus tests | Medium | B (roadmap v0.4 candidate) |
| 8 | Matrix Market / SuiteSparse Matrix Collection loaders | Matrix Market reader exists | Example that downloads a SuiteSparse matrix and solves it | Small | A: feeds Atlas Scientific |
| 9 | Graph500 / GAP benchmark inputs | R-MAT generator exists | A GAP-format loader example | Small | B |
| 10 | Python bindings (nanobind) | None | **Major feature: needs owner approval** | Large | C for now |

An integration counts as **independent** (in the dashboard) only when someone other than the owner builds and maintains it.
