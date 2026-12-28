# Public roadmap

Atlas is a young project maintained by one student, part-time. This page says what is planned and, as importantly, what decides it. Dates are targets, not promises. The detailed internal plan, with decision gates, is in [`ecosystem/INTERNATIONAL_ROADMAP.md`](https://github.com/lokeshyarlagadda473/atlas/blob/main/ecosystem/INTERNATIONAL_ROADMAP.md).

**Where we are (December 2026):** v0.2.0 released. No independent users have reported in yet. The first external evaluation is starting now — [you can take part](community/early_evaluators.md).

## v0.2.0 — make Atlas easy to evaluate (released December 2026)

| Item | Status |
|---|---|
| FetchContent integration, tested from a clean project | done |
| Code coverage measured and reported in CI | done |
| API-stability and support policies | done |
| 10-minute quickstart, thread-safety guide, this roadmap | done |
| vcpkg port (overlay port in the repository, tested in CI; upstream submission after release) | done |
| Task-startup overhead: fix it, or document the measured limitation | done: lock-free deques, fork–join about 2× faster ([ADR-0005](architecture/decisions/0005-chase-lev-deques.md)) |
| Tests for the remaining high-risk uncovered paths | done |
| Fixes for whatever the first external evaluators report | waiting for evaluators |

## v0.3.0 — useful in real applications (target: mid-2027)

Scope is decided by **what users ask for**, not by what is fun to build. Candidates: scheduler redesign (if v0.2 only documents the limitation), solver and graph gaps users report, a documented stable subset of the API.

## v0.4.0 — easier to adopt at scale (target: late 2027)

Candidates, each only if requested: Conan, interoperability adapters (Eigen, raw CSR views), cross-platform performance reports from volunteers' machines, a migration guide between versions.

## v1.0.0 — a stability commitment (not before 2028)

Only when: the core API has been unchanged for two minor releases, independent projects depend on it, someone besides the founder can review and release, all supported platforms are tested, and users have validated the core use cases. Not because a date arrives.

## Not planned now

GPU and distributed (MPI) back-ends. They may come later if specific users with specific workloads need them.

## How to influence this

Open an issue or a feature request. A request from a real user outweighs anything on this page.
