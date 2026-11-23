# Atlas Governance

This document describes how decisions are made while Atlas is a young project. It is expected to change as the community grows; changes to this file require maintainer consensus.

> **Note:** No organization, foundation or legal entity stands behind Atlas at v0.1.0. Statements here describe project process only and are not legal commitments. Forming a legal entity or joining a foundation would require professional advice.

## Roles

- **Users** use Atlas and report issues.
- **Contributors** submit code, documentation, benchmarks, reviews or research to the repository.
- **Maintainers** have merge rights, triage issues, review PRs, and make release decisions. The current maintainers are listed in [AUTHORS.md](AUTHORS.md).
- **Module owners** are maintainers (or trusted contributors) responsible for reviewing changes to a specific module (runtime, memory, compute, graph, profiling, backend, benchmarks, docs/website).

## Becoming a maintainer

A contributor who has made sustained, high-quality contributions (typically several non-trivial merged PRs and reviews over at least three months) may be nominated by any maintainer. Nominations are accepted by lazy consensus of existing maintainers after 7 days with no objection.

Maintainers who are inactive for 12 months move to emeritus status and can return on request.

## Decision making

- **Day-to-day changes** (bug fixes, features within an existing module's scope): one maintainer approval and passing CI.
- **Significant changes** (new modules, public API breaks, new dependencies, license-relevant changes, changes to this document): an issue or design document open for at least 7 days, then maintainer consensus. If consensus cannot be reached, a simple majority vote of maintainers decides.
- **Architecture decisions** are recorded as ADRs in [docs/architecture/decisions/](docs/architecture/decisions/).

## Releases

Any maintainer may propose a release. A release proceeds when the [release checklist](docs/contributing/release.md) is complete and no maintainer objects within 72 hours.

## Code of Conduct enforcement

Enforcement follows [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md). Maintainers involved in a report recuse themselves from handling it.
