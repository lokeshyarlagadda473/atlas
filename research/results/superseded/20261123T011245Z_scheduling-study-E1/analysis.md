# Analysis: scheduling-study-E1

Source: `research/results/20261123T011245Z_scheduling-study-E1/results.json` (timestamp 2026-11-23T01:15:04Z, CPU 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz, 16 logical cores, gcc 14.2.0, 10 repetitions after 2 warm-up runs).

All numbers below are computed from the stored samples. Brackets give 95% bootstrap confidence intervals of the median.

## Scheduler `central_queue`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.49 | 1.99 | 4.98 | 7.86 |
| heavy_tail | dynamic | 1.00 | 1.75 | 3.30 | 5.88 | 8.65 |
| heavy_tail | guided | 1.00 | 1.88 | 3.58 | 6.56 | 9.49 |
| heavy_tail | recursive | 1.00 | 2.14 | 5.51 | 8.56 | 12.29 |
| linear | static | 1.00 | 1.74 | 2.93 | 5.60 | 7.20 |
| linear | dynamic | 1.00 | 1.68 | 3.26 | 5.93 | 9.19 |
| linear | guided | 1.00 | 1.85 | 3.46 | 6.43 | 9.93 |
| linear | recursive | 1.00 | 1.69 | 3.11 | 6.21 | 10.45 |
| uniform | static | 1.00 | 1.77 | 3.04 | 6.06 | 10.44 |
| uniform | dynamic | 1.00 | 1.39 | 2.67 | 5.75 | 10.53 |
| uniform | guided | 1.00 | 1.58 | 2.84 | 5.67 | 9.30 |
| uniform | recursive | 1.00 | 1.60 | 3.53 | 5.77 | 9.14 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.09 | 0.92 | 0.65 | 0.92 | 0.99 |
| heavy_tail | guided | 1.21 | 0.95 | 0.67 | 0.92 | 1.00 |
| heavy_tail | recursive | 1.51 | 1.05 | 0.55 | 0.88 | 0.97 |
| linear | dynamic | 0.97 | 1.00 | 0.87 | 0.91 | 0.76 |
| linear | guided | 1.04 | 0.98 | 0.88 | 0.91 | 0.76 |
| linear | recursive | 1.03 | 1.07 | 0.97 | 0.93 | 0.71 |
| uniform | dynamic | 0.84 | 1.06 | 0.95 | 0.88 | 0.83 |
| uniform | guided | 0.86 | 0.97 | 0.92 | 0.92 | 0.97 |
| uniform | recursive | 0.83 | 0.92 | 0.72 | 0.88 | 0.95 |

## Scheduler `central_queue`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.62 | 2.66 | 4.78 | 7.25 |
| heavy_tail | dynamic | 1.00 | 1.56 | 2.62 | 5.33 | 9.90 |
| heavy_tail | guided | 1.00 | 1.83 | 3.42 | 6.00 | 8.72 |
| heavy_tail | recursive | 1.00 | 1.92 | 3.33 | 5.20 | 7.12 |
| linear | static | 1.00 | 1.24 | 2.07 | 3.46 | 5.37 |
| linear | dynamic | 1.00 | 1.71 | 3.25 | 5.51 | 8.24 |
| linear | guided | 1.00 | 1.60 | 3.15 | 5.43 | 9.18 |
| linear | recursive | 1.00 | 1.55 | 2.47 | 4.43 | 6.58 |
| uniform | static | 1.00 | 1.49 | 2.71 | 5.42 | 10.29 |
| uniform | dynamic | 1.00 | 1.54 | 3.03 | 5.76 | 11.26 |
| uniform | guided | 1.00 | 1.50 | 2.66 | 5.43 | 10.15 |
| uniform | recursive | 1.00 | 1.63 | 2.75 | 4.53 | 6.46 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 1.02 | 1.06 | 1.04 | 0.91 | 0.75 |
| heavy_tail | guided | 1.15 | 1.02 | 0.89 | 0.91 | 0.95 |
| heavy_tail | recursive | 0.93 | 0.78 | 0.74 | 0.85 | 0.94 |
| linear | dynamic | 1.00 | 0.73 | 0.64 | 0.63 | 0.65 |
| linear | guided | 0.97 | 0.75 | 0.64 | 0.62 | 0.57 |
| linear | recursive | 0.69 | 0.55 | 0.57 | 0.54 | 0.56 |
| uniform | dynamic | 1.05 | 1.02 | 0.94 | 0.99 | 0.96 |
| uniform | guided | 0.94 | 0.93 | 0.96 | 0.94 | 0.96 |
| uniform | recursive | 0.75 | 0.68 | 0.73 | 0.89 | 1.19 |

## Scheduler `work_stealing`, grain `64`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.61 | 2.92 | 5.21 | 8.08 |
| heavy_tail | dynamic | 1.00 | 1.60 | 3.14 | 5.82 | 10.83 |
| heavy_tail | guided | 1.00 | 1.73 | 3.13 | 6.02 | 10.49 |
| heavy_tail | recursive | 1.00 | 2.24 | 3.70 | 6.78 | 11.08 |
| linear | static | 1.00 | 1.48 | 2.61 | 5.01 | 8.75 |
| linear | dynamic | 1.00 | 1.71 | 2.59 | 5.86 | 11.04 |
| linear | guided | 1.00 | 1.72 | 3.20 | 6.11 | 10.62 |
| linear | recursive | 1.00 | 1.67 | 3.57 | 6.56 | 10.80 |
| uniform | static | 1.00 | 1.34 | 2.36 | 4.09 | 7.93 |
| uniform | dynamic | 1.00 | 1.70 | 3.32 | 5.97 | 12.04 |
| uniform | guided | 1.00 | 1.36 | 2.93 | 5.47 | 9.26 |
| uniform | recursive | 1.00 | 1.53 | 3.03 | 5.90 | 9.12 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 0.98 | 0.98 | 0.91 | 0.88 | 0.73 |
| heavy_tail | guided | 1.03 | 0.95 | 0.96 | 0.89 | 0.79 |
| heavy_tail | recursive | 1.10 | 0.79 | 0.87 | 0.84 | 0.80 |
| linear | dynamic | 1.08 | 0.93 | 1.09 | 0.92 | 0.85 |
| linear | guided | 1.12 | 0.97 | 0.92 | 0.92 | 0.93 |
| linear | recursive | 1.10 | 0.97 | 0.80 | 0.84 | 0.89 |
| uniform | dynamic | 1.33 | 1.04 | 0.94 | 0.91 | 0.87 |
| uniform | guided | 1.16 | 1.14 | 0.93 | 0.87 | 0.99 |
| uniform | recursive | 1.13 | 0.99 | 0.88 | 0.78 | 0.98 |

## Scheduler `work_stealing`, grain `auto`

### Speedup over 1 thread (same schedule)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | static | 1.00 | 1.69 | 3.14 | 5.42 | 8.63 |
| heavy_tail | dynamic | 1.00 | 1.73 | 3.14 | 5.76 | 10.82 |
| heavy_tail | guided | 1.00 | 1.55 | 3.02 | 5.55 | 10.05 |
| heavy_tail | recursive | 1.00 | 2.36 | 3.75 | 6.09 | 9.28 |
| linear | static | 1.00 | 0.92 | 1.65 | 2.87 | 4.72 |
| linear | dynamic | 1.00 | 1.53 | 2.48 | 4.58 | 9.25 |
| linear | guided | 1.00 | 1.61 | 2.82 | 5.47 | 9.49 |
| linear | recursive | 1.00 | 1.84 | 2.98 | 5.02 | 8.67 |
| uniform | static | 1.00 | 1.34 | 2.56 | 4.26 | 8.85 |
| uniform | dynamic | 1.00 | 1.43 | 2.61 | 4.65 | 8.96 |
| uniform | guided | 1.00 | 1.44 | 3.01 | 5.37 | 9.20 |
| uniform | recursive | 1.00 | 2.00 | 2.88 | 5.52 | 8.93 |

### Time relative to `static` at the same thread count (< 1 = faster than static)

| distribution | schedule | p=1 | p=2 | p=4 | p=8 | p=16 |
|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 0.97 | 0.95 | 0.97 | 0.91 | 0.77 |
| heavy_tail | guided | 0.95 | 1.04 | 0.98 | 0.92 | 0.81 |
| heavy_tail | recursive | 0.96 | 0.69 | 0.81 | 0.86 | 0.90 |
| linear | dynamic | 1.01 | 0.61 | 0.67 | 0.64 | 0.52 |
| linear | guided | 1.13 | 0.65 | 0.66 | 0.59 | 0.56 |
| linear | recursive | 0.94 | 0.47 | 0.52 | 0.54 | 0.51 |
| uniform | dynamic | 1.01 | 0.95 | 0.99 | 0.92 | 0.99 |
| uniform | guided | 1.15 | 1.07 | 0.97 | 0.91 | 1.10 |
| uniform | recursive | 1.05 | 0.71 | 0.93 | 0.81 | 1.04 |

## Median times (ms) with 95% CI, largest thread count

| scheduler | grain | distribution | schedule | median | CI |
|---|---|---|---|---|---|
| central_queue | 64 | heavy_tail | static | 13.87 | [13.59, 14.26] |
| central_queue | 64 | heavy_tail | dynamic | 13.69 | [13.51, 14.34] |
| central_queue | 64 | heavy_tail | guided | 13.87 | [13.57, 14.75] |
| central_queue | 64 | heavy_tail | recursive | 13.42 | [12.38, 14.21] |
| central_queue | 64 | linear | static | 15.56 | [14.79, 16.22] |
| central_queue | 64 | linear | dynamic | 11.80 | [11.05, 12.47] |
| central_queue | 64 | linear | guided | 11.78 | [11.56, 12.55] |
| central_queue | 64 | linear | recursive | 11.09 | [10.75, 11.29] |
| central_queue | 64 | uniform | static | 11.80 | [11.56, 11.99] |
| central_queue | 64 | uniform | dynamic | 9.77 | [9.65, 9.97] |
| central_queue | 64 | uniform | guided | 11.45 | [10.42, 12.70] |
| central_queue | 64 | uniform | recursive | 11.23 | [10.70, 11.90] |
| central_queue | auto | heavy_tail | static | 15.30 | [13.65, 17.66] |
| central_queue | auto | heavy_tail | dynamic | 11.41 | [11.02, 11.85] |
| central_queue | auto | heavy_tail | guided | 14.59 | [14.37, 15.04] |
| central_queue | auto | heavy_tail | recursive | 14.44 | [13.30, 15.56] |
| central_queue | auto | linear | static | 21.24 | [20.01, 22.22] |
| central_queue | auto | linear | dynamic | 13.88 | [13.60, 14.41] |
| central_queue | auto | linear | guided | 12.12 | [11.78, 13.60] |
| central_queue | auto | linear | recursive | 11.91 | [11.44, 12.34] |
| central_queue | auto | uniform | static | 10.62 | [10.04, 11.42] |
| central_queue | auto | uniform | dynamic | 10.21 | [9.92, 11.01] |
| central_queue | auto | uniform | guided | 10.15 | [10.02, 10.40] |
| central_queue | auto | uniform | recursive | 12.60 | [12.22, 13.21] |
| work_stealing | 64 | heavy_tail | static | 13.25 | [12.49, 13.92] |
| work_stealing | 64 | heavy_tail | dynamic | 9.69 | [9.33, 10.01] |
| work_stealing | 64 | heavy_tail | guided | 10.48 | [10.30, 10.66] |
| work_stealing | 64 | heavy_tail | recursive | 10.62 | [10.00, 12.25] |
| work_stealing | 64 | linear | static | 11.03 | [10.19, 12.06] |
| work_stealing | 64 | linear | dynamic | 9.42 | [9.38, 9.59] |
| work_stealing | 64 | linear | guided | 10.22 | [9.66, 10.50] |
| work_stealing | 64 | linear | recursive | 9.83 | [9.64, 10.01] |
| work_stealing | 64 | uniform | static | 10.59 | [9.86, 11.18] |
| work_stealing | 64 | uniform | dynamic | 9.26 | [9.18, 9.42] |
| work_stealing | 64 | uniform | guided | 10.51 | [10.11, 11.04] |
| work_stealing | 64 | uniform | recursive | 10.40 | [9.90, 10.65] |
| work_stealing | auto | heavy_tail | static | 13.04 | [12.13, 14.54] |
| work_stealing | auto | heavy_tail | dynamic | 10.09 | [9.94, 10.37] |
| work_stealing | auto | heavy_tail | guided | 10.60 | [10.40, 10.88] |
| work_stealing | auto | heavy_tail | recursive | 11.70 | [10.53, 12.47] |
| work_stealing | auto | linear | static | 20.21 | [19.89, 20.95] |
| work_stealing | auto | linear | dynamic | 10.47 | [10.05, 10.58] |
| work_stealing | auto | linear | guided | 11.34 | [11.27, 11.80] |
| work_stealing | auto | linear | recursive | 10.38 | [9.84, 10.67] |
| work_stealing | auto | uniform | static | 9.96 | [9.70, 10.60] |
| work_stealing | auto | uniform | dynamic | 9.90 | [9.75, 9.99] |
| work_stealing | auto | uniform | guided | 10.99 | [10.62, 11.43] |
| work_stealing | auto | uniform | recursive | 10.37 | [10.06, 10.95] |

