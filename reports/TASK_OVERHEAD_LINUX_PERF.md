# Task-startup overhead: Linux `perf` profile (2026-12-10)

**Source:** `.github/workflows/perf-profile.yml`, runs 48446825017 (`main`) and 48446830407 (`perf/task-sbo`, inline `Task` storage). GitHub-hosted `ubuntu-24.04`, 4 vCPUs (Intel Xeon 6975P-C), RelWithDebInfo with frame pointers. Sampling used the software `cpu-clock` event at 2,999 Hz (hardware counters are not available on these VMs). Profiles were taken at 4 threads. The raw reports are in each run's artifact.

## Where the time goes (self time, `main`)

| | fork_join | task_overhead |
|---|---|---|
| `pthread_mutex_lock` + `pthread_mutex_unlock` | **22.2%** | **24.8%** |
| `find_task` (searching and stealing) | 12.0% | 10.1% |
| `worker_loop` | 13.5% | 5.2% |
| `post` | 5.3% | 8.4% |
| Kernel: scheduling, futex sleep/wake, spinlocks (`finish_task_switch`, `_raw_spin_unlock_irqrestore`, `futex_*`, `__schedule`, `native_queued_spin_lock_slowpath`) | ≈ 17% | ≈ 16% |
| Unresolved libc addresses (likely includes `malloc`/`free`) | ≈ 3.6% | ≈ 3.9% |

`perf stat` recorded **220,213 context switches** in 5.0 s of task-clock (fork_join) and **273,935** in 8.5 s (task_overhead).

## What this shows

1. **The dominant cost is the per-worker mutex.** About a quarter of all samples are in lock/unlock. Another ~10–12% is `find_task` walking other workers' queues, each under its own lock. ADR 0002 chose lock-based deques for simplicity; this measurement is the evidence against keeping them on the hot path.
2. **Sleeping and waking is the second cost.** About 16–17% is kernel scheduling and futex work, with roughly 40,000 context switches per second of CPU time. Workers go to sleep and are woken for almost every fork.
3. **Heap allocation is not the main cost on Linux.** The unresolved libc frames, which probably include `malloc`/`free`, come to under 4%. This explains why inline `Task` storage (the third failed experiment) could not fix fork_join. The inline variant's profile has the same shape: 21% mutex, 18% kernel.

Earlier attempts targeted allocation and steal probing. Neither touched the two costs measured here.

## Timings on this runner (ms, median of 15)

| | 1 thread | 2 threads | 4 threads |
|---|---|---|---|
| fork_join, main | 1.79 | 21.69 | 45.39 |
| fork_join, inline Task | 1.83 | 20.58 | 49.03 |
| task_overhead, main | 79.45 | 63.94 | 73.09 |
| task_overhead, inline Task | 64.43 | 49.35 | 53.44 |

fork_join gets **25× slower** going from 1 to 4 threads. That is the signature of synchronisation and wake-up cost, not of work.

## Next steps (gate G1; investigation closes 2027-01-31)

1. **Lock-free owner path.** Replace the per-worker mutex deque with a Chase–Lev work-stealing deque: the owner pushes and pops without a lock, and thieves use one CAS. This needs an ADR superseding ADR 0002, and TSan plus the stress suite before it can merge.
2. **Spin before sleeping.** Let an idle worker spin briefly (bounded, with `pause`) before it blocks on the futex. Wake one sleeper per `post`, and only if any are asleep. Measure context switches with `perf stat`, not only time.
3. **Acceptance:** fork_join within 2× of oneTBB at 8 threads in `atlas-compare`, with no regression in the other benchmarks, measured on the Linux runner and interleaved on the laptop.

If (1) and (2) don't meet the acceptance bar by 31 January, v0.2.0 ships with the limitation documented (`docs/known_limitations.md`), and the redesign moves to v0.3.
