# University and research outreach

*No research group has evaluated Atlas as of 2026-12-08. Five experts were e-mailed for technical advice on 2026-12-06; two replied (recorded privately). The institutions named below are places to **research** for relevant groups. They are not partners, users or endorsers.*

## 1. What Atlas can honestly offer a research group

| Offer | True today? | Evidence |
|---|---|---|
| Parallel reductions, CG and GMRES that give **bit-identical results for any thread count**, on the same build, compiler, architecture and floating-point environment | yes, tested | ADR 0003; tests assert it |
| The same guarantee **across** compilers, CPUs or platforms | **no**; not specified, not tested | — |
| A small (~7,000 lines), readable, fully tested runtime suitable for teaching and experiments | yes | repository |
| A benchmark harness with stored raw samples and a registered experiment (E2) | yes | `research/`, `benchmarks/` |
| Speed competitive with oneTBB, Eigen or BLAS | **no**: task overhead 3–7× behind oneTBB; GEMM 3–6× behind BLAS | `reports/PERFORMANCE_REPORT.md` |

**Lesson from the first replies.** A sparse-matrix expert said bit-identical results are generally *not* needed: numerical analysis targets error bounds, and different hardware rounds differently anyway. Reproducibility is therefore pitched to the narrower audiences where it plausibly matters (debugging, regression testing, teaching, reproducibility research) and **tested** with them, not asserted.

## 2. Research areas and what to look for

| Area | Signals that a group is relevant | Evaluation opportunity to propose |
|---|---|---|
| HPC and parallel runtimes | papers on work stealing, task scheduling or runtime overheads | run `atlas-compare` on their hardware; review the scheduler design |
| Reproducible or numerically reliable computing | papers on reproducible summation, Krylov reproducibility or floating-point error | test Atlas's thread-count determinism on their solver cases; tell us where it is insufficient |
| Numerical linear algebra and sparse solvers | iterative solvers, preconditioning, SuiteSparse-collection studies | solve matrices they already use; report accuracy, iterations and time |
| Graph processing | BFS or PageRank on shared memory, graph benchmarks (GAP, GBBS) | a fair comparison of Atlas BFS/CC against their baseline |
| Computer systems and architecture | cache, NUMA or memory-allocation research | use Atlas's arena, pool and tracking resource in an experiment |
| Programming languages and runtime systems | C++ concurrency, task-parallel languages | API and semantics review (cancellation, task graphs) |
| Scientific software and RSE groups | institutional research-software-engineering teams | a fit assessment for one real internal workflow |

## 3. Institutions to research (targets for prospecting only)

UC Berkeley · Stanford · Carnegie Mellon · UIUC · Georgia Tech · University of Tennessee, Knoxville · ETH Zurich · EPFL · University of Cambridge · KTH. Also include institutions the owner is personally connected to (local universities, summer programmes); a local connection is worth more than a famous name.

The prospect list contains **groups**, not universities: aim for 100 qualified groups by June 2027, built at about 10–15 per month.

## 4. Prospecting method (per prospect, about 20 minutes)

1. Start from a **specific artefact**: a paper (arXiv, ACM DL, IEEE Xplore, SIAM), an open-source project, or a course page in one of the areas above.
2. Open the **group's own page**. Confirm the person's current affiliation and role on an official page dated within the last 2 years.
3. Find the **public professional contact route** the group itself lists: a faculty e-mail on the official page, a group contact address, a project mailing list or forum, or GitHub Discussions. Never use personal e-mail addresses, scraped addresses, guessed formats or social-media DMs.
4. Write down **one concrete reason** Atlas is relevant (cite the artefact), and **one specific evaluation** they could do in under 2 hours.
5. Record everything in `prospects.csv` (private) using [`templates/research_prospect.md`](templates/research_prospect.md). Record the URL of every fact. If a fact can't be verified, leave the field empty; don't guess.
6. **Qualify:** contact only prospects that score ≥ 3 of the 4 points: (a) direct overlap with Atlas's real capabilities, (b) a public, appropriate contact route, (c) evidence they engage with outside software (open-source work, collaborations), (d) a concrete evaluation that fits their work.

## 5. Contact rules

- **Quality over volume:** at most 8–10 first contacts per month across all research audiences.
- One message, then **at most one follow-up** after 10–14 days. No reply means no further contact.
- Never ask for endorsements, stars, logos or permission to name them. Ask a focused technical question or offer a specific evaluation.
- Don't contact more than one person in the same group at once.
- People already contacted (December 2026) are not contacted again unless they invite it.
- Every message is reviewed before sending (by a trusted adult while the owner is a minor), and the owner sends it personally.

## 6. Message templates by audience

Fill each bracket from **verified** prospect fields only. Keep messages under 200 words. Use a plain repository URL, not a redirect.

### Professors and group leaders

> Subject: [specific topic from their paper] and a small reproducible C++ runtime
>
> Dear Professor [surname],
>
> Your [paper/project, with year] on [specific point] is close to a design decision in Atlas, a small open-source C++20 parallel library I maintain (https://github.com/lokeshyarlagadda473/atlas). Atlas [one honest sentence: what it does in their area, and its main limitation].
>
> One narrow question, if you have a moment: [a single question that their expertise uniquely answers].
>
> If it would ever be useful to [specific evaluation, under 2 hours], I'd be glad to set it up, but there is no expectation.
>
> Thank you for your time.
> [Name]

### Research software engineers and HPC practitioners

> Subject: Would this fit a real research workflow? (C++20 parallel library, honest evaluation wanted)
>
> Hi [name],
>
> I saw [their talk, repository or RSE-group page] on [topic]. I maintain Atlas, a small C++20 library with a thread pool, parallel loops, sparse solvers and graph kernels (https://github.com/lokeshyarlagadda473/atlas). Its unusual property is thread-count-independent results for reductions and CG/GMRES; it is not yet as fast as oneTBB on fine-grained tasks.
>
> I'm looking for practitioners to try a 60–90 minute evaluation task and tell me plainly whether it would fit [type of workflow they support]. The task: [link to evaluation_task.md]. Critical feedback is the point.
>
> Thanks,
> [Name]

### Graduate researchers

> Subject: [their thesis or paper topic]: a small runtime you could test against
>
> Hi [name],
>
> Your [paper or repository] on [topic] made me think Atlas might be a useful point of comparison or a convenient baseline. It's a small, fully tested C++20 runtime with stored-sample benchmarks (https://github.com/lokeshyarlagadda473/atlas).
>
> Would you be willing to try [specific task: run X on Y, or the standard evaluation] and tell me what breaks? About an hour. If anything you find leads to a change, I'll credit you in the changelog, only if you want that.
>
> Thanks,
> [Name]

### University instructors

See [`EDUCATOR_OUTREACH.md`](EDUCATOR_OUTREACH.md), message "Instructor".

### Student programming clubs

See [`EDUCATOR_OUTREACH.md`](EDUCATOR_OUTREACH.md), message "Student club".

## 7. Follow-up and outcomes

| Outcome | Next action | Counts toward a metric? |
|---|---|---|
| No reply after 14 days | one follow-up; then mark `closed-no-reply` | no |
| Advice only | thank them; record the advice; act on it | no |
| Agrees to evaluate | send the task; log as an evaluator | evaluator only |
| Completes an evaluation | triage as in `FIRST_100_USERS.md` | independent user, if criteria met |
| Uses Atlas in research work and confirms it | record the confirmation; ask consent to count, and separately to name | **research group** |
| Declines | thank them; `closed-declined` | no |

A group counts toward the research-group target **only** with documented Atlas-related research or evaluation work (a confirmation or a publication), never for an e-mail exchange.
