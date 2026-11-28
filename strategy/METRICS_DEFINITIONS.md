# Metrics definitions and monthly dashboard

**Principles**
- Every number on the dashboard has one definition, written here *before* it is measured. Changing a definition requires a dated entry in the change log at the bottom, and past numbers are not silently recomputed.
- No default telemetry in the library. Any usage measurement is opt-in, documented and anonymous.
- Countries are counted only from information people volunteer (evaluator form, contributor profile they choose to share), never from IP addresses.

## Metric tiers

| Tier | Metrics | Meaning |
|---|---|---|
| **Reach** (vanity-prone) | download events, stars, views, countries | someone noticed |
| **Adoption** (what matters most) | independent users, monthly active developers, returning developers, organisations, research groups, integrations | someone depends on Atlas |
| **Community & education** | external and regular contributors, completed learners | the project can outlive one maintainer |

## The ten moonshot metrics

| Metric (Mar 2028 moonshot) | Exactly what counts | How it is verified | Leading indicator |
|---|---|---|---|
| **Installation/download events** (100,000+) | Sum of: GitHub release-asset downloads + vcpkg/Conan download counts where published + FetchContent is *not* countable. Reported as **events, not users** | GitHub API `releases/*/assets[].download_count`; package-manager stats | docs install-page visits |
| **Monthly active developers** (10,000) | Distinct people who, in a calendar month, did at least one of: opened an issue/PR/discussion about their own use, pushed to a public repository that depends on Atlas (dependency detected by `find_package(Atlas`, `FetchContent_Declare(atlas` or a vcpkg manifest), or answered the opt-in monthly check-in | GitHub code search + API (public only); check-in responses | returning developers |
| **GitHub stars** (20,000) | `stargazers_count`. Reach only; never presented as users | GitHub API | traffic referrers |
| **External contributors** (200) | Distinct non-maintainer people with ≥ 1 **merged, substantive** PR (code, tests, or docs > typo fixes); bots excluded | `git log` / GitHub API, reviewed manually | open PRs from new people |
| **Regular contributors** (75) | External contributors with merged PRs in **≥ 3 distinct months within a rolling 12 months** | same | second-PR rate |
| **Verified organisations** (100) | Companies, labs or non-profits that **confirmed in writing** that they use Atlas, and agreed to be counted (named publicly only with explicit consent) | stored confirmation (private) | evaluator reports with an organisation context |
| **University research groups** (30) | Research groups (not courses) that used Atlas in research work and confirmed it; a citation of `CITATION.cff` with use also counts | confirmation or publication | E2 replication requests answered |
| **Independent integrations** (50) | Public projects not written by Atlas maintainers that depend on Atlas in their build and do something beyond an example | dependency detection above + manual review | first-use programs that become repositories |
| **Countries represented** (50) | Countries volunteered by independent users, contributors or learners (one count per country) | self-reported field in forms | — |
| **Completed educational learners** (5,000) | People who submitted a completed Learning Track project that passes its automated tests (or an instructor confirmed completion, as an aggregate count) | autograder submissions / instructor-reported counts | module 1 completions |

## Supporting operational metrics

| Metric | Definition | Source |
|---|---|---|
| Independent users (cumulative) | see `FIRST_100_USERS.md` | evaluator log |
| Returning developers | independent users with repeat use ≥ 14 days after first use | follow-up form |
| Time to first success | median minutes from clone to first own program running, as self-reported | evaluator reports |
| Install failure rate | P0 install issues ÷ install attempts reported | issues |
| Issue response time | median hours to first maintainer response | GitHub API |
| Issue resolution time | median days to close for `bug` and `install` issues | GitHub API |
| Release quality | CI pass rate on `main`; open P0/P1 count at release | Actions API |
| Benchmark regressions | instances slower than the previous release beyond the noise threshold | `scripts/benchmark/compare.py` |

## Monthly dashboard format (`reports/adoption/YYYY-MM.md`)

```
| Metric | This month | Last month | Cumulative | Checkpoint target | Status |
```
One row per metric above, in tier order (adoption first). Below the table: what moved, what didn't, and any definition changes. Numbers are collected by a script (`scripts/metrics/collect.py`, to be written) from the GitHub API, plus the private evaluator log, which contributes counts only.

## Change log of definitions

- 2026-11-27: initial definitions.
