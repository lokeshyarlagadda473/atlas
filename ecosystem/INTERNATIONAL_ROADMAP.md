# International roadmap: December 2026 to March 2028

*Replaces the quarterly detail in `strategy/ROADMAP_2028.md` with a monthly plan; that document's assumptions still apply. **Operating milestones** are things the project controls and commits to attempt. **Checkpoints** are adoption numbers to aim for: they are revised every month from real data and are not forecasts. **Moonshots** (March 2028) are aspirations, and are not expected on a straight line.*

Starting point (2026-12-07): v0.1.0 public; 0 independent users, 0 contributors, 0 integrations, 0 learners. One maintainer (a student, about 10 h/week) and no co-maintainers.

## Decision gates (these change the plan)

| Gate | Date | Question | If yes | If no |
|---|---|---|---|---|
| **G1 Task overhead** | investigation closes **2027-01-31**; decision by **2027-02-28** | Is fork-join within 2× of oneTBB at 8 threads in `atlas-compare`, with no regression elsewhere? | ship the fix in v0.2.0 | ship v0.2.0 with the measured limitation documented; position the runtime on coarse-grained work (≥ 50 µs per task); move the redesign to v0.3 |
| **G2 First users** | 2027-01-31 | ≥ 3 independent successes and no open P0? | start cohort 2 and the first public post | no public promotion; fix install and docs; re-run with new evaluators |
| **G3 Value proposition** | 2027-04-30 | Do ≥ 30% of evaluators who used Atlas again name determinism or reproducibility as a reason? | keep "reproducible parallel toolkit" as the lead message | lead with "small, composable C++20 runtime and solvers"; determinism becomes an option |
| **G4 Education** | 2027-06-30 | Did a module-2 pilot complete with ≥ 70% completion and "would use again" from the educator? | build modules 1, 6, 3 | rework module 2 before building more |
| **G5 Scale** | 2027-09-30 | ≥ 30 independent users and ≥ 3 returning? | scale outreach (cohort 3, articles, educator networks) | stay in "find fit" mode; interview non-returners |
| **G6 v1.0 readiness** | 2028-01-31 | the readiness criteria in §3 | plan v1.0.0 | stay on 0.x |

## Month-by-month plan

| Month | Product / technical | Adoption and community | Research / education / distribution | Checkpoints (cumulative, revisable) |
|---|---|---|---|---|
| **Dec 2026** | Linux `perf` profile of the task overhead (CI job); clean-room FetchContent test; 10-minute quickstart; limitations and comparison page; public roadmap page *(the docs pages need approval)* | send the thank-you replies; GitHub topics, homepage and label *(approval)*; recruit evaluators 1–10 | 10–15 research prospects researched (not contacted); Academy module 2 outline | 3 evaluators invited; baseline recorded |
| **Jan 2027** | overhead redesign spike (time-boxed to Jan 31); thread-safety guide draft; tests for the solver failure paths, cancellation skip paths and `Arena` move assignment | evaluators complete; triage within 2 days; **G2** | first 4–6 research contacts (advice or evaluation offers) | 10 invited · 3–5 independent users |
| **Feb 2027** | **G1 decision**; vcpkg overlay port + CI; issue templates refreshed | fix P0–P2 from cohort 1; publish the evaluation report *(approval)*; first community post as a technical story *(approval)* | module 2 built + autograder; pilot with the owner's school club | 8 independent users · 1 external contributor |
| **Mar 2027** | **v0.2.0** release (gates in `strategy/V0.2.0_PLAN.md`); upstream vcpkg PR opened | cohort 2 starts; day-14 and day-30 follow-ups | article 1, "Deterministic parallel reductions: design and cost" (with the expert counter-view) | 10–12 independent users · 100 install events · 2 contributors |
| **Apr 2027** | fixes from cohort 2; benchmark-regression CI | 5–10 `good first issue` items kept open; **G3** | module 1 built; 2 instructor contacts | 15 users · 3 contributors · 2 returning |
| **May 2027** | v0.2.x; API stability subset proposed from real usage | referrals from evaluators | module 6 built; first RSE evaluations | 20 users · 1 research-group evaluation |
| **Jun 2027** | v0.3 scope decided from user requests only | first co-maintainer conversations (only with people who have contributed) | **G4**; summer workshop kit | 25 users · 5 contributors · 1–2 integrations · 300 install events · 30 learners |
| **Jul 2027** | v0.3 work (likely: scheduler redesign if G1 said no; solver or graph gaps users asked for) | contributor guide and issue-triage rotation | article 2, "What we learned measuring our scheduler against oneTBB" | 30 users |
| **Aug 2027** | **v0.3.0** (if ready) | "I built something with Atlas" self-service form | instructor kit ready for the autumn term; modules 3–4 | 35 users · 3 integrations |
| **Sep 2027** | stabilisation | **G5**; cohort 3 if passed | autumn-term instructor pilots (2–3 courses); research-prospect list at 60+ groups | 40 users · 5 returning · 8 contributors · 1,000 install events · 2 research groups |
| **Oct 2027** | v0.4 scope: Conan if requested, interop adapters if requested | first regular contributor (3 months active) | modules 5, 7 | 50 users · 5 orgs |
| **Nov 2027** | v0.4 work; cross-platform performance report from volunteers' machines | module ownership offered to proven contributors | conference talk proposal (C++ or HPC student track) *(approval)* | 60 users |
| **Dec 2027** | **v0.4.0** | annual transparency report *(approval)* | module 8 capstone; second-term pilots | 75 users · 5 integrations · 10 contributors · 50 learners · 3 research groups · 5,000 install events |
| **Jan 2028** | **G6** v1.0 readiness review | grow only the channels that produced returning users | expand only educator channels that completed pilots | 90 users |
| **Feb 2028** | v1.0.0 RC **only if G6 passed**; otherwise v0.5 | — | — | 100 users |
| **Mar 2028** | v1.0.0 or v0.5 | moonshot review: what was achieved, what was not, and why | — | report against all ten moonshots |

## §3 v1.0.0 readiness criteria (G6)

Core API unchanged for ≥ 2 minor releases; ≥ 3 independent projects depend on it; at least one maintainer besides the owner can review and release; all tested platforms green; complete documentation of the stable API; evaluators validated the core use cases.

## Operating milestones vs moonshots (March 2028)

| Measure | Realistic operating milestone | Moonshot |
|---|---|---|
| Install events | 5,000–20,000 | 100,000+ |
| Monthly active developers | 50–200 | 10,000 |
| Stars | 300–2,000 | 20,000 |
| External contributors | 10–30 | 200 |
| Regular contributors | 2–5 | 75 |
| Verified organisations | 5–15 | 100 |
| Research groups | 3–5 | 30 |
| Independent integrations | 5–10 | 50 |
| Countries | 10–25 | 50 |
| Completed learners | 50–300 | 5,000 |

The moonshots need something this plan cannot schedule: a breakout article or talk, adoption in large courses, or a widely used project depending on Atlas. The plan's job is to make those possible and to notice quickly if they happen.

## Risks and dependencies

| Risk | Likelihood | Effect | Mitigation |
|---|---|---|---|
| Owner time (school, exams) | high | everything slips | 10 h/week plan; protect school and sleep; cut scope, not quality |
| Bus factor 1 | certain today | project stalls | recruit co-maintainers from proven contributors from mid-2027 |
| Task overhead unfixable without a redesign | medium | weak runtime pitch | G1 time box; reposition to coarse-grained work and solvers |
| Determinism not valued by users | medium (one expert already said so) | positioning fails | G3; test with users; be willing to change the lead message |
| Evaluators don't return | medium | no MAD growth | interview non-returners; usefulness before outreach |
| Noisy laptop benchmarks | high | wrong decisions | Linux CI profiling; interleaved A/B; no claims from laptop numbers |
| Outreach seen as spam | low with these rules | reputation damage | caps, personalisation, adult review |
| Safety and privacy of a minor owner | ongoing | — | no personal contact details published; adult review; no financial programme |
