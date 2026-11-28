# Community growth

**Goal:** a project that keeps working when the founder is busy. Today the bus factor is 1 (`AUTHORS.md`).

## Contributor ladder

| Role | How you get there | What you can do |
|---|---|---|
| **User** | uses Atlas | issues, discussions |
| **Contributor** | ≥ 1 merged substantive PR | listed in CHANGELOG and release notes (opt-in) |
| **Regular contributor** | merged PRs in ≥ 3 months of a rolling year | `triage` permission: labels, closing duplicates |
| **Module reviewer** | sustained, high-quality work in one module, nominated by a maintainer | approves PRs in that module (CODEOWNERS) |
| **Maintainer** | trusted reviewer for ≥ 6 months, agreed by existing maintainers | merge rights, release duties, security reports |

Write this ladder into `GOVERNANCE.md` when the first external contributor arrives; until then it is a plan.

## What to build (in order)

1. **Issue backlog:** 5–10 open `good first issue` items at all times, each listing files, acceptance criteria and the test to add. Also `intermediate` and `advanced` labels. Seed it from the `ROADMAP.md` help-wanted list and `V0.2.0_PLAN.md` Tier 2/3.
2. **Review expectations:** first response to a PR within 3 days; a clear "changes requested" checklist; CI must be green; no PR is left unanswered for more than 14 days.
3. **Module ownership doc:** a diagram (`docs/architecture/overview.md` already has the structure) plus a `CODEOWNERS` file once there are reviewers.
4. **Onboarding:** `docs/getting_started/first_time_developer.md` exists; add a 30-minute "first PR" walk-through and time it with the first evaluators.
5. **Recognition:** contributors in release notes, a yearly thank-you post. No points, badges or star swaps.
6. **Public roadmap:** GitHub Discussions with a "Roadmap" category linked to `V0.2.0_PLAN.md`; v0.3.0 scope is decided after open discussion.
7. **Maintainer path:** document maintainer responsibilities (triage rotation, release checklist, security handling) in `GOVERNANCE.md`.

## Sources of contributors

- Evaluators: the most likely first contributors, because they already built Atlas.
- Learning Track graduates: the capstone can be a merged contribution.
- Students looking for open-source experience, via instructors.
- People who hit a bug and are offered a guided issue.

## What counts (no inflation)

Opening an issue, starring, or a typo-only PR does not make someone a contributor for metric purposes (`METRICS_DEFINITIONS.md`). Typo PRs are still welcome and credited.

## Capacity check

One maintainer can realistically review about 3–5 external PRs a week alongside development. The contributor targets in `ROADMAP_2028.md` therefore depend on developing at least 2–3 module reviewers by late 2027. That is the single most important community investment.
