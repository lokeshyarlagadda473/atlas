# First contributions

Thank you for considering a contribution. This page lists concrete, well-scoped starting points and explains what a first pull request should look like. Read `CONTRIBUTING.md` for the full rules (code style, review, licensing of contributions).

## Before you start

1. Build Atlas and run the tests ([installation_validation.md](installation_validation.md)).
2. Comment on the issue you want to work on (or open one) so two people do not do the same work.
3. Keep the first pull request small: one problem, one fix, with a test where code changes.

## Kinds of first contribution

| Kind | Examples | Skills |
|---|---|---|
| **Documentation** | a step that failed for you during installation; an unclear tutorial paragraph; a missing example of an API | writing, careful reading |
| **Platform reports and fixes** | build or test failures on a compiler/OS that CI does not cover (ARM Linux, older GCC/Clang, FreeBSD) | build systems, C++ |
| **Tests** | edge cases for an existing function; a new seed for the parser fuzz corpus (`tests/fuzz/corpus/`); a known-answer numerical test | C++, GoogleTest |
| **Examples** | a small, self-contained program showing one module on a realistic task | C++ |
| **Benchmarks** | a new verified AtlasBench workload; running the comparison suite on your machine and sharing the raw results directory | C++, measurement discipline |
| **Performance investigations** | profile why fork–join/task-spawn overhead grows with thread count (see `reports/PERFORMANCE_REPORT.md`) | concurrency, profiling |

Issues suitable for newcomers are labelled `good first issue`; the list is maintained in the issue tracker, not here, so it stays current.

## What a good first pull request contains

- A description of the problem and how you verified the fix (commands and output).
- A test that fails without your change and passes with it (for code changes).
- Formatting: `python scripts/build/format.py` (clang-format 19).
- No unrelated changes, no reformatting of untouched code.
- For performance changes: before/after AtlasBench results directories, never hand-typed numbers.

## What happens next

A maintainer reviews within about a week (see `GOVERNANCE.md`). Expect questions; they are normal and not a rejection. CI must pass on all platforms before merge. You keep the credit: commits retain your authorship, and you may ask to be listed in `AUTHORS.md`.

## Licensing

Contributions are accepted under the project's license (see `LICENSE` and `CONTRIBUTING.md`).
