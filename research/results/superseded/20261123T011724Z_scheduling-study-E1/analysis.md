# Analysis: scheduling-study-E1

Source: `research/results/20261123T011724Z_scheduling-study-E1/results.json` (timestamp 2026-11-23T01:20:11Z, CPU 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz, 16 logical cores, gcc 14.2.0, 10 repetitions after 2 warm-up runs).

All numbers below are computed from the stored samples. Brackets give 95% bootstrap confidence intervals of the median.

## Noise floor (single-thread control)

At 1 thread, all configurations of a distribution do identical work, so the spread of their medians shows how much the machine itself varies.

| distribution | configurations | min median (ms) | max median (ms) | max / min |
|---|---|---|---|---|
| heavy_tail | 16 | 116.42 | 173.98 | 1.49 |
| linear | 16 | 110.81 | 133.65 | 1.21 |
| uniform | 16 | 103.71 | 136.93 | 1.32 |

Differences between configurations that are smaller than this ratio cannot be attributed to the schedule on this machine.

## Scheduler `central_queue`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.77 | 2.87 | 5.82 | 9.02 |
| heavy_tail | dynamic | 1.00 | 1.72 | 3.31 | 7.56 | 12.65 |
| heavy_tail | guided | 1.00 | 1.43 | 3.30 | 6.73 | 9.71 |
| heavy_tail | recursive | 1.00 | 0.82 | 2.89 | 6.25 | 9.29 |
| linear | static | 1.00 | 1.83 | 3.10 | 6.27 | 9.12 |
| linear | dynamic | 1.00 | 1.81 | 3.43 | 6.47 | 10.49 |
| linear | guided | 1.00 | 1.60 | 2.98 | 5.95 | 9.33 |
| linear | recursive | 1.00 | 0.92 | 2.25 | 5.31 | 9.63 |
| uniform | static | 1.00 | 1.49 | 2.24 | 5.07 | 7.33 |
| uniform | dynamic | 1.00 | 1.72 | 2.57 | 4.57 | 8.13 |
| uniform | guided | 1.00 | 1.70 | 2.83 | 5.78 | 8.67 |
| uniform | recursive | 1.00 | 1.01 | 1.96 | 4.81 | 8.86 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.12 | 1.16 | 0.97 | 0.86 | 0.80 |
| heavy_tail | guided | 1.00 | 1.23 | 0.87 | 0.86 | 0.93 |
| heavy_tail | recursive | 1.04 | 2.24 | 1.03 | 0.97 | 1.01 |
| linear | dynamic | 0.99 | 1.00 | 0.90 | 0.96 | 0.86 |
| linear | guided | 0.91 | 1.04 | 0.95 | 0.96 | 0.89 |
| linear | recursive | 0.91 | 1.82 | 1.25 | 1.08 | 0.86 |
| uniform | dynamic | 0.93 | 0.81 | 0.81 | 1.04 | 0.84 |
| uniform | guided | 1.05 | 0.92 | 0.83 | 0.93 | 0.89 |
| uniform | recursive | 1.02 | 1.51 | 1.17 | 1.08 | 0.85 |

## Scheduler `central_queue`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.65 | 2.48 | 5.26 | 8.15 |
| heavy_tail | dynamic | 1.00 | 1.74 | 3.13 | 6.50 | 10.58 |
| heavy_tail | guided | 1.00 | 1.41 | 3.31 | 6.70 | 10.49 |
| heavy_tail | recursive | 1.00 | 1.05 | 3.42 | 6.63 | 10.35 |
| linear | static | 1.00 | 1.19 | 1.53 | 2.84 | 4.99 |
| linear | dynamic | 1.00 | 1.75 | 3.05 | 6.47 | 9.72 |
| linear | guided | 1.00 | 1.60 | 2.95 | 5.92 | 9.20 |
| linear | recursive | 1.00 | 0.99 | 2.75 | 5.35 | 9.59 |
| uniform | static | 1.00 | 1.74 | 2.61 | 5.67 | 8.94 |
| uniform | dynamic | 1.00 | 1.56 | 2.36 | 4.78 | 8.48 |
| uniform | guided | 1.00 | 1.68 | 2.52 | 4.91 | 8.64 |
| uniform | recursive | 1.00 | 1.07 | 2.59 | 5.78 | 8.78 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.19 | 1.14 | 0.95 | 0.96 | 0.92 |
| heavy_tail | guided | 1.13 | 1.33 | 0.85 | 0.89 | 0.88 |
| heavy_tail | recursive | 1.20 | 1.88 | 0.87 | 0.95 | 0.94 |
| linear | dynamic | 1.21 | 0.82 | 0.60 | 0.53 | 0.62 |
| linear | guided | 1.11 | 0.82 | 0.57 | 0.53 | 0.60 |
| linear | recursive | 1.03 | 1.24 | 0.57 | 0.55 | 0.54 |
| uniform | dynamic | 0.88 | 0.98 | 0.97 | 1.04 | 0.93 |
| uniform | guided | 0.86 | 0.89 | 0.89 | 0.99 | 0.89 |
| uniform | recursive | 0.91 | 1.48 | 0.92 | 0.90 | 0.93 |

## Scheduler `work_stealing`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.70 | 3.33 | 5.86 | 8.24 |
| heavy_tail | dynamic | 1.00 | 1.62 | 3.01 | 6.37 | 10.24 |
| heavy_tail | guided | 1.00 | 2.06 | 4.32 | 7.26 | 12.13 |
| heavy_tail | recursive | 1.00 | 1.20 | 3.61 | 6.77 | 11.54 |
| linear | static | 1.00 | 1.59 | 2.86 | 5.55 | 9.83 |
| linear | dynamic | 1.00 | 1.51 | 3.04 | 6.24 | 9.63 |
| linear | guided | 1.00 | 1.88 | 3.18 | 7.00 | 11.37 |
| linear | recursive | 1.00 | 1.01 | 2.89 | 5.93 | 9.55 |
| uniform | static | 1.00 | 1.73 | 3.03 | 5.62 | 9.53 |
| uniform | dynamic | 1.00 | 1.46 | 3.60 | 6.60 | 11.17 |
| uniform | guided | 1.00 | 2.00 | 3.90 | 7.39 | 14.51 |
| uniform | recursive | 1.00 | 1.17 | 3.49 | 7.53 | 14.92 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 0.95 | 1.00 | 1.05 | 0.88 | 0.77 |
| heavy_tail | guided | 1.09 | 0.90 | 0.84 | 0.88 | 0.74 |
| heavy_tail | recursive | 1.04 | 1.48 | 0.96 | 0.90 | 0.74 |
| linear | dynamic | 1.03 | 1.09 | 0.97 | 0.92 | 1.05 |
| linear | guided | 1.13 | 0.95 | 1.01 | 0.90 | 0.98 |
| linear | recursive | 1.04 | 1.62 | 1.02 | 0.97 | 1.07 |
| uniform | dynamic | 1.05 | 1.24 | 0.89 | 0.90 | 0.90 |
| uniform | guided | 1.15 | 0.99 | 0.89 | 0.87 | 0.75 |
| uniform | recursive | 1.15 | 1.69 | 1.00 | 0.85 | 0.73 |

## Scheduler `work_stealing`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.96 | 3.45 | 5.91 | 7.94 |
| heavy_tail | dynamic | 1.00 | 1.45 | 3.11 | 5.58 | 9.62 |
| heavy_tail | guided | 1.00 | 2.39 | 5.09 | 8.95 | 13.76 |
| heavy_tail | recursive | 1.00 | 2.22 | 3.80 | 6.19 | 11.74 |
| linear | static | 1.00 | 1.36 | 2.14 | 3.74 | 6.77 |
| linear | dynamic | 1.00 | 1.70 | 3.04 | 6.35 | 11.29 |
| linear | guided | 1.00 | 1.66 | 2.59 | 5.68 | 8.36 |
| linear | recursive | 1.00 | 1.22 | 2.99 | 6.62 | 11.38 |
| uniform | static | 1.00 | 1.88 | 3.69 | 6.41 | 11.64 |
| uniform | dynamic | 1.00 | 1.89 | 3.53 | 6.71 | 11.18 |
| uniform | guided | 1.00 | 1.95 | 3.76 | 6.97 | 13.16 |
| uniform | recursive | 1.00 | 1.23 | 3.47 | 6.82 | 14.07 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 0.87 | 1.18 | 0.97 | 0.92 | 0.72 |
| heavy_tail | guided | 1.30 | 1.07 | 0.89 | 0.86 | 0.75 |
| heavy_tail | recursive | 1.06 | 0.93 | 0.96 | 1.01 | 0.71 |
| linear | dynamic | 1.01 | 0.81 | 0.71 | 0.60 | 0.61 |
| linear | guided | 0.90 | 0.73 | 0.74 | 0.59 | 0.73 |
| linear | recursive | 1.07 | 1.19 | 0.77 | 0.61 | 0.64 |
| uniform | dynamic | 1.03 | 1.02 | 1.07 | 0.98 | 1.07 |
| uniform | guided | 1.07 | 1.03 | 1.05 | 0.99 | 0.95 |
| uniform | recursive | 1.03 | 1.57 | 1.09 | 0.97 | 0.85 |

## Median times (ms) with 95% CI, largest thread count

| scheduler | grain | distribution | schedule | median | CI |
|---|---|---|---|---|---|
| central_queue | 64 | heavy_tail | static | 14.72 | [13.60, 16.18] |
| central_queue | 64 | heavy_tail | dynamic | 11.80 | [11.47, 12.16] |
| central_queue | 64 | heavy_tail | guided | 13.66 | [13.52, 17.04] |
| central_queue | 64 | heavy_tail | recursive | 14.81 | [13.82, 15.60] |
| central_queue | 64 | linear | static | 14.38 | [13.43, 16.55] |
| central_queue | 64 | linear | dynamic | 12.38 | [11.78, 12.66] |
| central_queue | 64 | linear | guided | 12.82 | [12.55, 13.05] |
| central_queue | 64 | linear | recursive | 12.42 | [11.88, 12.79] |
| central_queue | 64 | uniform | static | 15.15 | [14.48, 16.01] |
| central_queue | 64 | uniform | dynamic | 12.75 | [12.28, 13.57] |
| central_queue | 64 | uniform | guided | 13.49 | [13.17, 14.00] |
| central_queue | 64 | uniform | recursive | 12.82 | [12.13, 13.28] |
| central_queue | auto | heavy_tail | static | 14.52 | [13.90, 15.47] |
| central_queue | auto | heavy_tail | dynamic | 13.35 | [12.82, 13.75] |
| central_queue | auto | heavy_tail | guided | 12.77 | [12.24, 13.41] |
| central_queue | auto | heavy_tail | recursive | 13.68 | [12.47, 14.91] |
| central_queue | auto | linear | static | 22.21 | [21.39, 23.23] |
| central_queue | auto | linear | dynamic | 13.75 | [13.47, 14.36] |
| central_queue | auto | linear | guided | 13.34 | [13.07, 13.93] |
| central_queue | auto | linear | recursive | 11.95 | [11.76, 12.70] |
| central_queue | auto | uniform | static | 14.18 | [13.63, 14.67] |
| central_queue | auto | uniform | dynamic | 13.14 | [12.89, 13.68] |
| central_queue | auto | uniform | guided | 12.62 | [12.09, 12.91] |
| central_queue | auto | uniform | recursive | 13.18 | [12.47, 13.88] |
| work_stealing | 64 | heavy_tail | static | 15.54 | [14.80, 16.90] |
| work_stealing | 64 | heavy_tail | dynamic | 11.92 | [11.55, 12.29] |
| work_stealing | 64 | heavy_tail | guided | 11.51 | [11.29, 11.94] |
| work_stealing | 64 | heavy_tail | recursive | 11.53 | [11.22, 11.75] |
| work_stealing | 64 | linear | static | 11.46 | [10.53, 12.25] |
| work_stealing | 64 | linear | dynamic | 12.05 | [11.46, 12.44] |
| work_stealing | 64 | linear | guided | 11.19 | [10.60, 11.68] |
| work_stealing | 64 | linear | recursive | 12.21 | [11.72, 12.35] |
| work_stealing | 64 | uniform | static | 12.39 | [11.77, 14.03] |
| work_stealing | 64 | uniform | dynamic | 11.15 | [10.96, 11.64] |
| work_stealing | 64 | uniform | guided | 9.32 | [8.82, 9.87] |
| work_stealing | 64 | uniform | recursive | 9.07 | [8.92, 9.56] |
| work_stealing | auto | heavy_tail | static | 16.81 | [15.55, 17.50] |
| work_stealing | auto | heavy_tail | dynamic | 12.11 | [11.88, 12.41] |
| work_stealing | auto | heavy_tail | guided | 12.64 | [12.34, 13.30] |
| work_stealing | auto | heavy_tail | recursive | 12.00 | [11.49, 12.49] |
| work_stealing | auto | linear | static | 18.40 | [17.39, 19.07] |
| work_stealing | auto | linear | dynamic | 11.16 | [10.59, 11.64] |
| work_stealing | auto | linear | guided | 13.42 | [12.65, 13.59] |
| work_stealing | auto | linear | recursive | 11.74 | [11.38, 11.96] |
| work_stealing | auto | uniform | static | 10.99 | [10.15, 12.44] |
| work_stealing | auto | uniform | dynamic | 11.73 | [11.41, 11.96] |
| work_stealing | auto | uniform | guided | 10.41 | [10.11, 11.27] |
| work_stealing | auto | uniform | recursive | 9.33 | [9.22, 9.62] |

