# H2: Prospective hypotheses for experiment E2

**Registration status.** These hypotheses, the decision rules, the run protocol and the analysis script were written and committed to git **before any E2 measurement existed**. The commit that contains this file is the registration; `research/results/*E2*/` must be newer than it (`git log` shows the order).

**Disclosure of prior knowledge.** The author had already seen E1 pilot data on the same machine, so E2 is *prospective with respect to E2 data* but *not blind to E1*. The hypotheses below are restatements of H1a-H1d, sharpened with explicit margins. E2 differs from E1 in design (see below), not in what is being asked. A fully independent confirmation still needs a different machine (E2b); until then E2 can only support or fail to support the claims **on this one laptop**.

## Question

Does the choice of loop schedule (and, secondarily, pool scheduler) change the run time of a compute-bound parallel loop with a given iteration-cost distribution, by more than measurement noise?

## Design changes from E1 (to address E1's limitations)

| E1 limitation | E2 design |
|---|---|
| 10 repetitions, one contiguous block per configuration, so slow drift (thermal, boost, background load) can masquerade as an effect | 5 independent **blocks**, each 6 repetitions after 2 warm-up runs; blocks are separate processes, run in a **seeded random order of thread counts**, 30 samples per configuration in total |
| No check that drift is small | Block effect tested explicitly (`H2-noise`) and reported; a configuration whose between-block spread exceeds 10% is flagged |
| No multiple-comparison control | Holm correction over the confirmatory tests below |
| Verdicts by eye on overlapping CIs | Pre-specified decision rules (below) |

Fixed (unchanged from E1): workload `research.irregular_loop`, n = 200,000, distributions {uniform, linear, heavy_tail}, seed 2026, `sizes = medium`; schedules {static, dynamic, guided, recursive}; grain {auto, 64}; execution inside a pool worker.
Variables: threads p ∈ {1, 4, 8, 16}; pool scheduler ∈ {work_stealing, central_queue}.

## Statistics

For every configuration, pool all 30 samples across blocks. For a comparison of configuration X against configuration Y at the same (distribution, threads, scheduler) the effect is the ratio `R = median(T_Y) / median(T_X)` (R > 1: X faster), with a 95% bootstrap CI (5000 resamples of both sample sets, seed 20261124). A **superiority** claim "X faster than Y" requires the CI lower bound > 1.00. An **equivalence** claim requires the whole CI inside [1/1.05, 1.05] (5% margin). Confirmatory p-values use a one-sided bootstrap (fraction of resamples with R ≤ 1, or outside the margin for equivalence) and are adjusted with the Holm method across the four hypotheses' tests together (family-wise α = 0.05).

## Confirmatory hypotheses

All at pool scheduler `work_stealing`.

| ID | Hypothesis | Tests | Supported if | Refuted if |
|---|---|---|---|---|
| H2a | **uniform**: `static` (grain auto) is not slower than `dynamic` (grain 64) by more than 5% (non-inferiority) | p ∈ {4, 8, 16} | at all three p the upper CI bound of `T_static/T_dynamic` ≤ 1.05 (Holm-adjusted p < 0.05) | at any p the whole CI lies above 1.05 |
| H2b | **linear**, grain auto: `dynamic` is faster than `static` at p = 16 | p = 16 | lower CI bound of `T_static/T_dynamic` > 1 (Holm-adjusted p < 0.05) | CI entirely below 1, or entirely inside the equivalence margin |
| H2c | **heavy_tail**: `dynamic` with grain 64 is faster than `static` | p ∈ {8, 16} | superiority at both p (Holm-adjusted) | at either p the CI lies entirely below 1 or entirely inside the equivalence margin |
| H2d | For `static` and `dynamic` (grain 64) on **uniform**, `central_queue` and `work_stealing` are equivalent (5% margin) | p ∈ {4, 16} | equivalence holds for both schedules at both p | any CI outside the margin |

A hypothesis is reported as **supported**, **refuted** or **inconclusive** (neither). *Inconclusive is a legitimate outcome and will be reported as such.*

## Exploratory (no claims; descriptive only)

All other (distribution, schedule, grain, scheduler, threads) comparisons, speedup curves, `recursive` and `guided` behaviour, and the grain effect are reported descriptively with CIs and are **not** tested. Any pattern noticed here is a hypothesis for E3, not a finding.

## Noise controls

- `H2-noise`: at p = 1 every schedule performs identical work for a distribution, so the max/min ratio of medians across schedules and the block-to-block spread estimate machine noise. If the p = 1 spread exceeds 10%, the run is flagged as **noisy**; the report must say so and confirmatory outcomes with margins ≤ the noise are labelled inconclusive.
- The machine is left idle during the run; frequency and boost are not controlled (stated limitation).

## Stopping rule and deviations

No samples are discarded except instances that fail verification (reported). Data collection is exactly the protocol in `experiment_configs/scheduling_E2.cfg` and `experiment_scripts/run_E2.py`; the run is done once. If it must be repeated (crash, interference), the failed attempt is kept under `research/results/superseded/` and reported. Any deviation from this document is listed in the E2 report.
