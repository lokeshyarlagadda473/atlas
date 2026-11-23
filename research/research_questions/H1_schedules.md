# H1: Hypotheses for RQ1

**Registration status (disclosed):** these hypotheses were written *after* a first E1 run that was later superseded (see `research/results/superseded/README.md`), and *before* the corrected E1 run. The superseded data was visible while writing, so this is **not** a strict pre-registration, and E1 outcomes are exploratory. A strict test needs a new run on a different machine (E1b).

| ID | Hypothesis | Measured by | Would be refuted if |
|---|---|---|---|
| H1a | For the **uniform** distribution, `static` is at least as fast as the other schedules at every thread count. | time relative to static | another schedule is faster than static with non-overlapping 95% CIs at ≥ 2 thread counts |
| H1b | For the **linear** distribution with grain = auto, `static` speedup at 16 threads is lower than that of `dynamic`, `guided` and `recursive`, because the last block holds the most work. | speedup at p = 16 | static's speedup is within the CI of the best dynamic schedule |
| H1c | For **heavy_tail**, `dynamic` with small grain (64) outperforms `static`. | time relative to static, grain 64 | relative time ≥ 1 at p ≥ 4 |
| H1d | `central_queue` and `work_stealing` perform the same for `static` and `dynamic` (only P tasks are created per loop), but differ for `recursive` (many tasks). | cross-scheduler ratio | non-recursive ratios differ by more than measurement noise |

## Analysis plan

- Primary statistic: median of 10 repetitions; 95% bootstrap CI of the median (2000 resamples, seed 12345).
- Treat a difference as real only if the CIs do not overlap **and** the difference exceeds the machine noise floor, estimated from the spread of p = 1 medians across schedules (which do identical work).
- No multiple-comparison correction is applied in the pilot, so pilot outcomes are exploratory only.
