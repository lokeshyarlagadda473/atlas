# Developer guide

This section expands on `CONTRIBUTING.md` in the repository root.

| Topic | Page |
|---|---|
| Where things live | [Repository structure](repository.md) |
| Configure, build, sanitizers, static analysis | [Building](building.md) |
| Style and naming | [Coding standards](coding_standards.md) |
| How public APIs should look | [API conventions](api_conventions.md) |
| Test layout and strategy | [Testing](testing.md) |
| Debugging crashes, races and hangs | [Debugging](debugging.md) |
| Cutting a release | [Release procedure](release.md) |

## Contribution workflow in brief

1. Open or find an issue; for new modules use the *Module proposal* template.
2. Branch from `main`, make focused commits, and add tests (a regression test for every bug fix).
3. Run `ctest` and `python scripts/build/format.py --check`.
4. Open a PR. CI must pass, and one maintainer who is not the author must approve.
5. Changes to public APIs update docs and `CHANGELOG.md`. Performance changes include AtlasBench before/after results from the same machine.
