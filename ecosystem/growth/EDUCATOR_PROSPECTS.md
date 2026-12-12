# Educators and student clubs

Named instructors and club contacts are kept in the private folder. This file defines the offer and the categories to research.

## The offer: a free, self-paced Atlas lab

- **Lab 1, "Parallel reductions you can trust" (60–90 min):** sum a large array with `parallel_reduce`. Measure speedup at 1, 2, 4 and 8 threads, then show that the result is bit-identical across thread counts. Contrast with a naive `std::thread` version whose result varies.
- **Lab 2, "Work stealing in action" (60 min):** run `examples/runtime/parallel_loops.cpp` with the static, dynamic, guided and recursive schedules on an irregular loop. Read `RuntimeStats` (steals and per-worker counts) and explain the differences.
- **Lab 3, "Solving a PDE in parallel" (90 min):** run CG on `poisson_2d` at increasing sizes and plot iterations and time.

Each lab needs a starter repo built with FetchContent, a worksheet and expected outputs. Those don't exist yet; they are tasks in [NEXT_14_DAYS.md](NEXT_14_DAYS.md) and [CONTRIBUTOR_ISSUES.md](CONTRIBUTOR_ISSUES.md) (D-4).

**First ask (modest):** two or three interested members complete Lab 1 and fill in the [feedback form](FEEDBACK_FORM.md). Don't ask for class adoption at first contact.

## Categories to research (target: 100 prospects by end of January)

| Category | Target count | How to find (public sources) |
|---|---|---|
| University courses in parallel programming or HPC that use C++ | 30 | Public course pages (syllabi naming OpenMP, TBB, C++ threads) |
| University systems or HPC student clubs | 30 | University club directories; student cluster competition teams (SC and ISC student cluster competitions list participating universities) |
| High-school computer-science clubs and teachers (owner's local network first) | 15 | Personal network: teachers, classmates, programming clubs |
| Online course and lesson projects (HPC Carpentry, etc.) | 10 | Their public lesson repositories |
| C++ user groups (meetups) | 15 | isocpp.org's user-group list; meetup pages |

## Message shape (adult-reviewed)

One sentence on what the lab teaches, why it fits their course or club (cite the course page), a link to the lab, and the offer to help them run it. A warm close.
