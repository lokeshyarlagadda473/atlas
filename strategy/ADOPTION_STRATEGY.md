# Adoption strategy

*Companion documents: positioning `PRODUCT_POSITIONING.md`, release plan `V0.2.0_PLAN.md`, users `FIRST_100_USERS.md`, metrics `METRICS_DEFINITIONS.md`, timeline `ROADMAP_2028.md`.*

## The funnel, and what Atlas needs at each stage

| Stage | Signal | Current state (2026-11-27) | Biggest blocker | Fix |
|---|---|---|---|---|
| Discovery | people find Atlas | 0 stars, no topics, no homepage set, no articles | nobody knows it exists | GitHub metadata (today); articles after evidence |
| Activation | install + first own program | 0 independent users | FetchContent undocumented; no vcpkg | v0.2.0 items 1–2 |
| Retention | they use it again | unknown | no proven reason to choose Atlas | positioning + task-overhead fix |
| Expansion | they build real things with it | none | same | example apps; integrations |
| Community | they improve Atlas | 1 maintainer | no external contributors yet | `COMMUNITY_GROWTH.md` |

**Rule:** don't push discovery harder than activation can absorb. Each channel below opens only when the stage before it works.

## Channels

| Channel | Deliverables | Schedule | Success metric | Cost (owner time) |
|---|---|---|---|---|
| **GitHub presence** | Repo topics (`cpp20`, `parallel-computing`, `hpc`, `task-scheduler`, `sparse-matrix`, `reproducibility`), homepage set to the docs site, a pinned "Start here" discussion, a README that shows a 10-line example first, and the `evaluator-feedback` label | Dec 2026 (owner approval needed; these are public changes) | traffic referrers from topic search | 1 hour |
| **Documentation & search** | Pages that answer real search queries: "deterministic parallel reduction C++", "C++ work-stealing thread pool tutorial", "CG solver C++ example"; a FetchContent quick start | Dec 2026 – Feb 2027 | docs visits from search engines (GitHub Pages has no analytics; add only privacy-respecting, cookie-less analytics if the owner chooses, and disclose it) | 2–4 h per page |
| **Technical articles** | (1) "Bitwise-reproducible parallel reductions: design and cost", with real data; (2) "What we learned measuring our scheduler against oneTBB", an honest negative-result post; (3) "Fixing task-spawn overhead", after v0.2.0. Publish on the docs site first, then cross-post | #1 Feb 2027, #2 Mar 2027, #3 with v0.2.0 | independent users who cite the article as their source | 1–2 days each |
| **Open-source communities** | Answer questions where Atlas is relevant **without** linking unless it helps; one announcement post per major release in r/cpp or similar (follow each venue's self-promotion rules) | after ≥ 3 independent successes; then once per release | evaluator sign-ups per post | 2 h per post + same-day replies |
| **Package managers** | vcpkg port (v0.2.0); Conan only on demand | Feb – Apr 2027 | download events; activation success rate | 1 week + upstream review |
| **Universities** | An evaluation kit: reproducible E2 replication, a teaching lab (`EDUCATION_STRATEGY.md`), a one-page summary. Message: "here is a reproducible systems project and a concrete way your group could evaluate it", not "please support my project" | from Mar 2027, 2–3 personalised emails per month | research groups confirmed | 2 h per contact |
| **Integrations** | Small PRs or examples showing Atlas inside other open projects **only where it genuinely helps them**; never unsolicited drive-by PRs | after v0.2.0 | independent integrations | variable |
| **Education** | Self-paced Learning Track | modules from Mar 2027 | completed learners | see that document |
| **Contributor recruitment** | good-first-issue backlog, contributor call | continuous from Jan 2027 | external contributors | see `COMMUNITY_GROWTH.md` |

## Rules (non-negotiable)

- No mass or generic messages; every outreach message is personal and sent by the owner.
- No star requests or incentives tied to stars.
- No performance claims beyond what `reports/PERFORMANCE_REPORT.md` supports, always with machine and configuration.
- No organisation or person named as a user without written consent.
- Public-facing contact arrangements and outreach reviewed by a trusted adult where appropriate; no personal contact details in the repository.

## Resource reality

Everything above assumes one part-time maintainer (about 10 h/week). At that rate, the realistic plan is v0.2.0 by about end of March 2027, roughly two articles per quarter and 10–30 independent users by mid-2027. The moonshot numbers need either sustained viral discovery or several co-maintainers; see the assumptions in `ROADMAP_2028.md`.
