# First 30-day adoption plan (draft)

Day 0 is the day the owner makes the repository public and publishes v0.1.0. Before day 0 the owner decisions in `project/OWNER_DECISIONS.md` (items 1–6) must be made.

## Goals for the 30 days (measurable, set in advance)

| Goal | Measure | Target |
|---|---|---|
| Independent installs | evaluators meeting the definition in `docs/community/early_evaluators.md` | ≥ 5 by day 30 (10 by day 60) |
| Platform spread | evaluators per OS (Linux / macOS / Windows) | ≥ 1 each |
| Responsiveness | median time to first maintainer response on issues | ≤ 2 days |
| Install friction | blocking install problems open at day 30 | 0 |
| First outside contribution | merged PR from a non-founder | ≥ 1 (stretch) |

Stars, forks and page views are recorded but are **not** adoption measures.

## Week by week

**Week 0 (before day 0)**
- Owner decisions 1–6; repository public; branch protection and private vulnerability reporting on; v0.1.0 tagged and published from a green CI run.
- Re-run the install validation on a clean machine of each OS available to the owner.
- Create `good first issue` issues from `project/TASKS.md` (5–8 small, well-described issues).

**Week 1: personal network and evaluators**
- Invite 5–8 people personally (colleagues, classmates, instructors) to the evaluator program. No coaching; collect reports.
- Send 2–3 personalised university e-mails (`university_outreach_email.md`).
- Fix install blockers within 48 hours of being reported.

**Week 2: first fixes and transparency**
- Publish a short "what evaluators found" update in the repository discussions or README (counts, problems, fixes), including negative findings.
- Release v0.1.1 if install fixes accumulated.

**Week 3: public announcement**
- If ≥ 3 independent evaluators succeeded, post the announcement on one or two C++ channels (`outreach_channels.md`). Be available to answer questions the same day.
- Contributor call (`contributor_recruitment.md`) linked from the announcement.

**Week 4: consolidate**
- Write `docs/community/evaluation_summary.md` (interim) with all evaluator data to date.
- Re-prioritise v0.2.0 using evaluator reports and the measured performance gaps.
- Research-group outreach (`research_group_intro.md`) if E2 replication is ready to be asked for.

## Risks and responses

| Risk | Response |
|---|---|
| Nobody responds | widen personal outreach before any public channel; ask instructors for one student each |
| Install failures on untested platforms | treat as top priority; add the platform to CI if feasible |
| Negative performance comparisons from users | thank them, add their data to the report with their permission, keep the limitation visible |
| Maintainer time runs out | say so publicly, reduce scope (security fixes and install problems only) |
