# Atlas research report

Research theme: adaptive scheduling in irregular computational workloads. Two experiments exist. Both are single-machine studies on one laptop (Intel Core i7-11800H, Windows 11, GCC 14.2); neither supports general conclusions.

## E1 audit (exploratory pilot, label kept)

Report: `research/reports/E1_pilot_report.md`. Audit findings from this phase:

| Item | Finding |
|---|---|
| Registration | **Not** strictly pre-registered. H1 was written after a first (superseded) run whose data the author had seen; this disclosure is in `H1_schedules.md`. E1 therefore stays labelled *exploratory pilot*. |
| Provenance | Three runs; runs 1 and 2 are kept in `research/results/superseded/` with explanations (a harness flaw and a real runtime defect, both fixed and covered by tests). Run 3 is the reported one. |
| Statistics | 10 repetitions per cell, bootstrap CIs of the median, no multiple-comparison correction, no blocking against drift. Hence exploratory. |
| Noise control | p = 1 spread was used as a noise floor. E2 shows this proxy is unreliable when schedules change code generation (see below). |
| Conclusions drawn | Only pilot observations; no general claims were made. No change needed to that wording. |

## E2 (prospective on this machine): what was done

Hypotheses H2a–H2d, decision rules, run protocol, runner and analysis script were committed (`87aba29`) before any E2 data existed. Design improvements over E1: five randomized blocks (30 samples per cell), Holm correction, explicit equivalence margins, explicit noise flags. Full report: `research/reports/E2_report.md`; raw data and generated analysis in `research/results/20261123T204852Z_scheduling-E2/`.

### Results (mechanical outcomes under the registered rules)

| Hypothesis | Outcome | Notes |
|---|---|---|
| H2a: uniform, static not slower than dynamic64 by > 5% at p = 4, 8, 16 | **Refuted** | held at p = 4, 8 (static slightly faster), failed at p = 16 (static 1.46× slower) |
| H2b: linear, dynamic faster than static at p = 16 | **Supported** | ratio 1.68 [1.65, 1.71] |
| H2c: heavy_tail, dynamic64 faster than static at p = 8, 16 | **Supported** | 1.12 and 1.64; the p = 8 effect is near the drift level |
| H2d: central_queue ≈ work_stealing for static/dynamic on uniform | **Refuted** | central queue 27–63% slower in three of four tests |

The run was flagged **NOISY** by the registered rule, mainly through one outlier group and large block-to-block drift. Effect sizes of 12–68% exceed the 4–7% p = 1 spread of the clean groups, so outcomes are reported, with the caveat attached to each.

### What was learned about the method

- The p = 1 "identical work" noise control is invalid for the uniform workload: guided/recursive ran about 40% slower than static/dynamic at p = 1 in every block. A follow-up must use a different noise control (for example repeating the *same* configuration in several blocks).
- Block drift above 10% was common (131 of 192 cells). Longer or interleaved runs, a pinned frequency and a quiet machine are needed for tighter margins.

### What cannot be claimed

- Nothing about other machines, other operating systems, compilers or workloads.
- No mechanism is established for the p = 16 static slowdown (hyper-thread imbalance is a hypothesis) or the central-queue slowdown (unknown).
- E2 is not an independent confirmation of E1: the author had seen E1 and the same laptop was used.

### Next experiments (not run)

E2b: repeat the E2 protocol unchanged on a different machine (ideally Linux, fixed frequency). E3: pinned physical-core vs hyper-thread runs to test the static p = 16 explanation; grain sweep. Write hypotheses before running, as for E2.

## Reproducing

```sh
python research/experiment_scripts/run_E2.py --build-dir build/release   # about 7 minutes on the test machine; writes research/results/<UTC>_scheduling-E2
python research/experiment_scripts/analyze_E2.py research/results/<that directory>
```
