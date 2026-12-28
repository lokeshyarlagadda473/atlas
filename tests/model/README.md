# Model check of the thread pool

`run_model_check.py` checks two parts of the thread pool with [Relacy](https://github.com/dvyukov/relacy), a checker that simulates threads and the C++ memory model. Unlike a stress test, it chooses the thread schedule and decides which earlier value a weakly ordered load may return.

- **The Chase–Lev deque** in `src/runtime/thread_pool.cpp` (`deque_model.cpp`).
- **Sleeping, waking, waiting and shutdown**, in the same file and in `src/runtime/task_group.cpp` (`sleep_model.cpp`).

The script copies the code out of the real source files, so the check follows it.

For the deque it changes three things: the atomic types become Relacy's, the initial capacity drops from 256 to 2 so that growth is reachable, and the slots are set to null explicitly.

```sh
git clone https://github.com/dvyukov/relacy
git -C relacy checkout 8fa4178d8c1c4106cd941d17da1e26b2cc9e377b
python tests/model/run_model_check.py --relacy relacy
```

It takes about two and a half minutes on a 16-thread laptop. It needs Python 3 and GCC, and it is not part of the normal test run.

For the sleep protocol, the functions run unchanged apart from their types, a shorter spin before sleeping and a yield when a failed search for work is repeated at once. `sleep_model.cpp` replaces what surrounds them: a queue with a lock stands in for the deque, and tasks only record that they ran.

## The deque

Every item must be taken exactly once, by the owner or by a thief, and its contents must be visible to whoever takes it.

| Scenario | Threads | What happens |
|---|---|---|
| Last | 2 | Owner pushes 2 and pops 2; a thief steals twice |
| Grow | 2 | Owner pushes 3, so the array grows; a thief steals twice |
| Thieves | 3 | Owner pushes 2 and pops 1; two thieves steal once each |
| Reuse | 2 | Owner pushes and pops so that a slot is used again |

## Sleeping and waking

Every accepted task must run exactly once, no thread may be left asleep, and a task's result must be visible to whoever waited for it.

| Scenario | Threads | What happens |
|---|---|---|
| Idle | 2 | A worker sleeps and is woken for each of 2 tasks, then the pool shuts down |
| Group | 2 | A thread waits for a group of 2 tasks and helps to run them |
| Late | 3 | A post races with `shutdown()`: the task runs or is rejected |
| Steal | 3 | Two workers compete for one task, then both stop |
| Swallow | 4 | A group waiter receives the wake-up for an unrelated task just as its own group finishes |

Swallow shows why `pass_on_wakeup()` exists. Without that call, the model finds an execution in which the unrelated task stays in the queue while the only worker sleeps.

## How each scenario is searched

Each scenario runs twice: a systematic search of all executions with a limited number of forced context switches (3, or 2 for Steal and Swallow, which are larger), and 200,000 random executions with no such limit.

The script then plants 31 bugs, one at a time: 11 in the deque and 20 in the sleep protocol. It checks that the expected ones are caught, using the same two searches with one forced switch fewer.

## Limits

- This is evidence, not a proof. The scenarios are small, and executions that need more forced switches than the limit are only sampled.
- Two weakened orderings in the deque are **not** caught: a relaxed load of `top_` in `steal()` and in `push()`. Either this checker cannot show the failure or these scenarios do not reach it. Do not read the result as permission to weaken them.
- Relacy runs an execution as one sequence of steps, so it cannot produce every behaviour that the C++ memory model allows.
- The two parts are checked separately, not together. Exceptions, running out of memory, `TaskGraph` and tasks that start other tasks are not covered.
- In Swallow, the helper thread starts at the moment it finishes the group's last task. Reaching that moment from an empty pool needs more forced switches than the search allows.
