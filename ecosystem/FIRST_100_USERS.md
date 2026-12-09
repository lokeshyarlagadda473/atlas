# First 100 users: operating procedure

*Definitions and stage targets are in [`strategy/FIRST_100_USERS.md`](../strategy/FIRST_100_USERS.md) and [`docs/community/early_evaluators.md`](../docs/community/early_evaluators.md). This document is the procedure that runs them. Status on 2026-12-08: **0 independent users, 0 evaluators invited.***

## 1. Recruitment plan

### Cohort 1 (December 2026 to January 2027): 10 evaluators

| Slot | Profile | Count | Where the owner can find them (people the owner can genuinely reach) |
|---|---|---|---|
| A | C++ developers (any field) | 3 | people the owner knows from school, competitions, internships or online C++ communities where the owner already participates |
| B | Developers interested in parallel programming | 2 | HPC or C++ Discord or forum regulars the owner has spoken with; local university club members |
| C | University students in CS or scientific computing | 2 | a university C++, HPC or robotics club; older students the owner knows |
| D | Educators or researchers | 2 | a CS teacher; a university instructor or research software engineer reached via `UNIVERSITY_OUTREACH.md` |
| E | Complete outsider (never seen Atlas, no relation to the work) | 1 | a referral from someone in slots A–D |

**Platform mix required:** at least 2 Windows, 2 Linux and 2 macOS. At least 3 people who have never consumed a CMake package before, because they reveal install friction.

**Selection rule:** choose people likely to report problems honestly, not people likely to praise the project. Personal acquaintances are fine as evaluators, but they are marked `relationship=known` in the tracker so the report can say so.

**Pace:** 5–8 personal invitations per week until 10 have completed. Expect about 1 completion per 3 invitations; that ratio is an assumption, to be replaced by measured data after the first 10 invitations.

### Cohort 2 (February to April 2027): 10 → 30

Starts **only after ≥ 3 independent successes and all P0 install issues are fixed**. Channels: evaluator referrals ("do you know one person who would try this?"), one or two community posts written as a technical story (see `INTERNATIONAL_ROADMAP.md`), educator pilots and student clubs.

### Cohort 3 (May to September 2027): 30 → 100

Starts after v0.2.0 ships (vcpkg available, the task-overhead decision made). Channels: technical articles, the vcpkg listing, Academy pilots, research-group evaluations and the self-service "I built something with Atlas" issue form.

## 2. Invitation

Use the invitation versions in the private `atlas-outreach/evaluator_invites.md`. Every invitation:

- is personal (one sentence on why this person),
- states the time needed (about 60–90 minutes for the standard task below),
- says that critical feedback is the goal and that there is no obligation,
- links the evaluator guide (`templates/evaluation_task.md`) and the repository,
- **does not offer help during the first attempt.**

## 3. Onboarding guide (what the evaluator receives)

Only the link to [`templates/evaluation_task.md`](templates/evaluation_task.md). It is self-contained and covers Windows, Linux and macOS. The evaluator is **not** coached. If they get stuck, they write down where and why, try for up to 30 more minutes, and then report. A stuck evaluator is a finding, not a failure.

## 4. The standard evaluation task

Defined in full in [`templates/evaluation_task.md`](templates/evaluation_task.md). Summary:

| Step | What the evaluator does | Time recorded |
|---|---|---|
| 1 Find | Locate Atlas from the link or by searching; note how | — |
| 2 Install | Create an empty CMake project that pulls Atlas v0.1.0 with FetchContent (or a source build + `find_package`) | minutes to configure |
| 3 Build an example | Build and run the provided `main.cpp` | **time to first successful build** |
| 4 Modify | Do one of three small changes (parallel reduction, CG solve, or BFS) | **time to first useful output** |
| 5 Report | Fill in the feedback form | — |

## 5. Feedback intake

Feedback arrives through [`templates/evaluator_feedback.md`](templates/evaluator_feedback.md), either as a GitHub issue (form `evaluator_report.yml`) or as a private reply. Each report is logged within 2 days in `evaluator_log.csv`: pseudonym, OS, compiler, status (`independent` / `assisted` / `incomplete`), time to first build, time to first useful output, would-use-again (`yes` / `maybe` / `no`), and the reason.

## 6. Issue prioritisation

Every problem in a report becomes one issue labelled `evaluator-feedback` (the label must be created; this needs owner approval) plus a type label.

| Priority | Meaning | Response | Rule |
|---|---|---|---|
| **P0** | Install or build blocked on a supported platform | fix within 7 days | **no new invitations while a P0 is open** |
| **P1** | Wrong result, crash, hang, data race | fix before the next release | — |
| **P2** | Docs gap that cost the evaluator > 30 minutes | fix within 14 days | — |
| **P3** | API friction or a confusing name | batch for the next minor release | needs ≥ 2 reports, or 1 clear one |
| **P4** | Feature request | record and cluster | built only if ≥ 3 independent people ask, or it fits the roadmap |

**Ranking within a priority:** number of evaluators affected × severity (the time lost). Ties go to whatever blocks Windows users, because Windows was the least-tested evaluator platform in CI-only validation.

## 7. From feedback to improvement

1. **Within 2 days:** log the report, thank the evaluator, and open the issues.
2. **Weekly** (see `MONTHLY_OPERATIONS.md`): re-rank open `evaluator-feedback` issues and fix the P0 and P1 items first.
3. When an issue is fixed, reply to the evaluator, ask whether the fix works for them, and offer a related `good first issue` if they seem interested.
4. **Every reported problem ends** in a merged fix, an open issue with a milestone, or a written "won't do, because…". There is no fourth outcome.
5. **Day 14 and day 30:** send the repeat-use follow-up (`templates/repeat_use_followup.md`).

## 8. Public report

After 10 independent evaluators, or 60 days, whichever comes first: publish `docs/community/evaluation_summary.md` from [`templates/public_evaluation_report.md`](templates/public_evaluation_report.md). It reports counts by status, platforms, median times, every problem class and what was done about it, and what remains unresolved. Failures are reported as prominently as successes. Individual quotes appear only with written consent, and the report contains no names unless the person asked to be credited. **Publishing it is a public change: the owner approves it first.**
