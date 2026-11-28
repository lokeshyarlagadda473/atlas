# Atlas security and dependency review (v0.1.0 candidate)

Scope: source tree at the commit that contains this file (updated 2026-11-26). Method: reading the build and CI configuration, auditing every parser and every allocation driven by input values, running the sanitizer and fuzz-lite tests, and listing every external code path. This is a self-review, **not** an independent audit and not a penetration test.

## 1. Dependencies

| Dependency | Used by | Version / pin | License | Linked into Atlas? |
|---|---|---|---|---|
| C++ standard library | everything | toolchain | n/a | yes (only runtime dependency) |
| GoogleTest | tests only | 1.15.2, SHA-256 pinned (`tests/CMakeLists.txt`) | BSD-3-Clause | no (tests only, `ATLAS_BUILD_TESTS`) |
| Eigen | `atlas-compare` only | 3.4.1, SHA-256 pinned | MPL-2.0 | no (optional benchmark) |
| oneTBB | `atlas-compare` only | 2023.2.0, SHA-256 pinned | Apache-2.0 | no (optional benchmark) |
| OpenMP / OpenBLAS | `atlas-compare` only | compiler runtime / user-supplied shared library | varies | no (optional benchmark; BLAS loaded at run time) |
| MkDocs (+ theme) | documentation build | `docs/requirements.txt` | BSD-2-Clause and others | no |
| clang-format 19.1.5 | CI formatting job | pinned via pip | Apache-2.0 with LLVM exceptions | no |

The Atlas library has **no third-party runtime dependency**. Third-party downloads happen only at configure time and only when the user opts in (`ATLAS_BUILD_TESTS` for GoogleTest, `ATLAS_COMPARE_FETCH_DEPS` for the comparison suite); every download is verified against a SHA-256 hash in the CMake file. Hash values were recorded from the upstream archives when the pin was written; this review did not independently re-derive them from a second source.

Licenses of dependencies are compatible with any project license the owner may choose for test/benchmark-only use; nothing from them is redistributed in the Atlas source package (checked by `scripts/release/package.py`, whose source archive comes from `git archive` and therefore contains tracked files only).

## 2. Findings

| ID | Area | Finding | Severity | Status |
|---|---|---|---|---|
| S-1 | Parsers | Matrix Market, edge-list and config parsers previously accepted malformed tokens, locale-dependent numbers, hex floats (macOS), and could be driven to allocate from header size fields | Medium (DoS / wrong data) | Fixed: token-based strict parsers, size checks before allocation, explicit decimal grammar; regression tests R-010…R-028, fuzz-lite tests |
| S-2 | Integer overflow | Size computations (`rows*cols`, aligned chunk sizes, array allocation, scaled block bounds) could overflow `size_t` | High (heap corruption potential if exploited) | Fixed: checked arithmetic helpers on every input-driven size; arena and pool geometry checked; tests including boundary values |
| S-3 | Resource exhaustion | A pool could be asked for an unbounded number of threads | Low | Fixed: `max_pool_threads = 4096` check (R-017) |
| S-4 | JSON output | Strings written to result files were not validated as UTF-8, producing invalid JSON | Low (integrity) | Fixed: validating escape; strict RFC 8259 validator test |
| S-5 | Benchmark tool | `atlas-compare --blas-lib <path>` / `ATLAS_BLAS_LIBRARY` loads an arbitrary shared library with `dlopen`/`LoadLibrary`. | Informational | By design; the path comes from the invoking user, never from a file or the network. Documented in the benchmark guide. Not part of the library |
| S-6 | CI | Actions were referenced by major-version tag. **Now pinned to full commit SHAs** with version comments (checkout v4.4.0, setup-python v5.6.0, upload-artifact v4.6.2), each SHA read from the upstream repository's release tag and shown as a GitHub-verified commit. Dependabot rebased its update PRs onto the pinned references, confirming it tracks them | Low (supply chain) | Fixed in `2817c13`, pending owner approval (OWNER_DECISIONS item 8) |
| S-7 | CI | Workflows default to `contents: read`; only the release workflow has `contents: write`, and it runs only on `v*.*.*` tag pushes and creates a **draft** release | Low | Acceptable; the owner controls who can push tags |
| S-8 | Build | Hardening flags (`-fstack-protector-strong`, `_FORTIFY_SOURCE=2`, `/GS /guard:cf`) on by default; warnings-as-errors in CI | n/a | OK |
| S-9 | Data | No telemetry, no network access at runtime; result files contain CPU model, core count, memory size, OS, compiler; **no host or user names** (`command.txt` is path-scrubbed by the scripts) | Privacy | OK; owner should still skim results before publishing |
| S-10 | Fuzzing | libFuzzer targets (ASan + UBSan, coverage-guided) for the Matrix Market, edge-list and config parsers, with invariant checks (bounds, write/read round trip, accessor consistency). **Executed:** 120 s per target in the `Fuzz` workflow on commit `2413b56` (Matrix Market 7.58 M inputs, edge list 1.25 M, config 1.40 M): no crash, leak, timeout or invariant violation. A 600 s run per target (workflow run 45892502407) also completed with no findings: 2.1 M, 9.8 M and 38.7 M inputs (about 50 M in total). Every compiler also replays the seed corpus plus 18,000 fixed-seed mutations in normal CI (`atlas_test_fuzz_replay`) | Residual risk | Partially addressed: minutes of fuzzing are a smoke test, not assurance; no continuous fuzzing service (e.g. OSS-Fuzz) |
| S-11 | Memory safety | ASan, UBSan and TSan CI jobs pass on the unit/integration/regression/stress suites; this is evidence, not proof | Residual risk | Open (inherent) |

## 3. Secrets and personal data

A scan of the tracked tree for key-like strings, e-mail addresses and absolute user paths was part of the release checklist (see `docs/contributing/release.md`). Contact fields that need an owner decision (security contact, conduct contact) are placeholders, not invented addresses.

## 4. Threat model summary

Atlas runs in the host process with the host's privileges. Realistic risks come from (a) untrusted input files fed to the three parsers, (b) untrusted size parameters fed to allocators and generators, and (c) misuse of the concurrency API (documented preconditions). Remote attack surface: none (no networking). Recommended hardening for adopters: validate or cap sizes from untrusted sources before calling Atlas, and run parsers on untrusted files under resource limits.
