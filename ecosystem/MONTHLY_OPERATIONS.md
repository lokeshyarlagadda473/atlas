# Monthly operations

*How the project is run each week and month, sized for one part-time maintainer at about **10 hours per week**. School, sleep and other responsibilities come first; when a week is short, outreach is cut before quality is.*

## 1. Weekly allocation (of available project time)

| Area | Share | About 10 h/week | Typical work |
|---|---|---|---|
| Engineering | 35% | 3.5 h | performance, reliability, tests, releases |
| Developer adoption | 25% | 2.5 h | evaluator triage, docs fixes, replies |
| Research and partnerships | 15% | 1.5 h | prospect research (1–3 prospects), at most 2–3 contacts |
| Education | 15% | 1.5 h | one Academy lesson or exercise at a time |
| Community and operations | 10% | 1 h | issues, PR reviews, metrics, planning |

## 2. Weekly routine (about 30 minutes of the "operations" hour)

- [ ] Reply to every new issue, PR and evaluator report (target: within 2 days for install problems, 7 days otherwise).
- [ ] Re-rank open `evaluator-feedback` issues (P0 first; **no new invitations while a P0 is open**).
- [ ] Update the private tracker: invitations, responses, follow-ups due this week.
- [ ] Send due follow-ups (at most one per contact).
- [ ] Check that CI on `main` is green.
- [ ] Pick next week's single engineering focus.

## 3. Monthly review (first weekend of the month, about 90 minutes)

1. **Collect** (`METRIC_COLLECTION.md`): run the collection script (once written); update `ledger.csv`; collect GitHub traffic (14-day window).
2. **Write** the month's dashboard from [`templates/monthly_review.md`](templates/monthly_review.md) (private until the owner decides to publish aggregate numbers).
3. **Answer the six questions with numbers:**
   1. Are more people discovering Atlas? (referrers, views, install events: reach)
   2. Are more of them installing successfully? (install success rate, time to first build)
   3. Are they coming back? (repeat use at day 14 and day 30)
   4. Are independent projects using it? (integrations)
   5. Are external contributors returning? (second-PR rate)
   6. Which channel produced the most **independent users per hour spent**?
4. **Apply the decision rules (§4).**
5. **Check the decision gates** due this month (`INTERNATIONAL_ROADMAP.md`).
6. **Revise** next month's plan and checkpoints. Record what changed and why.
7. **Trusted-adult check-in** on any outreach planned for the month.

## 4. Decision rules

| Observation (two consecutive months) | Action |
|---|---|
| A channel produces views but no installs | stop or change the message; don't add effort |
| A channel produces installs but no repeat use | the problem is usefulness: interview non-returners before more outreach |
| Install success rate < 70% | freeze outreach; fix install and docs |
| Median time to first build > 30 min | quickstart and packaging work jumps to the top |
| A tutorial or article produces repeat users | write the next one in the same format |
| A P0 is open > 7 days | everything else stops until it's fixed |
| Research contacts: 0 evaluations from 10 contacts | change the audience (RSEs, graduate students) or the offer |
| An educator pilot under 50% completion | fix the module before offering it again |
| Engineering is consistently < 25% of time | reduce outreach; a weak product makes outreach waste |

## 5. Quarterly (every third review)

- Re-read `strategy/PRODUCT_POSITIONING.md` against the evidence. Does the lead message still hold (gate G3)?
- Update the public roadmap page *(approval)*.
- Contributor recognition: changelog and release-note credits (with consent).
- Consider offering module ownership to contributors with ≥ 3 months of sustained, reviewed work. Titles follow demonstrated work, never the other way round.

## 6. What the owner does personally vs what can be delegated later

| Owner only (now) | Delegable once trusted contributors exist |
|---|---|
| sending outreach; approving public changes; releases; security reports | triage, docs fixes, reviews within a module, Academy exercises, benchmark reruns |
