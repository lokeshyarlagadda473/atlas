# Release procedure

Atlas uses [Semantic Versioning](https://semver.org/). Before 1.0.0, minor versions (0.x) may break APIs. The version is defined once, in `project(Atlas VERSION …)` in the top-level `CMakeLists.txt`, and is exposed as `ATLAS_VERSION_STRING`, `atlas::version_string()` and the CMake package version (`SameMinorVersion` compatibility).

## Checklist

### One-time setup before the first public release (owner decisions)

- [ ] Choose the public repository location; set `repo_url` and `repo_configured: true` in `website/site.json` and add the URL to `CITATION.cff` (`repository-code`).
- [ ] Set a private conduct contact in `CODE_OF_CONDUCT.md` and a security contact in `SECURITY.md` (or rely on GitHub private vulnerability reporting).
- [ ] Fill in `AUTHORS.md` and the `authors` in `CITATION.cff` (only people who consent).
- [ ] Enable GitHub private vulnerability reporting and branch protection on `main`.
- [ ] Confirm the Apache-2.0 license choice (see `project/PROJECT_SPEC.md`).

### Every release

1. [ ] CI green on all platforms (build/test, sanitizers, docs) for the release commit.
2. [ ] `python scripts/test/install_test.py --prefix <install>` passes on at least Linux and Windows (builds `examples/consumer`).
   - [ ] Long stress run (`stress` workflow, or `ATLAS_BUILD_STRESS_TESTS=ON` locally with `ATLAS_STRESS_SCALE`) has no failures.
   - [ ] `reports/SECURITY_REVIEW.md` re-read; GitHub Actions pinned by commit SHA before the repository becomes public.
   - [ ] Tracked tree scanned for secrets, e-mail addresses and absolute local paths (result files included).
3. [ ] `CHANGELOG.md`: move *Unreleased* entries under the new version with the date.
4. [ ] Bump `project(Atlas VERSION x.y.z)` and `version:` in `CITATION.cff`.
5. [ ] Write `docs/release_notes/vX.Y.Z.md`.
6. [ ] `python scripts/release/check_version.py vX.Y.Z` passes.
7. [ ] Benchmark smoke (`atlas-bench --config benchmarks/configs/smoke.cfg`) passes. If performance claims change, store a new results directory and re-run `scripts/benchmark/run_comparison.py`; `reports/PERFORMANCE_REPORT.md` must describe only measured results on the release commit or say which commit they came from.
8. [ ] Maintainer approval: no objection within 72 h (see `GOVERNANCE.md`).
9. [ ] Tag: `git tag -s vX.Y.Z -m "Atlas vX.Y.Z"` and push the tag. `release.yml` builds, tests, packages and creates a **draft** GitHub release.
10. [ ] Review the draft (artifacts, SHA256SUMS, notes), then publish it manually.
11. [ ] Deploy the docs and website only after an explicit maintainer decision (no automated deployment).

## Deployment instructions (when authorized)

The site is static: `site/` (MkDocs) and `website/_site/` can be served by any static host, for example GitHub Pages via `actions/deploy-pages`. Deployment is intentionally not wired into CI; add it only with an explicit maintainer decision.
