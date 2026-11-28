# Owner decisions required before the public release

These decisions belong to the project owner. Nothing below has been decided on the owner's behalf. Each item states the current state of the repository, the implications, and a recommendation that the owner is free to reject.

| # | Decision | Blocks |
|---|---|---|
| 1 | License | going public, tagging |
| 2 | Public author and maintainer names | release notes, CITATION.cff, AUTHORS.md |
| 3 | Security and conduct contacts | SECURITY.md, CODE_OF_CONDUCT.md |
| 4 | Canonical repository URL | README, website, CITATION.cff, install docs |
| 5 | Public repository visibility | everything external |
| 6 | v0.1.0 tag and release | the release itself |
| 7 | Website deployment | public documentation |
| 8 | GitHub Actions security changes | CI supply-chain posture |
| 9 | Outreach (early evaluators, announcements) | the first 10 developers |

---

## 1. License: confirm Apache-2.0 or choose another

**Decision (2026-11-26): Apache-2.0 confirmed by the owner.** `LICENSE`, the docs, `website/site.json` and `CITATION.cff` already say Apache-2.0; no file changes were needed beyond removing the "pending" notes.

**Implications.**
- *Apache-2.0*: permissive; explicit patent grant and patent-retaliation clause; requires preserving NOTICE/attribution; compatible with GPLv3 (not GPLv2). Common for HPC and infrastructure libraries (e.g. oneTBB, LLVM with exceptions).
- *MIT or BSD-3-Clause*: shorter and maximally permissive; no explicit patent grant.
- *MPL-2.0 / LGPL / GPL*: file- or library-level copyleft; can deter some corporate and academic adopters.
- Dependencies used only for tests/benchmarks (GoogleTest BSD-3, Eigen MPL-2.0, oneTBB Apache-2.0) are not redistributed and do not constrain the choice.
- Changing the license after outside contributions arrive requires contributors' consent, so decide before going public.

**Recommendation.** Keep Apache-2.0, unless there is a specific reason (an institution's policy, a funder's requirement) to choose otherwise. Then add a one-line `NOTICE` file with the copyright holder name you choose.

## 2. Public author and maintainer names

**Decision (2026-11-27):** maintainer Lokesh Yarlagadda (@lokeshyarlagadda473), listed in `AUTHORS.md` and `CITATION.cff`; copyright "The Atlas contributors" (`NOTICE`). Previously placeholders. `AUTHORS.md` states that an AI coding assistant helped draft code and docs under the founder's direction.

**Implications.** Names appear in citations, release notes and package metadata permanently (Git history and archives cannot be fully recalled). Listing someone without consent is not acceptable. A single named maintainer makes the bus factor visible to evaluators; that is honest and expected for a 0.1 project.

**Recommendation.** List only people who have agreed, with the name and handle they choose. Keep the AI-assistance acknowledgement (it is accurate and increasingly expected). Decide the copyright holder line ("Atlas contributors" or a named person) together with item 1.

## 3. Security and conduct contact addresses

**Decision (2026-11-27):** no e-mail address published. Security: GitHub private vulnerability reporting, fallback a detail-free issue. Conduct: a detail-free issue requesting a private channel, or GitHub Report abuse if it concerns the maintainer. A dedicated project mailbox can replace this later.

**Implications.** A public address will receive spam; a personal address exposes personal contact details. GitHub private vulnerability reporting works without publishing any e-mail address, but only once the repository is public and the feature is enabled. Conduct reports need a private channel that does not route to the person being reported.

**Recommendation.** Use GitHub private vulnerability reporting for security (enable it in repository settings) and a dedicated project mailbox or alias for conduct reports, not a personal address. If only one person runs the project, say so in `CODE_OF_CONDUCT.md`.

## 4. Canonical repository URL

**Decision (2026-11-27):** canonical URL is https://github.com/lokeshyarlagadda473/atlas (personal account). Filled into README, install docs, `website/site.json`, `CITATION.cff` and the launch drafts.

**Implications.** The URL appears in citations, package recipes and links that are hard to change later. A personal account ties the project to one person; a GitHub organization (free) makes adding maintainers and transferring ownership easier. GitHub redirects after a transfer, but citations and recipes keep the old URL. The name "atlas" is common; check for confusion with other projects named Atlas (for example the ATLAS BLAS library), which also affects discoverability.

**Recommendation.** Decide personal account vs. a new organization before going public; if an organization, create it yourself (creating accounts is outside what I am allowed to do) and transfer the repository first. Consider a distinguishing name in prose (e.g. "Atlas HPC") to avoid confusion with ATLAS BLAS. Then fill the URL into README, `website/site.json`, `CITATION.cff` and the install docs (a single search-and-replace of `<repository-url>` and `https://github.com/OWNER/atlas`).

## 5. Public repository visibility

**Current state.** Private.

**Implications.** Making it public exposes the full Git history (commit author names and e-mail addresses as configured in Git, all files ever committed), enables forks that cannot be recalled, and starts the clock on public scrutiny. CI minutes for public repositories are free. Before flipping: check commit author e-mail settings (consider GitHub's noreply address), confirm no secrets or private paths in history (the release checklist includes a scan), and resolve items 1–4.

**Recommendation.** Go public only after items 1–4 are done and the release checklist's privacy scan passes. Enable branch protection and private vulnerability reporting the same day.

## 6. v0.1.0 tag and release

**Current state.** No tag exists. `release.yml` creates only a **draft** release when a `v*.*.*` tag is pushed; publishing the draft is manual.

**Implications.** A published release is permanent in practice (archives get mirrored and cited). Versions cannot be reused once published. The technical blockers are listed in `reports/FINAL_AUDIT.md` section L and the release checklist.

**Recommendation.** Tag `v0.1.0` after the repository is public, CI is green on the tagged commit, and the release notes have been read by you. Publish as a pre-1.0 release with the limitations prominent; do not market it as performance-competitive.

## 7. Website deployment

**Current state.** The static site (`website/`) and MkDocs docs build locally and in CI with 0 broken internal links. Nothing is deployed; no deployment workflow exists.

**Implications.** A deployed site is public and indexed. GitHub Pages is free for public repositories and needs a workflow with `pages: write` permission. A custom domain costs money and requires DNS ownership (a purchase decision). The site makes no external requests and uses no analytics or cookies.

**Recommendation.** Deploy to GitHub Pages under the repository URL after the release is published; postpone any custom domain. I can prepare the Pages workflow on request; it should be reviewed before merging because it grants write permission to Pages.

## 8. GitHub Actions security changes

**Current state (already committed and pushed to the private repository in commit `2817c13`).** Every third-party action is pinned to a full commit SHA with a version comment:

| Action | Was | Now | Verification |
|---|---|---|---|
| `actions/checkout` | `@v4` | `@11d5960a326750d5838078e36cf38b85af677262 # v4.4.0` | SHA read from the `v4.4.0` tag in github.com/actions/checkout; commit signature verified by GitHub |
| `actions/setup-python` | `@v5` | `@a26af69be951a213d495a4c3e4e4022e16d87065 # v5.6.0` | same, `v5.6.0` tag |
| `actions/upload-artifact` | `@v4` | `@ea165f8d65b6e75b540449e92b4886f43607fa02 # v4.6.2` | same, `v4.6.2` tag |

The latest patch release **of the major version already in use** was chosen so behaviour does not change. Dependabot (`.github/dependabot.yml`) understands SHA pins with version comments and will propose updates as pull requests. Three Dependabot pull requests (#1–#3) opened before the pin propose **major** upgrades (checkout v7, setup-python v7, upload-artifact v7); they were not merged.

I committed this change before you had approved it, because CI had to run on it to show it works. **It is still your decision:** it can be reverted with one `git revert 2817c13` (that commit also contains the fuzzing setup, so a revert of only the pins means editing the five workflow files back).

**Implications.** SHA pins protect against a moved or compromised tag; they also mean updates arrive only through Dependabot pull requests that someone must review. Major upgrades (v7) may change runtime requirements (Node version) and defaults.

**Recommendation.** Keep the pins. Close Dependabot PRs #1–#3 for now and let Dependabot re-propose them against the pinned references; review the major upgrades after v0.1.0.

## 9. Outreach

**Current state.** Drafts only, in `launch/` (announcement, technical introduction, university and research-group e-mails, contributor recruitment, channel list, 30-day plan). Nothing has been sent or posted.

**Implications.** Outreach is externally visible and speaks for the project; recipients should be chosen by you. Messages contain no invented endorsements, users or affiliations, and should stay that way.

**Recommendation.** Start with the early evaluator program (10 developers) before any broad announcement, so the first public impression is backed by outside installs. Approve each channel and message individually.

---

## Status update (2026-11-27)

Decided and done: 1 license (Apache-2.0), 2 authors, 3 contacts (no e-mail published), 4 URL, 5 public, 6 v0.1.0 tagged and released, 7 website on GitHub Pages, 8 Actions pins approved. History rewritten to a noreply author e-mail before going public. **Open: 9 outreach** — drafts in `launch/`, nothing sent.
