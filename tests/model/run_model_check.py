#!/usr/bin/env python3
"""Check the thread pool's deque and its sleep/wake-up protocol with Relacy.

The code is copied from the real source, so the check follows it. Only the
types, and a few constants and names listed in the extract functions, change.
Each planted bug below is then checked as well: a checker that cannot find a
known bug proves little. See tests/model/README.md.

Usage: python tests/model/run_model_check.py --relacy DIR [--cxx g++] [--jobs N]
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
RUNTIME = HERE.parents[1] / "src" / "runtime"
SOURCE = RUNTIME / "thread_pool.cpp"
GROUP_SOURCE = RUNTIME / "task_group.cpp"
RANDOM_RUNS = 200_000
MO = "std::memory_order_"
PUSH, POP, STEAL, GROW = "void push(", "void* pop(", "void* steal(", "Array* grow("

# name: (function, original text, replacement, whether Relacy must catch it)
DEQUE_BUGS = {
    "push_bottom_relaxed": (PUSH, f"bottom_.store(b + 1, {MO}release)", f"bottom_.store(b + 1, {MO}relaxed)", True),
    "pop_bottom_release": (POP, f"bottom_.store(b, {MO}seq_cst)", f"bottom_.store(b, {MO}release)", True),
    "pop_top_acquire": (POP, f"top_.load({MO}seq_cst)", f"top_.load({MO}acquire)", True),
    "pop_without_cas": (
        POP,
        f"top_.compare_exchange_strong(t, t + 1, {MO}seq_cst,\n"
        f"                                        {MO}relaxed)",
        f"(top_.store(t + 1, {MO}seq_cst), true)",
        True,
    ),
    "steal_bottom_relaxed": (STEAL, f"bottom_.load({MO}seq_cst)", f"bottom_.load({MO}relaxed)", True),
    "steal_bottom_acquire": (STEAL, f"bottom_.load({MO}seq_cst)", f"bottom_.load({MO}acquire)", True),
    "steal_array_relaxed": (STEAL, f"array_.load({MO}acquire)", f"array_.load({MO}relaxed)", True),
    "grow_array_relaxed": (GROW, f"array_.store(raw, {MO}release)", f"array_.store(raw, {MO}relaxed)", True),
    "grow_skips_first": (GROW, "i = t; i < b", "i = t + 1; i < b", True),
    # Not caught: reported so that the gap stays visible.
    "steal_top_relaxed": (STEAL, f"top_.load({MO}seq_cst)", f"top_.load({MO}relaxed)", False),
    "push_top_relaxed": (PUSH, f"top_.load({MO}acquire)", f"top_.load({MO}relaxed)", False),
}


SLEEP_BUGS = {
    # Without the lock, a wake-up can fall between a worker's check and its sleep.
    "post_notify_unlocked": (
        "post", "std::lock_guard<std::mutex> lock(sleep_mutex_);\n      sleep_cv_", "sleep_cv_", True),
    "post_never_notifies": ("post", f"sleeping_.load({MO}seq_cst) > 0", "false", True),
    "post_queued_relaxed": ("post", f"queued_.fetch_add(1, {MO}seq_cst)", f"queued_.fetch_add(1, {MO}relaxed)", True),
    "post_sleeping_relaxed": ("post", f"sleeping_.load({MO}seq_cst)", f"sleeping_.load({MO}relaxed)", True),
    "post_ignores_stopping": ("post", f"stopping_.load({MO}seq_cst)", "false", True),
    "post_stopping_relaxed": ("post", f"stopping_.load({MO}seq_cst)", f"stopping_.load({MO}relaxed)", True),
    "worker_sleeping_relaxed": (
        "worker_loop", f"sleeping_.fetch_add(1, {MO}seq_cst)", f"sleeping_.fetch_add(1, {MO}relaxed)", True),
    "worker_queued_relaxed": ("worker_loop", f"queued_.load({MO}seq_cst)", f"queued_.load({MO}relaxed)", True, 2),
    "worker_ignores_stopping": ("worker_loop", f" ||\n                 stopping_.load({MO}seq_cst)", "", True),
    "waiter_ignores_group": ("wait_for_work_or_done", f"outstanding.load({MO}seq_cst) == 0 ||", "", True),
    "waiter_keeps_wakeup": ("pass_on_wakeup", f"queued_.load({MO}seq_cst) > 0", "false", True),
    "group_end_wakes_one": ("notify_waiters", "notify_all", "notify_one", True),
    "group_end_unlocked": ("notify_waiters", "std::lock_guard<std::mutex> lock(sleep_mutex_);", "", True),
    "group_waiters_relaxed": ("finish", f"waiters.load({MO}seq_cst)", f"waiters.load({MO}relaxed)", True),
    "group_done_relaxed": (
        "wait_impl", f"while (state.outstanding.load({MO}acquire)", f"while (state.outstanding.load({MO}relaxed)", True),
    "shutdown_wakes_one": ("shutdown", "sleep_cv_.notify_all", "sleep_cv_.notify_one", True),
    "shutdown_unlocked": ("shutdown", "std::lock_guard<std::mutex> lock(sleep_mutex_);", "", True),
    "shutdown_skips_posters": ("shutdown", f"external_posters_.load({MO}seq_cst) != 0", "false", True),
    "idle_notify_unlocked": ("finish_pending", "std::lock_guard<std::mutex> lock(idle_mutex_);", "", True),
    "idle_pending_relaxed": ("wait_idle", f"pending_.load({MO}acquire)", f"pending_.load({MO}relaxed)", True),
}

# Functions of ThreadPool::Impl used by sleep_model.cpp. Construction, run_task
# and statistics are replaced there.
POOL_FUNCTIONS = [
    "post", "try_run_one", "wait_idle", "shutdown", "wait_for_work_or_done", "notify_waiters", "pass_on_wakeup",
    "next_random", "consumed", "take_from_victim", "steal", "find_task", "find_task_external", "finish_pending",
    "spin_for_work", "worker_loop",
]  # fmt: skip


def replace_once(text, old, new, count=1):
    if text.count(old) != count:
        sys.exit(f"error: expected {old!r} {count} time(s) in the source; update {Path(__file__).name}")
    return text.replace(old, new)


def find(pattern, text, what):
    match = re.search(pattern, text, re.S | re.M)
    if not match:
        sys.exit(f"error: {what} not found; update {Path(__file__).name}")
    return match.group(0)


def to_relacy(code):
    for old, new in [
        (MO, "rl::mo_"),
        ("std::atomic<", "rl::atomic<"),
        ("std::lock_guard<std::mutex>", "Guard"),
        ("std::unique_lock<std::mutex>", "Lock"),
        ("std::this_thread::yield()", "model_yield()"),
    ]:
        code = code.replace(old, new)
    return code + "\n"


def extract_deque(bug=None):
    code = find(r"^class ChaseLevDeque \{.*?^\};$", SOURCE.read_text(encoding="utf-8"), "class ChaseLevDeque")
    code = replace_once(code, "kInitialCapacity = 256", "kInitialCapacity = 2")
    # C++20 zero-initialises the slots; Relacy has to be told.
    code = replace_once(
        code,
        "static_cast<std::size_t>(cap))) {}",
        "static_cast<std::size_t>(cap))) {\n"
        f"      for (std::int64_t i = 0; i < cap; ++i) slots[i].store(nullptr, {MO}relaxed);\n    }}",
    )
    if bug:
        function, old, new, _ = DEQUE_BUGS[bug]
        start = code.index(function)
        end = code.index("\n  }\n", start)
        code = code[:start] + replace_once(code[start:end], old, new) + code[end:]
    return {"DEQUE_INC": to_relacy(code)}


def extract_sleep(bug=None):
    pool = SOURCE.read_text(encoding="utf-8")
    pool = pool[pool.index("class ThreadPool::Impl {") :]
    group = GROUP_SOURCE.read_text(encoding="utf-8")
    code = {
        name: find(rf"^  [\w:]+ {name}\([^;]*?\{{\n.*?^  \}}$", pool, f"ThreadPool::Impl::{name}")
        for name in POOL_FUNCTIONS
    }
    code["finish"] = find(r"^void TaskGroup::finish\(.*?^\}$", group, "TaskGroup::finish")
    # Leave out the part that rethrows a task's exception.
    wait = find(r"^void TaskGroup::wait_impl\(.*?(?=^  std::exception_ptr error;$)", group, "TaskGroup::wait_impl")
    code["wait_impl"] = wait + "}"
    if bug:
        function, old, new, _, *count = SLEEP_BUGS[bug]
        code[function] = replace_once(code[function], old, new, *count)
    code["wait_impl"] = replace_once(replace_once(code["wait_impl"], "bool rethrow", ""), "k < 2048", "k < 1")
    # sleep_model.cpp wraps these two to yield when a failed search is repeated.
    for name in ("find_task", "find_task_external"):
        code[name] = replace_once(code[name], f"bool {name}(", f"bool {name}_real(")
    return {
        "POOL_INC": to_relacy("\n".join(code[name] for name in POOL_FUNCTIONS)),
        "GROUP_INC": to_relacy(code["finish"] + "\n" + code["wait_impl"]),
    }


# Scenario: context bound of the systematic search. Planted bugs get one less.
SUITES = {
    "deque": ("deque_model.cpp", extract_deque, DEQUE_BUGS, {"Last": 3, "Grow": 3, "Thieves": 3, "Reuse": 3}),
    "sleep and wake-up": (
        "sleep_model.cpp", extract_sleep, SLEEP_BUGS, {"Idle": 3, "Group": 3, "Late": 3, "Steal": 2, "Swallow": 2}),
}


def build(args, work, suite, bug):
    model, extract, _, _ = SUITES[suite]
    stem = f"{Path(model).stem}_{bug or 'atlas'}"
    defines = []
    for macro, code in extract(bug).items():
        inc = work / f"{stem}_{macro}.inc"
        inc.write_text(code, encoding="utf-8")
        defines.append(f'-D{macro}="{inc.as_posix()}"')
    exe = work / f"{stem}.exe"
    # -fpermissive: Relacy casts a pointer to long, which is 32 bits on Windows.
    # _FORTIFY_SOURCE (on by default on Ubuntu) aborts on the longjmp calls that
    # Relacy uses to switch between its simulated threads.
    subprocess.run(
        [args.cxx, "-std=c++20", "-O2", "-w", "-fpermissive", "-U_FORTIFY_SOURCE", *defines,
         f"-I{args.relacy}", str(HERE / model), "-o", str(exe)],
        check=True,
    )
    return exe


def run(job):
    exe, scenario, mode, amount = job
    done = subprocess.run([str(exe), scenario, mode, str(amount)], capture_output=True, text=True, timeout=600)
    if done.returncode not in (0, 1) or not done.stdout.startswith(scenario):
        sys.exit(f"error: {exe.stem} {scenario} stopped with code {done.returncode}: {done.stderr}")
    return done.returncode == 0, done.stdout.strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--relacy", required=True, type=Path, help="directory that contains relacy/relacy.hpp")
    parser.add_argument("--cxx", default="g++")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    args = parser.parse_args()
    if not (args.relacy / "relacy" / "relacy.hpp").is_file():
        parser.error(f"no relacy/relacy.hpp in {args.relacy}")

    failed = False
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(args.jobs) as pool:
        keys = [(suite, bug) for suite in SUITES for bug in (None, *SUITES[suite][2])]
        exes = dict(zip(keys, pool.map(lambda key: build(args, Path(tmp), *key), keys)))
        real = {
            suite: [
                pool.submit(run, (exes[suite, None], s, *mode))
                for s, bound in scenarios.items()
                for mode in (("bound", bound), ("random", RANDOM_RUNS))
            ]
            for suite, (_, _, _, scenarios) in SUITES.items()
        }
        planted = {
            (suite, bug): [
                (s, pool.submit(run, (exes[suite, bug], s, *mode)))
                for s, bound in SUITES[suite][3].items()
                for mode in (("bound", bound - 1), ("random", RANDOM_RUNS))
            ]
            for suite, bug in keys
            if bug
        }
        for suite, (_, _, bugs, _) in SUITES.items():
            print(f"Atlas {suite}")
            for job in real[suite]:
                ok, line = job.result()
                print(f"  {line}")
                failed |= not ok
            print(f"Planted bugs: {suite}")
            for bug, (_, _, _, expected, *_) in bugs.items():
                found = list(dict.fromkeys(s for s, job in planted[suite, bug] if not job.result()[0]))
                note = "" if bool(found) == expected else "  <- UNEXPECTED"
                print(f"  {bug}: {'caught by ' + ', '.join(found) if found else 'not caught'}{note}")
                failed |= bool(found) != expected
    print("FAILED" if failed else "PASSED")
    return failed


if __name__ == "__main__":
    sys.exit(main())
