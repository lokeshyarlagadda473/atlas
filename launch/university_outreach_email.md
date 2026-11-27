# DRAFT — E-mail to a course instructor or university HPC lab

*Draft for owner review. Send only to people the owner selects, one at a time, personalised. Not sent.*

---

**Subject:** An open-source C++20 parallel-computing library for teaching or student projects. Looking for feedback

Dear <Professor / Dr. name>,

I am <owner name>, <one honest sentence about who you are>. I recently released Atlas, an open-source (<license>) C++20 library for parallel computing on multicore CPUs: https://github.com/lokeshyarlagadda473/atlas.

I am writing because of your <course "…" / lab's work on …>. Atlas might be useful as a **small, readable codebase for teaching or student projects** on scheduling and parallel algorithms:

- a work-stealing thread pool and four loop schedules that students can read, modify and measure (about <N> lines in the runtime module);
- deterministic parallel reductions, CG/GMRES solvers and graph algorithms (BFS, PageRank) with tests;
- a benchmarking framework that stores raw samples and verifies results, plus example experiments with pre-registered hypotheses.

To be clear about its state: it is a first release (v0.1.0) with no users outside its founding team yet, and our own measurements show it is slower than oneTBB and OpenBLAS in several areas (published in the repository). It is not a replacement for production libraries.

Would you, or a student or teaching assistant, be willing to spend 2–4 hours installing it and telling us what did not work? The steps and the feedback form are here: <link to docs/community/early_evaluators.md>. If it does not fit your work, a one-line reply saying so is also helpful, and I will not follow up further.

Thank you for your time.

Best regards,
<name>
<project contact address chosen by the owner>
