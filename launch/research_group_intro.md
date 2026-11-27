# DRAFT — Introduction for a research group (scheduling / HPC / performance engineering)

*Draft for owner review. Not sent.*

---

**Subject:** Atlas: open benchmark and scheduling data for irregular parallel loops (replication invited)

Dear <name>,

Your work on <specific paper or topic: e.g. work-stealing schedulers, loop scheduling for irregular workloads> is closely related to a small open-source project I have released, and I would value your view on its methodology.

**Atlas** (https://github.com/lokeshyarlagadda473/atlas) is a C++20 library with a work-stealing runtime and four loop schedules. Alongside it we maintain a research directory with:

- **E1**, an exploratory pilot on loop schedules under uniform, linear and heavy-tailed iteration costs (one machine, not pre-registered; labelled exploratory);
- **E2**, a prospective experiment whose hypotheses, decision rules (bootstrap CIs, Holm correction, equivalence margins) and analysis script were committed before data collection. On one 8-core laptop: dynamic beat static on linear and heavy-tailed costs (supported); our prediction that static is not slower on uniform costs failed at 16 threads; a central queue was 27–63% slower than work stealing even with only p tasks per loop, which we did not predict. The run was flagged noisy by our own rule.
- All raw samples, scripts and reports, so results can be re-analysed or replicated.

We have found weaknesses in our own method (for example, our single-thread "noise floor" control turned out to be invalid for one workload) and would welcome criticism. If anyone in your group would replicate E2 on a different machine (about 10 minutes of run time; one command), we would publish the result whatever it shows and credit them if they wish.

This is a first release with no external users yet; I am not asking for endorsement, only for feedback on whether the methodology is sound.

Best regards,
<name>
<project contact address>
