# Contributing to Atlas

Thank you for considering a contribution. This document is the short version; the full developer guide is in [docs/contributing/](docs/contributing/index.md).

## Ground rules

- Be respectful: all participation is covered by the [Code of Conduct](CODE_OF_CONDUCT.md).
- Correctness first. Every behavioural change needs a test; every bug fix needs a regression test.
- No unmeasured performance claims. Optimizations must come with before/after AtlasBench results from the same machine (see [docs/performance/benchmarking.md](docs/performance/benchmarking.md)).
- Document what you implement, and only what you implement.

## Setting up

Prerequisites: C++20 compiler (GCC ≥ 11, Clang ≥ 15, MSVC 19.3x), CMake ≥ 3.25, Ninja, Python ≥ 3.9, Git. Optional: clang-format and clang-tidy (LLVM ≥ 17), Doxygen, MkDocs (`pip install -r docs/requirements.txt`).

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Sanitizers (Linux/macOS with GCC or Clang):

```sh
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
cmake --preset tsan && cmake --build --preset tsan && ctest --preset tsan
```

## Workflow

1. **Discuss first** for anything larger than a bug fix: open an issue (or a "module proposal" issue for new modules, see below) so design questions are settled before code review.
2. Fork, create a topic branch from `main` (`fix/…`, `feature/…`, `docs/…`).
3. Make focused commits with descriptive messages (imperative mood: "Add CSC transpose").
4. Run locally before pushing:
   ```sh
   python scripts/build/format.py --check   # clang-format
   ctest --preset debug                      # all tests
   ```
5. Open a pull request using the template. CI must be green.
6. Address review comments by pushing new commits (we squash on merge).

## Code review

- Every PR needs approval from at least one maintainer who did not author it.
- Reviewers check: correctness and tests, concurrency reasoning (documented guarantees), API consistency with [docs/contributing/api_conventions.md](docs/contributing/api_conventions.md), documentation, and benchmark evidence for performance changes.
- Maintainers aim to give a first response within 7 days.

## Coding standards

- C++20, standard library first; no new third-party runtime dependencies without discussion.
- Formatting: `.clang-format` (Google-based, 100 columns). Naming: `snake_case` for functions/variables, `PascalCase` for types, trailing `_` for private members.
- RAII and explicit ownership; no raw owning pointers in public APIs.
- Precondition violations throw `atlas::AtlasError`; environmental failures return `Result<T>`/`Status`.
- Public headers carry Doxygen comments describing complexity, thread-safety and error behaviour.

## Proposing a new module

Open an issue with the *Module proposal* template describing: purpose, public API sketch, dependencies on existing modules, testing strategy, and maintenance owner. Proposals are accepted by maintainer consensus (see [GOVERNANCE.md](GOVERNANCE.md)).

## Good first contributions

Concrete starting points and what a first pull request should contain: [docs/community/first_contributions.md](docs/community/first_contributions.md). Issues suitable for newcomers are labelled `good first issue`; larger areas are tracked in [ROADMAP.md](ROADMAP.md) under "Help wanted".

Parser changes should keep the fuzz targets passing: `atlas_test_fuzz_replay` runs in every build, and the `Fuzz` workflow runs libFuzzer (see `tests/fuzz/CMakeLists.txt` to run it locally with Clang).

## Releases

Releases follow the checklist in [docs/contributing/release.md](docs/contributing/release.md) and are approved by maintainer consensus.

## License of contributions

By contributing you agree that your contributions are licensed under the [Apache License 2.0](LICENSE) (inbound = outbound, per section 5 of the license). No CLA is required.
