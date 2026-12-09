# Project infrastructure proposal

***Proposal only. Nothing here has been implemented.*** Items marked **(public)** change the public repository or website and need the owner's approval before implementation.

**Architecture principle:** one repository and one documentation site. No new standalone repositories, except one *private* repository for Academy solutions, if needed, so they can't be copied. Everything is built from what exists: MkDocs docs, `website/`, `examples/`, `benchmarks/`, `research/`, `reports/`.

## 1. Atlas Academy

```
academy/                         (public) code: one folder per module
  README.md                      how to use the Academy; links to docs
  NN-name/{starter,tests}/       builds stand-alone with FetchContent (pinned tag)
  ci/grade.yml                   GitHub Actions template for student forks
docs/academy/                    (public) the lessons, in the existing MkDocs site
  index.md · NN-name.md · instructors.md (educator kit) · completion.md
```
- Solutions: a separate **private** repository, shared with instructors on request.
- CI: one job builds every `academy/*/starter` against the current `main` and checks that the reference solution passes the tests, so the material can't rot silently.
- Cost: low. It reuses the existing CMake, GoogleTest and docs pipeline.

## 2. Atlas Showcase

`docs/showcase.md` **(public)**: a page listing real independent applications, each with a one-line description, a link, and the date the maintainers consented. Entries are added only with written consent and only for projects that meet the integration definition. The page states plainly when it has zero entries. It is fed by a "Showcase submission" issue form **(public)**.

## 3. Public adoption dashboard

- `reports/adoption/YYYY-MM.md` **(public)**: the monthly aggregate table from `templates/monthly_review.md`. The **Reach** and **Adoption** tables are always separate, and every number links to its definition.
- `scripts/metrics/collect.py`: generates the GitHub-API parts; private ledger counts are entered by hand as aggregates.
- A dashboard page on the website **(public)**, generated from the latest monthly file. Not before the first month with at least one evidence-backed adoption number. Publishing a table of zeros is honest, but adds nothing yet.
- No analytics or tracking on the docs site. If ever considered, only cookie-less, aggregate, disclosed analytics, decided by the owner.

## 4. Contributor onboarding improvements

| Change | Where | Type |
|---|---|---|
| Create labels `evaluator-feedback`, `good first issue` (exists?), `help wanted`, `P0`–`P4`, `install`, `docs`, `api`, `performance` | GitHub settings | **(public)** |
| Keep 5–10 `good first issue` items, each listing files, acceptance criteria and a test command | issues | **(public)** |
| `docs/contributing/first_hour.md`: clone → build → run one test → change one test → open a PR, timed for under 60 minutes | docs | **(public)** |
| Issue form "I built something with Atlas" (self-service evaluator and showcase intake) | `.github/ISSUE_TEMPLATE/` | **(public)** |
| `CODEOWNERS`, only once a second maintainer exists | repo | later |
| Module maintainers listed in `GOVERNANCE.md`, only for people with demonstrated, sustained work | docs | later |

## 5. Research documentation

```
research/                        (exists) experiments E1, E2 with raw data
  README.md                      add: "How to replicate", "How to propose an experiment"
  replications/<site-or-pseudonym>-<date>/   results from independent reruns, with metadata
docs/research/index.md           (exists) add: what Atlas guarantees about reproducibility, precisely
```

The guarantee statement, used everywhere: *bit-identical results for any thread count, for the same input, Atlas version, compiler, build flags, CPU architecture and floating-point environment. Not specified or tested across compilers, CPUs or platforms.*

## 6. Integration examples

```
examples/integrations/           (public) examples written by maintainers: never counted as integrations
  openmp_to_atlas/               side-by-side port of an OpenMP reduction loop
  thread_to_atlas/               replacing hand-rolled std::thread management
  solver_drop_in/                replacing a hand-written CG with atlas::compute
docs/integrations/index.md       (public) how to integrate; a list of real integrations (with consent; may be empty)
```

## 7. Developer portal

No new site. The existing docs site gets a clearer top navigation **(public)**: *Start here (10-minute quickstart)* · *Docs* · *Academy* · *Showcase* · *Contribute* · *Roadmap* · *Limitations & comparisons*. The quickstart, roadmap and limitations pages are the Week-1 items from the owner's plan; they are drafted only after approval because they change the public site.

## 8. Not now

Grants or sponsorship programmes; paid support; separate websites; a Discord server run by the owner (moderation load and safety); translations (only when volunteers offer and a reviewer exists).
