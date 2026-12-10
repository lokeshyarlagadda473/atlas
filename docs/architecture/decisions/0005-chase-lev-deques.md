# ADR-0005: Lock-free Chase–Lev deques for worker-spawned tasks

- Status: Proposed (accepted only if the acceptance bar below is met)
- Date: 2026-12-09
- Supersedes: [ADR-0002](0002-lock-based-deques.md), if accepted

## Context

ADR-0002 chose mutex-protected deques and said to revisit the choice "when AtlasBench shows that queue operations dominate a relevant workload". The Linux `perf` profile in `reports/TASK_OVERHEAD_LINUX_PERF.md` shows exactly that. In `runtime.fork_join` and `runtime.task_overhead`, about 22–25% of samples are spent locking and unlocking the per-worker queue mutexes. Another 10–12% go to searching victim queues, and about 16–17% to the kernel putting workers to sleep and waking them. Heap allocation is under 4%. Three earlier fixes that did not touch the queue locks made fork–join slower.

## Decision

- Each worker owns a Chase–Lev deque (Chase & Lev 2005), using the C11 memory orderings of Lê et al. (PPoPP 2013). `top` and `bottom` use `seq_cst` operations instead of standalone fences, so ThreadSanitizer can model the algorithm.
- Only the owner pushes and pops, newest first. Any thread may steal, oldest first.
- Elements are single words: the raw callable pointer of a `Task`, moved in and out through the runtime-internal `detail::TaskAccess`. This adds no allocation per task.
- When the array is full it doubles. Retired arrays are kept until the deque is destroyed, so a thief holding an old array pointer never reads freed memory.
- Tasks posted from outside the pool cannot use the owner-only `push`. They go round-robin to a small mutex-protected *inbox* per worker, as before. Idle workers and helper threads take from both deques and inboxes.
- `central_queue` mode is unchanged.

## Acceptance bar

All of the following must hold:

- The full test suite and the stress suite pass, and ThreadSanitizer is clean in CI.
- No benchmark gets slower beyond run-to-run noise.
- `fork_join` improves measurably. The goal is to come within 2× of oneTBB at 8 threads.

If the bar is not met, this ADR is marked Rejected and ADR-0002 stays in force.

## Consequences

- Owner push and pop take no lock. The only atomic read-modify-write is the compare-and-swap when the deque has one element left.
- Verification cost is higher than with ADR-0002, since correctness depends on memory ordering. The algorithm is a published, widely deployed one; it is covered by the existing stress suite and the TSan CI job.
- Memory used by grown arrays is held until the pool is destroyed. Total memory is bounded by twice the peak deque depth.
- External submissions still take a lock, which matters only for producer threads outside the pool.

## Alternatives considered

- Keep ADR-0002 and tune it (inline task storage, backoff, round-robin). Tried; all three made fork–join slower.
- Store `Task` objects by value in the array. Rejected: a thief would copy a non-atomic object that the owner may be overwriting, which is a data race.
