# Early evaluator program (first 10 independent developers)

Atlas v0.1.0 has been built and tested by its founding team and by CI, but **no one outside that team has installed or used it yet**. This program exists to find out, honestly, whether a developer who has never seen Atlas can get it working and finds it useful.

## Goal

Ten developers who are **not part of the original development team** each independently:

1. discover Atlas (through any channel),
2. install it,
3. build it and run its tests,
4. run the examples,
5. use at least one module in a small program of their own,
6. evaluate the documentation,
7. report bugs or usability problems, and
8. optionally submit a contribution.

## Who counts as an evaluator

A **meaningful evaluator** is a person who:

- is not a member of the founding/development team and did not receive hands-on help from it during installation (answering a question in a public issue is fine; a screen-sharing session that fixes their build is not, and is recorded as *assisted*),
- built Atlas from source or installed it into a prefix **on their own machine**,
- ran at least one example **and** compiled at least one program of their own against Atlas (the consumer project in `examples/consumer` is acceptable as a starting point only if they changed it to do something of their own), and
- submitted a completed feedback report ([developer_feedback.md](developer_feedback.md)).

The following do **not** count, alone or together: starring or forking the repository, visiting the website or docs, downloading a release archive, opening an issue without having built Atlas, or a team member installing Atlas on someone else's behalf.

Each evaluator is recorded as **independent**, **assisted** or **incomplete**. Only *independent* evaluators count toward the 10. Records are kept in the evaluator log (below) with the evaluator's consent; nobody is named publicly without explicit permission.

## What we ask of an evaluator (about 2–4 hours)

| Step | Task | Guide |
|---|---|---|
| 1 | Read the README and the project overview; decide whether Atlas sounds relevant to you | `README.md` |
| 2 | Install prerequisites and build from a fresh clone | [installation_validation.md](installation_validation.md) |
| 3 | Run the test suite and the examples; note anything that fails | [installation_validation.md](installation_validation.md) |
| 4 | Install Atlas into a prefix and build `examples/consumer` against it | [installation_validation.md](installation_validation.md) |
| 5 | Write a small program of your own that uses one module (runtime, memory, compute, graph or profiling) | tutorials in `docs/tutorials/` |
| 6 | Fill in the feedback report | [developer_feedback.md](developer_feedback.md) |
| 7 | (Optional) Fix something: a doc problem, a test, a small bug | [first_contributions.md](first_contributions.md) |

Please time each step roughly. "It took 40 minutes because X" is the most useful sentence you can write.

## What evaluators get

- Credit in the release notes and `AUTHORS.md` **only if they ask for it**.
- Direct influence on v0.2.0 priorities: every report is read and answered, and each problem gets either a fix, an issue, or a written reason why not.
- No obligation to continue using Atlas, and no expectation of positive feedback. A report saying "this was not useful to me, because…" is as valuable as a positive one.

## How the program is run (for maintainers)

1. **Recruit** through the channels in `launch/outreach_channels.md`, only after the owner approves outreach (see `project/OWNER_DECISIONS.md`). Aim for diversity of OS (at least Linux, macOS and Windows), compiler, and background (HPC, scientific computing, systems, students).
2. **Do not coach.** Point evaluators to the documents; if they get stuck, ask them to file the problem as an issue and record whether help was needed.
3. **Log** each evaluator in a private log (spreadsheet or a private repository issue) with: pseudonym, date, OS/compiler, status (independent/assisted/incomplete), time to first successful build, report link. Do not commit personal data to the public repository.
4. **Triage** every report within 7 days: create issues labelled `evaluator-feedback`, fix blocking install problems first.
5. **Summarise** after 10 independent evaluators (or 60 days, whichever first) in `docs/community/evaluation_summary.md`: counts by status, median time to first build, top problems and what was done about each. Report failures as prominently as successes.

## Success criteria for the program

Set before the first evaluator starts, so that the result is not reinterpreted afterwards:

| Measure | Target | Why |
|---|---|---|
| Independent evaluators | ≥ 10 | the stated goal |
| Platforms covered | Linux, macOS and Windows each ≥ 2 evaluators | CI coverage is not user coverage |
| Built and passed tests without help | ≥ 8 of 10 | install friction is the first adoption killer |
| Median time from clone to first passing test | ≤ 30 minutes | baseline for improvement |
| Every blocking problem reported | fixed or documented before v0.2.0 | evaluators' time is respected |

If these targets are missed, the summary says so and the reasons become the v0.2.0 priorities.
