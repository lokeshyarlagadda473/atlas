# Source release checklist: v0.1.0

The generic procedure is in [release.md](release.md). This page tracks the **actual state** of v0.1.0, item by item, with evidence. ✅ verified · ⬜ not done · 🔒 owner decision (see `project/OWNER_DECISIONS.md`).

## Owner decisions

| | Item | State |
|---|---|---|
| 🔒 | License confirmed: Apache-2.0 (owner, 2026-11-26) | ✅ |
| 🔒 | Authors / maintainers named in `AUTHORS.md` and `CITATION.cff` (owner, 2026-11-27) | ✅ |
| 🔒 | Security and conduct contacts set (owner, 2026-11-27; no e-mail published) | ✅ |
| 🔒 | Canonical repository URL filled in (README, install docs, `website/site.json`, `CITATION.cff`) (owner, 2026-11-27) | ✅ |
| 🔒 | Repository made public; branch protection and private vulnerability reporting enabled (2026-11-27) | ✅ |
| 🔒 | GitHub Actions SHA pins approved (committed in `2817c13`; owner, 2026-11-27) | ✅ |

## Technical

| | Item | Evidence |
|---|---|---|
| ✅ | CI green on the release-candidate code: Linux GCC 13 and Clang 18, Windows MSVC, macOS, clang-format, install-and-consume, benchmark smoke, comparison smoke; ASan+UBSan, TSan, clang-tidy; docs | GitHub Actions runs for `2413b56` (see reports/FINAL_AUDIT.md for run ids) |
| ✅ | Bounded fuzzing of the three parsers, no findings | `Fuzz` workflow on `2413b56`, 120 s per target; see reports/SECURITY_REVIEW.md S-10 |
| ✅ | Local full test suite (Windows, GCC 14): 363/363 | local run on `2413b56` |
| ✅ | Install + external consumer (`examples/consumer`) | CI job and local run |
| ✅ | Release benchmark run on the release-candidate commit, raw samples stored, all instances verified | `benchmarks/results/*_release-v0.1.0-rc/` |
| ✅ | Documentation builds strictly; website builds; 0 broken internal links | `mkdocs build --strict`, `website/build.py`, `check_links.py` |
| ✅ | Release notes drafted from current evidence | `docs/release_notes/v0.1.0.md` |
| ✅ | `CHANGELOG.md`: move *Unreleased* under `[0.1.0]` with the release date | do when tagging |
| ✅ | Privacy scan of the tracked tree and history (no secrets, personal e-mail, absolute user paths) immediately before going public | release.md step 2 |
| ✅ | CI green on the exact tagged commit (documentation-only commits after `2413b56` must also pass) | at tag time |
| ✅ | `python scripts/release/check_version.py v0.1.0` | at tag time |
| ✅ | Tag `v0.1.0`, review the draft release created by `release.yml`, publish manually | owner |

## Explicitly not required for v0.1.0 (documented as limitations)

Coverage measurement, continuous fuzzing, package-manager recipes, GPU/distributed backends, independent external installs (the early evaluator program starts after the release).

**Released 2026-11-27**: https://github.com/lokeshyarlagadda473/atlas/releases/tag/v0.1.0 · website https://lokeshyarlagadda473.github.io/atlas/
