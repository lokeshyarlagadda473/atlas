# Growth dashboard: metric definitions

**The rule for every metric:** count only what has the listed evidence. When unsure, don't count it. Never count:
- CI clones or runs.
- Automated downloads.
- Email recipients.
- Site visitors.
- Bots.
- The owner, or the owner's own machines.

| Metric | Definition | Accepted evidence | Not accepted | Source |
|---|---|---|---|---|
| Installation events | A person reports installing Atlas | Evaluator report or feedback form; an issue mentioning a successful build | GitHub clone or traffic counts (shown separately as "traffic, not users") | Private tracker |
| Successful independent installations | Installed **and** ran an example or workload, by a non-owner | Activated evaluator (per FIRST_100_CAMPAIGN.md) | Partial installs | Tracker `activated=yes` |
| Monthly active developers | Distinct non-owner people who used Atlas in the calendar month | Voluntary report: repeat-use follow-up, an issue or PR about their use, a public project depending on Atlas with commits that month | Stars, downloads | Tracker plus GitHub |
| Returning developers | Activated developers who confirm use again ≥14 days later | Repeat-use follow-up answer | Silence | Tracker `repeat_use_confirmed` |
| Stars | GitHub stargazer count | GitHub API | Paid, exchanged or solicited-before-evaluation stars (never pursue them) | `gh api repos/:owner/atlas` |
| External contributors | Non-owner people with ≥1 merged substantive PR | Merged PR | Typo-only PRs (listed but not counted); bots (Dependabot) | GitHub |
| Regular contributors | ≥5 merged substantive PRs over ≥3 months | Merged PRs | — | GitHub |
| Organizations | An organization using Atlas, confirmed by someone authorized to say so, with permission to list it | Written confirmation | Email domains of evaluators | Private log |
| Research groups (evaluating) | A group where a member ran the evaluation or a benchmark and reported back | Evaluator report naming the group, with permission | A reply saying "interesting" | Private log |
| Independent integrations | Another project or package recipe that uses or packages Atlas, maintained by a non-owner | Public link | The owner's own ports and examples | Public |
| Countries | Countries of activated developers, **self-reported only** | Feedback form, voluntary | IP addresses, guessed from names | Tracker (optional field) |
| Educational learners | Completed a lab or course exercise and reported it | Lab feedback or instructor's count, with permission | Page views | Private log |

## Targets

### Near term

| Date | Activated | Contributors | Research groups | Stars (aspirational) |
|---|---|---|---|---|
| 2026-12-31 | 10 | 2 | 1 | 25 |
| 2027-01-31 | 30 | 5 | 3 | — |
| 2027-02-28 | 60 | 10 | 5 | — |
| 2027-03-31 | 100 | 15 | 8 | 250 |
| 2027-06-30 | 500 | 30 | 12 | 1,000 |
| 2027-09-30 | 1,500 | 60 | 18 | 3,000 |
| 2027-12-31 | 4,000 | 100 | 24 | 8,000 |
| 2028-03-31 | 10,000 monthly active | 200 | 30 | 20,000 |

### March 2028 aspirations

100,000 cumulative installations, 10,000 monthly active developers, 20,000 stars, 200 contributors (75 regular), 100 verified organizations, 30 research groups, 50 independent integrations, 50 countries and 5,000 learners.

**These are aspirations, not forecasts.** Each stage gates the next: 100 developers → 1,000 → 10,000 → stars. If a checkpoint is badly missed, investigate discovery, understanding and value. **Never manufacture activity.**

## Current values (2026-12-11)

All counts are zero: activated developers, returning developers, external contributors, organizations, research groups, independent integrations, countries and learners.

Stars: the owner records the current count from GitHub at each monthly review.
