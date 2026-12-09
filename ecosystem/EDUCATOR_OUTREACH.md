# Educator and student-community outreach

*No educator uses Atlas material and no learners exist as of 2026-12-08. Atlas Academy ([`ATLAS_ACADEMY.md`](ATLAS_ACADEMY.md)) is a plan; module 2 is the first to be built. Broad educator outreach should not start until at least one module exists and has been piloted.*

## 1. Why educators, and what success looks like

One instructor who runs an Atlas lab with 30 students reaches more real learners than 300 promotional messages. The goal is **educators who can use the material independently**, without the maintainer teaching. A pilot succeeds when the educator runs it without help, learners complete it, and the educator would use it again.

## 2. Audiences, in order of approach

| Order | Audience | Why | What to offer |
|---|---|---|---|
| 1 | The owner's own CS teacher and school club | reachable, local, honest feedback | module 2 as a 1–2 session club activity |
| 2 | Local university C++, HPC, robotics or open-source clubs | students who want projects | a workshop kit (module 2 or 6) plus a contribution path |
| 3 | University instructors of parallel computing, systems, architecture or scientific computing | can embed one lab in a course | one self-contained lab, with tests and an instructor guide |
| 4 | Undergraduate research programmes and REU-style supervisors | need small, real research projects | a capstone topic from the Academy list |
| 5 | Teaching communities and educator networks (CS-education forums and mailing lists that welcome materials) | multiply reach | the curriculum, once 3 modules have been piloted |
| 6 | Workshop and event organisers (hackathons, student conferences) | many learners at once | a 2–3 hour workshop format |

## 3. Pilot process

1. **Offer** one module, never the whole curriculum at first.
2. **Pilot agreement** (informal, using [`templates/educator_pilot.md`](templates/educator_pilot.md)): which module, number of learners, dates, and how completion will be reported (aggregate counts only).
3. **Educator runs it alone.** The maintainer answers questions only through an issue or e-mail, and logs every question as a curriculum defect.
4. **Collect:** learners who started, learners who completed (passed the module tests), time taken, common errors, and the educator's verdict (would use again: yes / maybe / no).
5. **Fix** the material and record what changed.
6. **Count:** learners count only as completed learners confirmed by the instructor or the autograder; the educator counts as an educator only after running a pilot with learners.

No student data is collected by Atlas: no names, no grades. Only aggregate numbers that the educator chooses to report.

## 4. Message templates

Each message is reviewed before sending and sent personally by the owner. The owner's school and local contacts are approached in person or through normal school channels, not cold e-mail.

### Instructor

> Subject: A ready-to-run parallel-programming lab in C++20 (free; feedback wanted)
>
> Dear [title] [surname],
>
> I saw that [course code/name] covers [parallel loops / reductions / task scheduling / sparse solvers]. I maintain Atlas, an open-source C++20 parallel-computing library (https://github.com/lokeshyarlagadda473/atlas), and I'm preparing a self-contained lab on [module topic]: a lesson, a starter project, exercises with automated tests, and an instructor guide.
>
> Would you be willing to look at it and tell me whether it could fit your course, and what would stop you using it? If you ever ran it, I'd only ask for aggregate feedback (how many finished, what confused students). No student data.
>
> Thank you,
> [Name]

### Student club

> Subject: Workshop idea for [club name]: build a parallel program in C++ in two hours
>
> Hi [club officer role or name, as listed by the club],
>
> I maintain Atlas, an open-source C++20 library for parallel loops, task graphs and graph algorithms. I've put together a 2-hour hands-on workshop (parallel loops and reductions, with automated checks) that a club member could run without me. It's free and open source.
>
> Would [club name] be interested in trying it? Members who enjoy it can also pick up "good first issue" tasks in the project, which counts as real open-source experience.
>
> [Name]

### Educator network or mailing list (only once 3 modules have been piloted)

> Subject: Free C++20 parallel-programming labs with autograded exercises: looking for instructors to try them
>
> [Two sentences on what exists, with the real pilot counts only.] [Link to the Academy page.] Feedback, especially critical, is welcome at [issue link].

## 5. Tracker fields

Use [`templates/educator_pilot.md`](templates/educator_pilot.md). Store records privately; only aggregate counts go to the public dashboard.
