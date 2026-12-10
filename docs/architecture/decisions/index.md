# Architecture decision records

ADRs record significant design decisions, their context and their consequences. New ADRs are added by pull request and numbered sequentially. Accepted ADRs are not edited; superseding decisions get a new ADR.

| ADR | Title | Status |
|---|---|---|
| [0001](0001-component-libraries.md) | Component libraries with an acyclic dependency graph | Accepted |
| [0002](0002-lock-based-deques.md) | Lock-based work-stealing deques | Superseded by 0005 |
| [0003](0003-deterministic-reductions.md) | Thread-count-independent reduction partitioning | Accepted |
| [0004](0004-error-model.md) | Error model: exceptions, Result, status fields | Accepted |
| [0005](0005-chase-lev-deques.md) | Lock-free Chase–Lev deques for worker-spawned tasks | Accepted |

Template:

```markdown
# ADR-NNNN: Title
- Status: Proposed | Accepted | Superseded by ADR-XXXX
- Date: YYYY-MM-DD
## Context
## Decision
## Consequences
## Alternatives considered
```
