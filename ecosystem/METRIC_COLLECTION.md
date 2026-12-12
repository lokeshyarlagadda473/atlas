# Metric collection

**Definitions** are in [`strategy/METRICS_DEFINITIONS.md`](../strategy/METRICS_DEFINITIONS.md) and are not repeated or changed here. This document covers **collection**: where each number comes from, what evidence must exist before it counts, who records it, and how privacy is protected.

## 1. Rules

1. **No evidence, no count.** Every counted unit has a stored evidence item (a report, an issue link, a written confirmation, an autograder result). The evidence ID is recorded next to the count.
2. **Machines are not people.** CI runs, mirrors, bots, Dependabot, crawlers, release-download counters and clone counts are *reach* numbers. They are never added to user, developer or organisation counts.
3. **No inference.** Downloads are never converted into "estimated users". The dashboard shows events and people in separate columns.
4. **Voluntary and minimal.** People are counted from what they choose to report. Atlas contains **no telemetry**. Country is self-reported, never derived from IP addresses. Free-text personal data is not collected.
5. **Private details stay private.** The private tracker (outside the repository) holds pseudonyms, dates, evidence links and consent flags. The public dashboard shows **aggregate counts only**. A person or organisation is named publicly only with explicit written consent, stored in the tracker.
6. **Definitions are frozen while measuring.** A change of definition gets a dated entry in the definitions change log; past months are not silently recomputed.

## 2. Collection table

| Metric | Unit | Evidence required before counting | Source | Recorded in | Who | When |
|---|---|---|---|---|---|---|
| Evaluators invited | person | invitation sent by the owner | owner's sent mail | private tracker `evaluators` | owner | at send |
| Successful install | person | evaluator report or public issue stating OS, compiler and success | report / issue | `evaluators.install_ok` + evidence ID | maintainer | at triage |
| First successful example | person | a report with the output of their own (modified) program, or a link to it | report / gist / repo | `evaluators.first_use_ok` | maintainer | at triage |
| Independent user | person | install + first use, with status `independent` (no hands-on help) | as above | `evaluators.status` | maintainer | at triage |
| Repeat use | person | ≥ 14 days after first use: follow-up answer naming the new use, or a commit or issue tied to new work | day-14 and day-30 follow-up form | `evaluators.repeat_use` | maintainer | day 14 / 30 |
| Monthly active developer | person-month | one of the qualifying activities in the definitions, within the calendar month | GitHub search and API (public), check-in form | `activity` sheet | collection script + review | monthly |
| External contributor | person | ≥ 1 merged substantive PR (not typo-only, not bot) | `git log` / API, manual review | `contributors` sheet | maintainer | monthly |
| Regular contributor | person | merged PRs in ≥ 3 distinct months within a rolling 12 | same | `contributors` sheet (derived) | script | monthly |
| Verified organisation | org | written confirmation of use **and** consent to be counted | e-mail or issue (stored privately) | `organisations` sheet | owner | on receipt |
| Research group | group | confirmation of Atlas use in research, or a publication that uses it | e-mail / publication | `research_groups` sheet | owner | on receipt |
| Independent integration | repo | public repo, not written by maintainers, that depends on Atlas in its build and does more than an example; manually reviewed | dependency search + review | `integrations` sheet | maintainer | monthly |
| Educator | person | the educator confirms they used Atlas material with learners (a course, lab, club or workshop) | educator pilot report | `educators` sheet | owner | per term |
| Learner (completed) | person | passed the module's automated tests, or an aggregate count confirmed by the instructor | autograder result / instructor report | `learners` sheet (counts only) | maintainer | per term |
| Country | country | self-reported in a form by a counted person | forms | derived from the sheets | script | monthly |
| Download events (reach) | event | GitHub release-asset `download_count`; package-manager statistics where published | APIs | `reach` sheet | script | monthly |
| Stars, forks, views (reach) | count | GitHub API / traffic API (14-day window: collect at least every 14 days) | APIs | `reach` sheet | script | every 2 weeks |

**Known gaps (stated, not hidden).** FetchContent and source builds are invisible. GitHub traffic data is kept for only 14 days. vcpkg publishes no per-port download counts. These gaps mean real adoption may be under-counted. That is acceptable; over-counting is not.

## 3. The private tracker

Kept in the owner's private `atlas-outreach/` folder, outside the repository (never committed):

| File | Contents |
|---|---|
| `evaluator_log.csv` | already exists; one row per evaluator or expert contact |
| `prospects.csv` | research, RSE, educator and integration prospects (columns from `templates/research_prospect.md`) |
| `ledger.csv` | one row per counted unit: metric, pseudonym or org label, date, evidence ID, consent-to-name (y/n) |

Evidence files such as reports and confirmations are stored beside the tracker as `evidence/<ID>.*`.

## 4. Baseline (true starting point)

Recorded 2026-12-07, from the GitHub API and the private log:

| Metric | Value | Notes |
|---|---|---|
| Independent users | 0 | |
| Evaluators invited (install task) | 0 | the five expert e-mails asked for advice, not an install |
| Expert contacts | 5 sent, 2 replies | advice only; not users |
| External contributors | 0 | |
| Organisations, research groups, integrations, educators, learners | 0 | |
| Countries (counted people) | 0 | |
| Stars / forks / watchers | 0 / 0 / 0 | |
| Release download events | 1 per asset | almost certainly the maintainer's own checks |
| Clones (14 days) | 572 from 60 sources | CI; **not** users |
| Page views (14 days) | 3 from 1 visitor | probably the owner |

## 5. The collection script (to be written; small)

`scripts/metrics/collect.py`: reads the GitHub API (stars, release downloads, traffic, merged PRs by non-maintainers, dependency code search) and the private `ledger.csv` (counts only). It writes `reports/adoption/YYYY-MM.md` in the dashboard format. It never writes names. It is run manually by the owner once a month, and the output is reviewed before anything is published.
