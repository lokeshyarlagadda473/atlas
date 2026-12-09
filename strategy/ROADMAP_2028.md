# Roadmap to March 2028

> **Monthly detail now lives in [`ecosystem/INTERNATIONAL_ROADMAP.md`](../ecosystem/INTERNATIONAL_ROADMAP.md)** (from 2026-12-08), including the decision gates. The assumptions below still apply.

The March 2028 targets are **moonshots chosen by the owner**, not forecasts. This document shows (1) a month-by-month plan, (2) checkpoints that tell us early whether the moonshot path is still alive, and (3) the assumptions each target needs. Definitions are in `METRICS_DEFINITIONS.md`. Starting point on 2026-11-27: every metric is **0**.

## Two tracks

- **Plan:** checkpoints a part-time maintainer can plausibly hit if Atlas proves useful. These are the numbers we manage against.
- **Moonshot path:** the trajectory needed to reach the March 2028 targets. If a quarter's actuals fall below the moonshot path by more than half, say so in that month's dashboard. Don't quietly move the goalposts.

## Work plan by month

| Month | Product / engineering | Adoption / community |
|---|---|---|
| Dec 2026 | FetchContent docs + CI job; coverage; API and support policy; root clean-up; GitHub topics and homepage (owner approval) | Send the first 5–8 evaluator invites; create the `evaluator-feedback` label |
| Jan 2027 | Fix P0/P1 from evaluator reports; profile the task scheduler | Reach 10 independent evaluators; publish `evaluation_summary.md` |
| Feb 2027 | Task-overhead fix; thread-safety and ownership guide; vcpkg overlay port | First announcement (if ≥ 3 independent successes); article #1 (reproducible reductions) |
| Mar 2027 | **v0.2.0** release; Learning Track modules 1–2 | Article #2 (honest scheduler comparison); first university contacts |
| Apr 2027 | vcpkg upstream PR; example app #1 | Stage 2 evaluators → 30; contributor call |
| May 2027 | Example app #2; perf-regression CI | First good-first-issue contributors |
| Jun 2027 | v0.2.x fixes; Learning modules 3–5; educator kit | First instructor pilot; E2 independent replication invited |
| Jul 2027 | v0.3.0 scope from user data (likely ILU/BiCGStab or float, per positioning B) | Article #3 |
| Aug 2027 | v0.3.0 development | Prepare for academic term: educator outreach |
| Sep 2027 | **v0.3.0**; Learning modules 6–7 | Stage 3 users → 100; course adoptions |
| Oct 2027 | Integrations support; Conan if requested | Nominate the first co-maintainer if one has emerged |
| Nov 2027 | v0.3.x | Second announcement wave tied to v0.3 |
| Dec 2027 | v0.4.0 planning; 1.0 API review starts | Annual adoption report |
| Jan 2028 | v0.4.0 development | University spring term outreach |
| Feb 2028 | **v0.4.0** (API freeze candidate) | — |
| Mar 2028 | Moonshot review | Publish the full verified metrics report, misses included |

## Checkpoints (cumulative unless noted)

| Metric | Mar 2027 plan | Sep 2027 plan | Mar 2028 plan | **Mar 2028 moonshot** | Moonshot path at Sep 2027 |
|---|---|---|---|---|---|
| Independent users | 10 | 100 | 400 | (supports all below) | 1,500 |
| Download events | 100 | 2,000 | 10,000 | **100,000** | 15,000 |
| Monthly active developers (in month) | 5 | 40 | 150 | **10,000** | 1,000 |
| GitHub stars | 30 | 500 | 2,000 | **20,000** | 3,000 |
| External contributors | 2 | 15 | 40 | **200** | 50 |
| Regular contributors | 0 | 3 | 8 | **75** | 15 |
| Verified organisations | 0 | 3 | 10 | **100** | 15 |
| University research groups | 0 | 2 | 6 | **30** | 6 |
| Independent integrations | 0 | 5 | 15 | **50** | 10 |
| Countries represented | 3 | 15 | 30 | **50** | 25 |
| Completed learners | 0 | 20 | 300 | **5,000** | 500 |

The plan numbers are judgement calls for a new single-maintainer C++ library with no institutional backing. They are not derived from data, and the first dashboard should replace them with numbers grounded in observed conversion rates.

## Assumptions each moonshot needs (and how realistic they are)

| Target | Required assumption | Assessment |
|---|---|---|
| 100k download events | ≈ 6,250/month on average for 16 months; realistically back-loaded, so > 15,000/month by early 2028. Needs a package-manager listing **and** inclusion as a dependency of popular projects (CI downloads dominate counts) | **Unsupported** today. Achievable only if a widely used project adopts Atlas |
| 10k MAD | A user base comparable to well-established C++ libraries after many years | **Very unlikely** by 2028; the most important metric, but it can't be forced |
| 20k stars | Repeated front-page attention on major developer forums | **Unlikely**; stars follow attention, not quality |
| 200 / 75 contributors | Several active co-maintainers reviewing PRs weekly | **Unsupported** with one maintainer; review capacity caps this |
| 100 organisations | Production use with written confirmation | **Very unlikely** pre-1.0; companies avoid unstable APIs |
| 30 research groups | Determinism or solver features that matter to research, plus outreach | **Possible but stretched**; most plausible of the large targets if positioning B works |
| 50 integrations | Many downstream projects | **Unlikely** before 1.0 |
| 50 countries | Broad global reach | Follows from the others |
| 5,000 learners | Adoption in large courses or a MOOC platform | **Unsupported** today |

**Bottom line:** on current evidence the moonshots are not reachable by March 2028. They should stay as direction, while decisions are driven by the plan checkpoints and above all by **returning developers**. 400 independent users and 150 monthly active developers who genuinely depend on Atlas would be a real success for a project of this size.

## Quarterly review questions

1. Are independent users returning (repeat use ≥ 14 days)? If not, stop promotion and fix usefulness.
2. Which positioning do users actually use? Update `PRODUCT_POSITIONING.md`.
3. Is maintainer time the bottleneck? If so, prioritise co-maintainer development over new features.
