# Atlas 100 — First Independent Developers Program

**Goal:** 100 developers who, independently of the owner, install Atlas, build it, and complete the [evaluation task](EVALUATION_TASK.md) or a real workload.
**Current count (2026-12-11):** 0.

## Definition of "activated"

A developer counts as **activated** only when all of these hold:

1. They are not the owner and not acting on the owner's machine or instructions in real time. Answering their questions afterwards is fine.
2. They installed Atlas themselves, via FetchContent, vcpkg or a source build.
3. They ran the evaluation task or their own program to completion.
4. They told us, through the feedback form, an evaluator-report issue or a message, and gave at least their platform and compiler.

These do **not** count: a star, a clone, a download, a site visit, someone who replied "looks cool", or the owner's friends watching the owner run it.

## Targets by channel (desired, not forecasts)

| Channel | Target activated | Where | First move |
|---|---|---|---|
| C++ communities | 25 | r/cpp, r/cpp_questions, isocpp.org, Lobsters, C++ Discords | A technical discussion post (see [DEVELOPER_COMMUNITIES.md](DEVELOPER_COMMUNITIES.md)), never a "please star" post |
| University students and clubs | 20 | Systems and HPC clubs, CS societies | The self-paced lab ([EDUCATOR_PROSPECTS.md](EDUCATOR_PROSPECTS.md)) |
| Research software engineers | 15 | US-RSE Slack, Society of RSE (UK), BSSw.io | A BSSw.io article on reproducible reductions plus an evaluation offer |
| Parallel-computing developers | 15 | Runtime and scheduling communities, project discussion boards | One specific technical question per contact |
| Educators | 10 | Instructors of parallel-programming courses | Offer a ready-made lab exercise |
| Open-source contributors | 10 | `good first issue` hunters | The 30 issues in [CONTRIBUTOR_ISSUES.md](CONTRIBUTOR_ISSUES.md) |
| Referrals | 5 | Existing evaluators and contacts | "Do you know one person who writes C++?" |

## Schedule

| Deadline | Activated | External contributors | Research groups evaluating |
|---|---|---|---|
| 2026-12-31 | 10 | 2 | 1 |
| 2027-01-31 | 30 | 5 | 3 |
| 2027-02-28 | 60 | 10 | 5 |
| 2027-03-31 | 100 | 15 | 8 |

**Decision rule:** if fewer than 10 people are activated by 2027-01-15 despite more than 60 meaningful invitations, **stop scaling outreach**. Investigate, in this order:
1. Installation failures (see the tracker's `install_status` column).
2. The pitch: did people understand why Atlas exists?
3. The audience: were the people invited right for Atlas?

## Funnel (measured, not assumed)

```
discovered (prospect researched) → invited/interacted → interested (said yes)
    → started install → activated → returned (repeat use within 30 days)
```

Record every stage in the private tracker. Conversion between stages is **measured**. Report it monthly in the [growth report](MONTHLY_GROWTH_REPORT_TEMPLATE.md).

## Weekly cadence (a sustainable default, adjust to school)

| Activity | Weekly target |
|---|---|
| New prospects researched | 40 |
| Personalized first contacts (adult-reviewed) | 20 |
| Community contributions (answers, discussions; not self-promotion) | 5 |
| Technical article | 1 |
| Evaluator invitations | 10 |
| New contributor issues opened | 3 |
| Demo-application milestone | 1 |

A meaningful conversation beats hitting a count. During holidays, expect slow replies and do not chase.

## Message principles

- One specific, relevant technical point per message. Reference the person's own public work.
- Ask for feedback or a 30-minute evaluation, never for promotion or stars.
- Close warmly. Offer to share what you learn and to stay in touch. Never write "no expectations beyond that".
- Disclose what Atlas is: a young, single-maintainer project with measured limitations. Link `docs/known_limitations.md`.
- Ask for a star only after someone has evaluated Atlas, and only as optional feedback.

## Safety and privacy

- A trusted adult reviews outreach and any arrangement with someone the owner doesn't know.
- Use only public professional contact routes. Do not scrape.
- Collect the minimum data (see the tracker template). Quote feedback publicly only with explicit permission.

## The first 30 recruitment opportunities

These are categories and venues, not named people. Named contacts go only in the private tracker.

| # | Opportunity | Channel | Why it could convert | Ask |
|---|---|---|---|---|
| 1–3 | Owner's CS/programming teachers (2–3 people) | Referral | Already trust the owner; can point students to Atlas | Do the task themselves, or forward it to one C++ student |
| 4–8 | Classmates and programming-club members who know C++ (5) | Students | Low friction; good test of whether newcomers can follow the docs | Evaluation task |
| 9–10 | The two experts who already replied (private log) | Referral | Engaged experts | When v0.2.0 ships: share the results; ask whether one person in their group or course might try the task |
| 11–13 | The three researchers contacted on Dec 9 (private log) | Research | Topical overlap | Follow up Dec 23 only if they haven't replied; offer the evaluation, never press |
| 14 | US-RSE Slack: an appropriate channel | RSE | Audience cares about reproducibility | Question post about deterministic reductions; evaluation offer |
| 15 | Society of RSE (UK) Slack | RSE | Same | Same |
| 16 | BSSw.io blog PR (article 3) | RSE | Read by scientific-software developers; editorial review adds credibility | Article ends with the evaluation link |
| 17 | r/cpp (article 2) | C++ community | The engineering story is interesting in its own right | Discussion; evaluation link in the article |
| 18 | r/cpp_questions (answering) | C++ community | Help first; credibility | None: just answer well |
| 19 | isocpp.org article suggestion (article 2) | C++ community | Large readership if accepted | — |
| 20 | Local or online C++ user group (meetup) | C++ community | Lightning-talk slots; friendly audiences | 5-minute talk plus the evaluation task |
| 21–22 | 2 university systems or HPC clubs (from public club directories) | Students | Clubs look for projects | Two members do Lab 1 |
| 23 | A student cluster competition team (SC/ISC participant universities) | Students | HPC-minded students | Benchmark Atlas on their hardware |
| 24 | 1 instructor of a public parallel-programming course using C++ | Educator | The lab fits their syllabus | Review Lab 1 |
| 25 | HPC Carpentry community | Educator | Lessons need examples | Propose a short episode |
| 26 | Taskflow GitHub Discussions (design question, not promotion) | Parallel devs | Scheduler-literate audience | A specific question comparing approaches |
| 27 | Kokkos or RAJA community Slack or Discussions (if public) | Parallel devs | Same | Same |
| 28 | `good first issue` aggregators (e.g. goodfirstissue.dev; check their criteria) | Contributors | Contributors become users | List once 10+ GFI issues are open |
| 29 | GitHub "atlas-starter" template | Contributors / devs | Zero-friction start | — |
| 30 | Compiler Explorer library request | Devs | Try without installing | After v0.2.0 |
