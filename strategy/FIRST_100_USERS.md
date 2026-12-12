# First 100 independent users

*Builds on `docs/community/early_evaluators.md`, which defines the first 10. That definition is not changed here; this document extends it to stages 2 and 3.*

## Definitions (the only things that count)

| Term | Counts when | Evidence |
|---|---|---|
| **Successful install** | A person outside the team builds or installs Atlas on their own machine without hands-on help | evaluator report, or an issue or discussion post stating OS/compiler and success |
| **Successful first use** | The same person compiles **and runs** a program of their own that calls Atlas (a modified example is allowed if the change is real) | report, gist or repository link |
| **Repeat use** | The same person uses Atlas again **≥ 14 days** after first use, for a different program or a real project | follow-up form, a repository commit, or an issue tied to new work |
| **Independent user** | Successful install + successful first use, with status `independent` (not `assisted`) | evaluator log |

Not counted: stars, forks, page views, release downloads, clones, social-media reactions, people who only opened an issue without building.

## Stage 1: the first 10 (Dec 2026 – Jan 2027)

- **Recruit:** personal invitations only (kept privately in the owner's `atlas-outreach/` folder, outside the repository). Aim for 5–8 invitations per week until 10 have completed. Expect roughly 1 completion per 3 invitations; that ratio is an assumption to be replaced by measured data.
- **Mix:** ≥ 2 each on Linux, macOS and Windows; at least 3 who have never used CMake packages before (they find install friction).
- **No coaching.** Problems go to issues; anyone helped hands-on is logged as `assisted`.
- **Output:** `docs/community/evaluation_summary.md` with all results, including failures. It is published (with consent) before the public announcement.

## Stage 2: 10 → 30 (Feb – Apr 2027)

- **Channels:** the first public announcement (only after ≥ 3 independent successes), one or two targeted C++ community posts, instructors and student clubs, and evaluators' own referrals ("know one person who'd try this?").
- **Task:** keep the original evaluator task, plus *a workload of your choice* to learn what people actually build.
- **Repeat-use check:** a short follow-up at day 14 and day 30: "Did you use Atlas again? For what? If not, why not?"
- **Output:** use-case clustering that confirms or refutes the positioning in `PRODUCT_POSITIONING.md`.

## Stage 3: 30 → 100 (May – Sep 2027)

- **Requires:** v0.2.0 shipped (FetchContent documented, vcpkg available, task overhead fixed). Scaling recruitment before install friction is fixed burns goodwill.
- **Channels:** technical articles (`ADOPTION_STRATEGY.md`), university labs (`EDUCATION_STRATEGY.md`), the vcpkg listing, and good-first-issue contributors.
- **Self-service reporting:** the evaluator issue form becomes a general "I built something with Atlas" form, plus an optional `used-by` list (opt-in, with consent).

## Feedback handling

1. Every report gets a maintainer reply within **7 days** (2 days for blocking install problems).
2. Each problem is turned into an issue labelled `evaluator-feedback` (create this label; it doesn't exist yet) plus one of `install`, `docs`, `api`, `performance` or `bug`.
3. **Priority:** P0 = install blocked on a supported platform; P1 = wrong result, crash or data race; P2 = docs gap that cost > 30 minutes; P3 = API friction; P4 = feature request. P0 is fixed before any new outreach.
4. Every reported problem ends in a fix, an issue, or a written "won't do, because…".

## Converting users into contributors

- In the thank-you message, offer a specific small issue related to what that person hit.
- Keep 5–10 open `good first issue` items at all times, each with the files involved and acceptance criteria.
- Recognise contributors in `CHANGELOG.md` and the release notes (with consent).
- A contributor counts only after a merged, substantive PR (see `METRICS_DEFINITIONS.md`).

## Private evaluator log

Columns are defined in `evaluator_log.csv` (kept outside the repo): pseudonym, dates, channel, OS/compiler, status, time to first build, report link, consent to credit. Never commit names or contact details to the public repository.
