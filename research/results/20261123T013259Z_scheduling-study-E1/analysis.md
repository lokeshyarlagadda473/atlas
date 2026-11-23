# Analysis: scheduling-study-E1

Source: `research/results/20261123T013259Z_scheduling-study-E1/results.json` (timestamp 2026-11-23T01:35:48Z, CPU 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz, 16 logical cores, gcc 14.2.0, 10 repetitions after 2 warm-up runs).

All numbers below are computed from the stored samples. Brackets give 95% bootstrap confidence intervals of the median.

## Noise floor (single-thread control)

At 1 thread, all configurations of a distribution do identical work, so the spread of their medians shows how much the machine itself varies.

| distribution | configurations | min median (ms) | max median (ms) | max / min |
|---|---|---|---|---|
| heavy_tail | 16 | 114.52 | 147.82 | 1.29 |
| linear | 16 | 116.47 | 140.25 | 1.20 |
| uniform | 16 | 104.73 | 169.37 | 1.62 |

Differences between configurations that are smaller than this ratio cannot be attributed to the schedule on this machine.

## Scheduler `central_queue`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.54 | 2.97 | 5.07 | 7.60 |
| heavy_tail | dynamic | 1.00 | 1.50 | 3.07 | 5.86 | 10.61 |
| heavy_tail | guided | 1.00 | 2.00 | 3.22 | 6.71 | 11.46 |
| heavy_tail | recursive | 1.00 | 1.65 | 3.10 | 5.51 | 8.62 |
| linear | static | 1.00 | 1.62 | 2.95 | 5.06 | 8.53 |
| linear | dynamic | 1.00 | 1.67 | 3.12 | 5.69 | 9.76 |
| linear | guided | 1.00 | 1.68 | 3.04 | 6.18 | 9.53 |
| linear | recursive | 1.00 | 1.59 | 3.06 | 5.83 | 9.13 |
| uniform | static | 1.00 | 1.80 | 3.27 | 5.98 | 10.52 |
| uniform | dynamic | 1.00 | 2.32 | 4.43 | 8.42 | 14.17 |
| uniform | guided | 1.00 | 1.72 | 3.19 | 5.64 | 10.50 |
| uniform | recursive | 1.00 | 1.76 | 3.21 | 5.54 | 10.62 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.01 | 1.04 | 0.98 | 0.88 | 0.73 |
| heavy_tail | guided | 1.17 | 0.90 | 1.08 | 0.88 | 0.77 |
| heavy_tail | recursive | 1.04 | 0.98 | 1.00 | 0.96 | 0.92 |
| linear | dynamic | 1.00 | 0.97 | 0.95 | 0.89 | 0.88 |
| linear | guided | 1.07 | 1.03 | 1.04 | 0.87 | 0.95 |
| linear | recursive | 1.03 | 1.05 | 0.99 | 0.89 | 0.96 |
| uniform | dynamic | 1.31 | 1.01 | 0.97 | 0.93 | 0.97 |
| uniform | guided | 0.94 | 0.98 | 0.96 | 1.00 | 0.94 |
| uniform | recursive | 1.00 | 1.02 | 1.02 | 1.08 | 0.99 |

## Scheduler `central_queue`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.53 | 2.89 | 5.05 | 7.45 |
| heavy_tail | dynamic | 1.00 | 1.63 | 2.89 | 5.30 | 9.11 |
| heavy_tail | guided | 1.00 | 1.73 | 2.98 | 5.85 | 10.19 |
| heavy_tail | recursive | 1.00 | 1.71 | 2.95 | 5.88 | 8.93 |
| linear | static | 1.00 | 1.22 | 1.99 | 3.20 | 6.07 |
| linear | dynamic | 1.00 | 1.71 | 3.26 | 6.10 | 10.26 |
| linear | guided | 1.00 | 1.58 | 2.79 | 5.42 | 9.37 |
| linear | recursive | 1.00 | 1.65 | 2.96 | 6.60 | 9.38 |
| uniform | static | 1.00 | 1.87 | 3.42 | 5.87 | 10.57 |
| uniform | dynamic | 1.00 | 1.94 | 3.69 | 6.37 | 11.94 |
| uniform | guided | 1.00 | 1.78 | 3.32 | 6.39 | 11.20 |
| uniform | recursive | 1.00 | 1.69 | 3.16 | 4.82 | 10.13 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.04 | 0.98 | 1.04 | 0.99 | 0.85 |
| heavy_tail | guided | 1.08 | 0.95 | 1.05 | 0.93 | 0.79 |
| heavy_tail | recursive | 1.09 | 0.98 | 1.07 | 0.94 | 0.91 |
| linear | dynamic | 1.05 | 0.75 | 0.65 | 0.55 | 0.62 |
| linear | guided | 0.91 | 0.71 | 0.65 | 0.54 | 0.59 |
| linear | recursive | 1.10 | 0.81 | 0.74 | 0.53 | 0.71 |
| uniform | dynamic | 1.06 | 1.02 | 0.98 | 0.98 | 0.94 |
| uniform | guided | 1.01 | 1.06 | 1.04 | 0.93 | 0.95 |
| uniform | recursive | 0.95 | 1.06 | 1.03 | 1.16 | 1.00 |

## Scheduler `work_stealing`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.83 | 2.62 | 5.59 | 7.74 |
| heavy_tail | dynamic | 1.00 | 1.69 | 3.48 | 6.06 | 9.79 |
| heavy_tail | guided | 1.00 | 1.66 | 3.27 | 6.11 | 10.34 |
| heavy_tail | recursive | 1.00 | 1.99 | 3.52 | 7.08 | 11.01 |
| linear | static | 1.00 | 1.44 | 3.10 | 5.65 | 8.12 |
| linear | dynamic | 1.00 | 1.65 | 3.13 | 6.07 | 10.58 |
| linear | guided | 1.00 | 1.38 | 3.23 | 6.20 | 9.30 |
| linear | recursive | 1.00 | 1.71 | 3.23 | 6.47 | 10.93 |
| uniform | static | 1.00 | 1.19 | 2.23 | 4.58 | 6.94 |
| uniform | dynamic | 1.00 | 1.60 | 3.09 | 6.21 | 10.95 |
| uniform | guided | 1.00 | 1.67 | 3.21 | 6.39 | 9.66 |
| uniform | recursive | 1.00 | 1.38 | 3.36 | 6.71 | 11.25 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 0.96 | 1.04 | 0.73 | 0.89 | 0.76 |
| heavy_tail | guided | 0.95 | 1.05 | 0.77 | 0.87 | 0.71 |
| heavy_tail | recursive | 1.07 | 0.98 | 0.80 | 0.85 | 0.75 |
| linear | dynamic | 0.99 | 0.86 | 0.98 | 0.92 | 0.76 |
| linear | guided | 1.01 | 1.06 | 0.97 | 0.92 | 0.88 |
| linear | recursive | 1.05 | 0.88 | 1.01 | 0.92 | 0.78 |
| uniform | dynamic | 1.21 | 0.90 | 0.88 | 0.90 | 0.77 |
| uniform | guided | 1.22 | 0.87 | 0.85 | 0.87 | 0.87 |
| uniform | recursive | 1.31 | 1.13 | 0.87 | 0.90 | 0.81 |

## Scheduler `work_stealing`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.62 | 3.15 | 5.32 | 8.48 |
| heavy_tail | dynamic | 1.00 | 1.89 | 3.30 | 5.69 | 10.89 |
| heavy_tail | guided | 1.00 | 1.71 | 3.03 | 5.49 | 8.40 |
| heavy_tail | recursive | 1.00 | 1.76 | 3.00 | 5.80 | 9.94 |
| linear | static | 1.00 | 0.85 | 1.85 | 3.17 | 5.47 |
| linear | dynamic | 1.00 | 1.54 | 3.01 | 5.15 | 8.91 |
| linear | guided | 1.00 | 1.43 | 2.91 | 5.35 | 8.59 |
| linear | recursive | 1.00 | 1.47 | 3.22 | 6.42 | 10.66 |
| uniform | static | 1.00 | 1.26 | 2.52 | 4.76 | 8.01 |
| uniform | dynamic | 1.00 | 1.56 | 3.21 | 6.13 | 9.83 |
| uniform | guided | 1.00 | 1.66 | 3.39 | 6.58 | 10.06 |
| uniform | recursive | 1.00 | 1.61 | 2.93 | 6.13 | 10.26 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.07 | 0.91 | 1.02 | 1.00 | 0.83 |
| heavy_tail | guided | 0.90 | 0.85 | 0.94 | 0.87 | 0.91 |
| heavy_tail | recursive | 0.95 | 0.87 | 1.00 | 0.87 | 0.81 |
| linear | dynamic | 1.00 | 0.55 | 0.62 | 0.62 | 0.62 |
| linear | guided | 1.02 | 0.61 | 0.65 | 0.60 | 0.65 |
| linear | recursive | 1.15 | 0.66 | 0.66 | 0.57 | 0.59 |
| uniform | dynamic | 1.20 | 0.97 | 0.94 | 0.93 | 0.98 |
| uniform | guided | 1.28 | 0.97 | 0.95 | 0.92 | 1.02 |
| uniform | recursive | 1.18 | 0.93 | 1.02 | 0.92 | 0.92 |

## Median times (ms) with 95% CI, largest thread count

| scheduler | grain | distribution | schedule | median | CI |
|---|---|---|---|---|---|
| central_queue | 64 | heavy_tail | static | 15.65 | [14.75, 16.50] |
| central_queue | 64 | heavy_tail | dynamic | 11.35 | [11.20, 11.67] |
| central_queue | 64 | heavy_tail | guided | 12.12 | [11.39, 12.66] |
| central_queue | 64 | heavy_tail | recursive | 14.39 | [13.15, 14.88] |
| central_queue | 64 | linear | static | 13.80 | [13.11, 14.19] |
| central_queue | 64 | linear | dynamic | 12.08 | [11.28, 12.81] |
| central_queue | 64 | linear | guided | 13.18 | [12.01, 14.19] |
| central_queue | 64 | linear | recursive | 13.27 | [12.78, 13.72] |
| central_queue | 64 | uniform | static | 12.31 | [11.44, 13.83] |
| central_queue | 64 | uniform | dynamic | 11.95 | [11.51, 12.27] |
| central_queue | 64 | uniform | guided | 11.59 | [11.35, 12.21] |
| central_queue | 64 | uniform | recursive | 12.21 | [11.85, 12.78] |
| central_queue | auto | heavy_tail | static | 15.38 | [14.74, 17.40] |
| central_queue | auto | heavy_tail | dynamic | 13.10 | [12.47, 13.49] |
| central_queue | auto | heavy_tail | guided | 12.10 | [11.88, 12.40] |
| central_queue | auto | heavy_tail | recursive | 14.02 | [12.45, 15.11] |
| central_queue | auto | linear | static | 21.01 | [20.53, 21.71] |
| central_queue | auto | linear | dynamic | 13.11 | [12.71, 13.41] |
| central_queue | auto | linear | guided | 12.43 | [11.60, 12.93] |
| central_queue | auto | linear | recursive | 14.95 | [14.64, 16.23] |
| central_queue | auto | uniform | static | 12.47 | [11.84, 13.54] |
| central_queue | auto | uniform | dynamic | 11.68 | [11.54, 12.08] |
| central_queue | auto | uniform | guided | 11.87 | [11.60, 12.26] |
| central_queue | auto | uniform | recursive | 12.42 | [11.99, 12.96] |
| work_stealing | 64 | heavy_tail | static | 17.81 | [16.34, 19.25] |
| work_stealing | 64 | heavy_tail | dynamic | 13.55 | [13.29, 14.90] |
| work_stealing | 64 | heavy_tail | guided | 12.72 | [12.41, 13.42] |
| work_stealing | 64 | heavy_tail | recursive | 13.42 | [12.18, 14.95] |
| work_stealing | 64 | linear | static | 15.76 | [14.07, 16.73] |
| work_stealing | 64 | linear | dynamic | 11.96 | [11.57, 12.69] |
| work_stealing | 64 | linear | guided | 13.93 | [12.80, 14.48] |
| work_stealing | 64 | linear | recursive | 12.30 | [11.87, 12.52] |
| work_stealing | 64 | uniform | static | 15.08 | [14.20, 16.75] |
| work_stealing | 64 | uniform | dynamic | 11.62 | [11.44, 12.13] |
| work_stealing | 64 | uniform | guided | 13.18 | [12.58, 14.02] |
| work_stealing | 64 | uniform | recursive | 12.23 | [11.85, 12.55] |
| work_stealing | auto | heavy_tail | static | 16.22 | [15.86, 18.18] |
| work_stealing | auto | heavy_tail | dynamic | 13.50 | [13.20, 14.17] |
| work_stealing | auto | heavy_tail | guided | 14.77 | [14.27, 15.24] |
| work_stealing | auto | heavy_tail | recursive | 13.12 | [12.76, 15.06] |
| work_stealing | auto | linear | static | 22.17 | [20.27, 22.72] |
| work_stealing | auto | linear | dynamic | 13.66 | [12.97, 15.02] |
| work_stealing | auto | linear | guided | 14.40 | [13.59, 15.24] |
| work_stealing | auto | linear | recursive | 13.12 | [12.56, 13.47] |
| work_stealing | auto | uniform | static | 13.56 | [12.96, 14.83] |
| work_stealing | auto | uniform | dynamic | 13.22 | [12.75, 13.99] |
| work_stealing | auto | uniform | guided | 13.78 | [13.23, 14.32] |
| work_stealing | auto | uniform | recursive | 12.53 | [12.26, 13.40] |

