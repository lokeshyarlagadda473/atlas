# Scheduler design

Atlas separates **where tasks queue** (`SchedulerKind`, a pool property) from **how loops are split into tasks** (`Schedule`, a per-call property). The two combine freely, which is what the scheduling research study varies.

## Pool schedulers (`SchedulerKind`)

### `work_stealing` (default)

- One deque per worker (`WorkQueue`: `std::deque<Task>` plus a mutex). Workers are padded to cache lines.
- **Submission**: from a worker, onto its own deque. From any other thread, dealt round-robin across worker deques (an atomic counter selects the target).
- **Acquisition order for a worker**: its own deque, newest first (LIFO, for cache locality and depth-first execution of nested work) → the shared injection queue → stealing from other workers, oldest first (FIFO, so large unsplit work moves), starting at a random victim chosen with a per-worker xorshift generator.
- **Helpers** (non-worker threads in `try_run_one`): the injection queue first, then the front of each worker deque.

### `central_queue`

All tasks go into one shared FIFO queue. This is simple and fair, but every submission and acquisition contends on one lock. It is kept as a baseline for research comparisons.

## Loop schedules (`Schedule`)

| Schedule | Task creation | Load balancing | Overhead |
|---|---|---|---|
| `static_block`, grain 0 | min(n, P) contiguous blocks | none | lowest |
| `static_block`, grain g | min(⌈n/g⌉, P) tasks; task t processes chunks t, t+P, … | none (block-cyclic spreads skew) | low |
| `dynamic` | P tasks claiming g-sized chunks via `fetch_add` | good | one atomic per chunk |
| `guided` | P tasks claiming max(g, remaining/2P) via CAS | good, fewer claims | one CAS per chunk |
| `recursive` | binary splitting into pool tasks down to g | via stealing | one task per leaf |

P is the number of workers. The default grain (0) means one block per worker for static schedules, and max(1, n/(8P)) for the others.

## Granularity in library kernels

Level-1 vector kernels use a minimum grain of 4096 elements, and CSR SpMV uses 512 rows. Measurements showed that finer splitting made per-task overhead dominate (PERFORMANCE_AUDIT finding P-3). Because grains are chosen from the problem size and never from the thread count, reduction determinism is preserved.

## Idle behaviour

An idle worker polls for new work for `spin_iterations` rounds, executing `pause` on x86 and yielding every 64 rounds. Only then does it sleep on a condition variable. This cut the end-to-end time of the `poisson_cg` example from 25.9 s to 8.4 s on the development machine (finding P-1). The trade-off is a short burst of CPU usage after work ends; set `spin_iterations = 0` to disable it.

## Why Chase–Lev deques

Atlas started with mutex-protected deques ([ADR-0002](decisions/0002-lock-based-deques.md)). A Linux `perf` profile then showed the queue locks dominating fork–join, so worker-spawned tasks now use lock-free Chase–Lev deques ([ADR-0005](decisions/0005-chase-lev-deques.md)). Tasks posted from outside the pool go to a small locked inbox per worker.
