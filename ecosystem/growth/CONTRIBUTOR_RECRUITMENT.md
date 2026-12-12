# Contributor recruitment

**Targets:** 2 external contributors by 2026-12-31, 5 by 2027-01-31, 15 by 2027-03-31, and 200 by March 2028 (aspirational). Current count: **0**.

**An external contributor** is a person other than the owner with at least one **merged, substantive** pull request. Substantive means code, tests, docs of more than about 20 meaningful lines, or a packaging recipe. Typo fixes are welcome but don't count toward the target.

## Five tracks

| Track | Examples | Reviewer |
|---|---|---|
| Runtime | Scheduling, tasks, performance, concurrency tests | Owner |
| Compute | Solvers, sparse formats, numerical correctness | Owner |
| Graph | Algorithms, formats, test datasets | Owner |
| Documentation | Tutorials, API guides, examples, labs | Owner |
| Ecosystem | Packaging (vcpkg, Conan, Spack), CI, platforms | Owner |

## Good-first-issue criteria (all must hold)

1. Completable in under 4 hours by someone new to the codebase.
2. Touches at most 3 files, all named in the issue.
3. Has explicit acceptance criteria and names the test to add or change.
4. Needs no design decision from the owner (any decision is already made in the issue).
5. Doesn't touch lock-free or memory-ordering code.
6. Is labelled `good first issue` plus a track label.

Issues that fail criterion 4 or 5 are labelled `help wanted` instead.

## Issue format

Every issue states:
- **Problem** and **why it matters**.
- **Files**.
- **Expected behavior**.
- **Acceptance criteria**.
- **Tests required**.
- **Newcomer-suitable?** (yes/no).

The 30 proposals are in [CONTRIBUTOR_ISSUES.md](CONTRIBUTOR_ISSUES.md). The owner opens them; none have been opened yet.

## Responding to contributors

- Acknowledge within 48 hours, and review within 5 days.
- Thank people specifically, and explain any requested change.
- If a PR can't be accepted, say why kindly and suggest what could be.
- All contributions go through CI (format, tidy, sanitizers) and the licence terms in `CONTRIBUTING.md` (Apache-2.0, inbound = outbound, no CLA).

## Recognition policy

- Every merged contributor is listed in the release notes, with their chosen name or handle, or anonymously.
- A `CONTRIBUTORS.md` file (to be created with the first external contributor) lists people who have opted in.
- Substantial work is credited in the relevant docs page or ADR.
- No titles or badges are given for interest alone.

## Module ownership and maintainer development

| Stage | Requirement | Privileges |
|---|---|---|
| Contributor | 1 merged PR | Credit |
| Regular contributor | 5+ merged substantive PRs over 3+ months, in good standing | Asked for reviews (non-binding); triage permission if they want it |
| Module reviewer | Sustained quality in one module for 6+ months, plus owner approval | Approving reviews on that module; the owner still merges |
| Module maintainer | 12+ months, demonstrated judgment, plus owner and trusted-adult approval | Write access scoped by CODEOWNERS; branch protection stays on |

Write access, release rights and repository settings remain with the owner until v1.0 governance is decided. Nobody gets privileges for asking.

## Safety

- All collaboration happens in public GitHub threads.
- The owner doesn't share personal contact details, and moves no conversation to private channels without a trusted adult's knowledge.
