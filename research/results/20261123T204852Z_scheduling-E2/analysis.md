# E2 analysis: 20261123T204852Z_scheduling-E2

Machine: 11th Gen Intel(R) Core(TM) i7-11800H @ 2.30GHz (16 logical cores), gcc 14.2.0, Atlas 0.1.0 commit 5a434917b4c6. Blocks: 5; samples per configuration: 30.

## Noise controls (H2-noise)

At p = 1 all schedules do identical work per distribution and scheduler.

| distribution | scheduler | configs | min median (ms) | max median (ms) | max/min | flag |
|---|---|---|---|---|---|---|
| heavy_tail | central_queue | 8 | 127.93 | 136.26 | 1.065 | ok |
| heavy_tail | work_stealing | 8 | 127.33 | 136.35 | 1.071 | ok |
| linear | central_queue | 8 | 131.22 | 136.40 | 1.039 | ok |
| linear | work_stealing | 8 | 125.45 | 132.98 | 1.060 | ok |
| uniform | central_queue | 8 | 125.79 | 132.32 | 1.052 | ok |
| uniform | work_stealing | 8 | 89.85 | 139.78 | 1.556 | NOISY (>10%) |

Configurations whose block medians differ by more than 10%: 131 of 192.
- ('heavy_tail', 'dynamic', '64', 'central_queue', 1): block max/min = 1.21
- ('heavy_tail', 'dynamic', '64', 'central_queue', 8): block max/min = 1.15
- ('heavy_tail', 'dynamic', '64', 'central_queue', 16): block max/min = 1.49
- ('heavy_tail', 'dynamic', '64', 'work_stealing', 1): block max/min = 1.10
- ('heavy_tail', 'dynamic', '64', 'work_stealing', 8): block max/min = 1.15
- ('heavy_tail', 'dynamic', '64', 'work_stealing', 16): block max/min = 1.14
- ('heavy_tail', 'dynamic', 'auto', 'central_queue', 1): block max/min = 1.25
- ('heavy_tail', 'dynamic', 'auto', 'central_queue', 8): block max/min = 1.12
- ('heavy_tail', 'dynamic', 'auto', 'central_queue', 16): block max/min = 1.47
- ('heavy_tail', 'dynamic', 'auto', 'work_stealing', 1): block max/min = 1.10
- ('heavy_tail', 'dynamic', 'auto', 'work_stealing', 8): block max/min = 1.14
- ('heavy_tail', 'dynamic', 'auto', 'work_stealing', 16): block max/min = 1.24
- ('heavy_tail', 'guided', '64', 'central_queue', 4): block max/min = 1.33
- ('heavy_tail', 'guided', '64', 'central_queue', 8): block max/min = 1.11
- ('heavy_tail', 'guided', '64', 'central_queue', 16): block max/min = 1.19

**The run is flagged NOISY: per the protocol, confirmatory outcomes whose margin is within the noise are inconclusive.**

## Confirmatory tests (Holm-adjusted across all tests, family-wise α = 0.05)

R = median(first) / median(second) as labelled; 95% bootstrap CI.

| hyp | comparison | rule | R [95% CI] | p (one-sided) | p (Holm) | passes |
|---|---|---|---|---|---|---|
| H2a | uniform p=4: T_static/T_dynamic64 | noninferior | 0.916 [0.891, 0.929] | 0.0002 | 0.0020 | yes |
| H2a | uniform p=8: T_static/T_dynamic64 | noninferior | 0.926 [0.912, 0.944] | 0.0002 | 0.0020 | yes |
| H2a | uniform p=16: T_static/T_dynamic64 | noninferior | 1.461 [1.375, 1.514] | 0.9998 | 1.0000 | no |
| H2b | linear p=16: T_static/T_dynamic(auto) | superior | 1.684 [1.648, 1.711] | 0.0002 | 0.0020 | yes |
| H2c | heavy_tail p=8: T_static/T_dynamic64 | superior | 1.123 [1.095, 1.168] | 0.0002 | 0.0020 | yes |
| H2c | heavy_tail p=16: T_static/T_dynamic64 | superior | 1.639 [1.558, 1.722] | 0.0002 | 0.0020 | yes |
| H2d | uniform static/auto p=4: T_central/T_ws | equivalent | 1.631 [1.585, 1.659] | 1.0000 | 1.0000 | no |
| H2d | uniform static/auto p=16: T_central/T_ws | equivalent | 1.272 [1.214, 1.334] | 1.0000 | 1.0000 | no |
| H2d | uniform dynamic/64 p=4: T_central/T_ws | equivalent | 1.323 [1.276, 1.396] | 1.0000 | 1.0000 | no |
| H2d | uniform dynamic/64 p=16: T_central/T_ws | equivalent | 1.042 [0.993, 1.092] | 0.3225 | 1.0000 | no |

## Outcomes (mechanical, from the registered rules)

- **H2a**: REFUTED (run flagged noisy: treat as inconclusive unless the effect exceeds the noise)
- **H2b**: SUPPORTED (run flagged noisy: treat as inconclusive unless the effect exceeds the noise)
- **H2c**: SUPPORTED (run flagged noisy: treat as inconclusive unless the effect exceeds the noise)
- **H2d**: REFUTED (run flagged noisy: treat as inconclusive unless the effect exceeds the noise)

## Exploratory descriptive results (no claims)

Median time (ms) [95% bootstrap CI of the median] and speedup vs the same configuration at p = 1.

| distribution | schedule | grain | scheduler | p | median ms | CI | CV | speedup |
|---|---|---|---|---|---|---|---|---|
| heavy_tail | dynamic | 64 | central_queue | 1 | 131.51 | [126.37, 138.87] | 0.09 | 1.00 |
| heavy_tail | dynamic | 64 | central_queue | 4 | 36.15 | [35.20, 36.73] | 0.06 | 3.64 |
| heavy_tail | dynamic | 64 | central_queue | 8 | 18.63 | [18.42, 19.20] | 0.06 | 7.06 |
| heavy_tail | dynamic | 64 | central_queue | 16 | 11.03 | [10.68, 11.71] | 0.16 | 11.92 |
| heavy_tail | dynamic | 64 | work_stealing | 1 | 131.47 | [125.79, 135.13] | 0.06 | 1.00 |
| heavy_tail | dynamic | 64 | work_stealing | 4 | 35.51 | [34.65, 36.36] | 0.07 | 3.70 |
| heavy_tail | dynamic | 64 | work_stealing | 8 | 15.08 | [14.80, 15.36] | 0.05 | 8.72 |
| heavy_tail | dynamic | 64 | work_stealing | 16 | 9.41 | [9.01, 9.68] | 0.07 | 13.96 |
| heavy_tail | dynamic | auto | central_queue | 1 | 131.85 | [125.33, 135.29] | 0.10 | 1.00 |
| heavy_tail | dynamic | auto | central_queue | 4 | 36.50 | [35.91, 37.44] | 0.06 | 3.61 |
| heavy_tail | dynamic | auto | central_queue | 8 | 19.79 | [19.21, 20.70] | 0.06 | 6.66 |
| heavy_tail | dynamic | auto | central_queue | 16 | 12.12 | [11.87, 12.58] | 0.14 | 10.88 |
| heavy_tail | dynamic | auto | work_stealing | 1 | 128.79 | [124.81, 131.67] | 0.08 | 1.00 |
| heavy_tail | dynamic | auto | work_stealing | 4 | 37.53 | [36.53, 38.50] | 0.06 | 3.43 |
| heavy_tail | dynamic | auto | work_stealing | 8 | 15.93 | [15.84, 16.04] | 0.05 | 8.09 |
| heavy_tail | dynamic | auto | work_stealing | 16 | 9.73 | [9.60, 10.00] | 0.09 | 13.23 |
| heavy_tail | guided | 64 | central_queue | 1 | 134.39 | [128.73, 136.15] | 0.07 | 1.00 |
| heavy_tail | guided | 64 | central_queue | 4 | 35.35 | [34.64, 37.29] | 0.11 | 3.80 |
| heavy_tail | guided | 64 | central_queue | 8 | 18.83 | [17.94, 19.14] | 0.06 | 7.14 |
| heavy_tail | guided | 64 | central_queue | 16 | 10.86 | [10.35, 11.01] | 0.08 | 12.37 |
| heavy_tail | guided | 64 | work_stealing | 1 | 127.33 | [122.96, 131.69] | 0.09 | 1.00 |
| heavy_tail | guided | 64 | work_stealing | 4 | 35.60 | [34.77, 36.67] | 0.06 | 3.58 |
| heavy_tail | guided | 64 | work_stealing | 8 | 15.15 | [15.00, 15.41] | 0.18 | 8.40 |
| heavy_tail | guided | 64 | work_stealing | 16 | 9.90 | [9.18, 10.38] | 0.15 | 12.86 |
| heavy_tail | guided | auto | central_queue | 1 | 131.36 | [128.03, 135.84] | 0.08 | 1.00 |
| heavy_tail | guided | auto | central_queue | 4 | 37.59 | [36.61, 38.38] | 0.05 | 3.49 |
| heavy_tail | guided | auto | central_queue | 8 | 19.29 | [18.86, 20.02] | 0.05 | 6.81 |
| heavy_tail | guided | auto | central_queue | 16 | 12.09 | [11.31, 12.47] | 0.09 | 10.86 |
| heavy_tail | guided | auto | work_stealing | 1 | 136.04 | [128.75, 140.04] | 0.08 | 1.00 |
| heavy_tail | guided | auto | work_stealing | 4 | 37.69 | [36.10, 38.89] | 0.12 | 3.61 |
| heavy_tail | guided | auto | work_stealing | 8 | 16.04 | [15.57, 16.29] | 0.06 | 8.48 |
| heavy_tail | guided | auto | work_stealing | 16 | 9.84 | [9.58, 10.51] | 0.08 | 13.82 |
| heavy_tail | recursive | 64 | central_queue | 1 | 136.26 | [132.39, 144.02] | 0.09 | 1.00 |
| heavy_tail | recursive | 64 | central_queue | 4 | 35.90 | [34.62, 36.54] | 0.08 | 3.80 |
| heavy_tail | recursive | 64 | central_queue | 8 | 20.36 | [19.92, 20.90] | 0.07 | 6.69 |
| heavy_tail | recursive | 64 | central_queue | 16 | 12.72 | [12.45, 13.50] | 0.09 | 10.71 |
| heavy_tail | recursive | 64 | work_stealing | 1 | 136.35 | [126.80, 142.59] | 0.10 | 1.00 |
| heavy_tail | recursive | 64 | work_stealing | 4 | 37.36 | [36.05, 38.79] | 0.06 | 3.65 |
| heavy_tail | recursive | 64 | work_stealing | 8 | 23.68 | [23.02, 24.09] | 0.12 | 5.76 |
| heavy_tail | recursive | 64 | work_stealing | 16 | 10.38 | [9.89, 10.88] | 0.09 | 13.13 |
| heavy_tail | recursive | auto | central_queue | 1 | 129.67 | [124.23, 132.95] | 0.07 | 1.00 |
| heavy_tail | recursive | auto | central_queue | 4 | 37.37 | [36.25, 38.34] | 0.08 | 3.47 |
| heavy_tail | recursive | auto | central_queue | 8 | 20.35 | [19.91, 20.74] | 0.06 | 6.37 |
| heavy_tail | recursive | auto | central_queue | 16 | 12.44 | [11.61, 13.12] | 0.11 | 10.42 |
| heavy_tail | recursive | auto | work_stealing | 1 | 128.01 | [125.55, 133.57] | 0.07 | 1.00 |
| heavy_tail | recursive | auto | work_stealing | 4 | 36.63 | [35.72, 38.33] | 0.08 | 3.49 |
| heavy_tail | recursive | auto | work_stealing | 8 | 16.32 | [15.71, 21.90] | 0.26 | 7.84 |
| heavy_tail | recursive | auto | work_stealing | 16 | 10.23 | [9.74, 10.48] | 0.08 | 12.51 |
| heavy_tail | static | 64 | central_queue | 1 | 132.34 | [128.47, 135.78] | 0.08 | 1.00 |
| heavy_tail | static | 64 | central_queue | 4 | 38.79 | [37.72, 40.13] | 0.07 | 3.41 |
| heavy_tail | static | 64 | central_queue | 8 | 21.57 | [21.12, 22.15] | 0.08 | 6.14 |
| heavy_tail | static | 64 | central_queue | 16 | 13.78 | [13.37, 14.24] | 0.19 | 9.60 |
| heavy_tail | static | 64 | work_stealing | 1 | 129.32 | [121.62, 134.04] | 0.10 | 1.00 |
| heavy_tail | static | 64 | work_stealing | 4 | 40.83 | [38.55, 41.64] | 0.06 | 3.17 |
| heavy_tail | static | 64 | work_stealing | 8 | 17.03 | [16.76, 17.61] | 0.05 | 7.59 |
| heavy_tail | static | 64 | work_stealing | 16 | 14.56 | [13.79, 14.82] | 0.10 | 8.88 |
| heavy_tail | static | auto | central_queue | 1 | 127.93 | [125.84, 132.46] | 0.11 | 1.00 |
| heavy_tail | static | auto | central_queue | 4 | 39.09 | [38.61, 39.79] | 0.05 | 3.27 |
| heavy_tail | static | auto | central_queue | 8 | 21.19 | [20.73, 22.10] | 0.09 | 6.04 |
| heavy_tail | static | auto | central_queue | 16 | 14.78 | [14.09, 15.91] | 0.12 | 8.66 |
| heavy_tail | static | auto | work_stealing | 1 | 128.38 | [123.05, 133.38] | 0.09 | 1.00 |
| heavy_tail | static | auto | work_stealing | 4 | 37.82 | [37.13, 39.98] | 0.06 | 3.39 |
| heavy_tail | static | auto | work_stealing | 8 | 16.94 | [16.72, 17.54] | 0.05 | 7.58 |
| heavy_tail | static | auto | work_stealing | 16 | 15.43 | [14.78, 15.86] | 0.10 | 8.32 |
| linear | dynamic | 64 | central_queue | 1 | 133.10 | [128.05, 136.39] | 0.08 | 1.00 |
| linear | dynamic | 64 | central_queue | 4 | 33.39 | [32.61, 34.16] | 0.06 | 3.99 |
| linear | dynamic | 64 | central_queue | 8 | 18.67 | [18.20, 19.16] | 0.04 | 7.13 |
| linear | dynamic | 64 | central_queue | 16 | 12.47 | [12.23, 12.70] | 0.08 | 10.68 |
| linear | dynamic | 64 | work_stealing | 1 | 131.44 | [124.91, 136.35] | 0.10 | 1.00 |
| linear | dynamic | 64 | work_stealing | 4 | 26.91 | [26.63, 27.09] | 0.07 | 4.88 |
| linear | dynamic | 64 | work_stealing | 8 | 14.86 | [14.63, 15.17] | 0.03 | 8.85 |
| linear | dynamic | 64 | work_stealing | 16 | 9.03 | [8.89, 9.27] | 0.04 | 14.56 |
| linear | dynamic | auto | central_queue | 1 | 131.22 | [126.58, 136.73] | 0.08 | 1.00 |
| linear | dynamic | auto | central_queue | 4 | 37.27 | [35.87, 38.79] | 0.08 | 3.52 |
| linear | dynamic | auto | central_queue | 8 | 20.52 | [19.92, 20.79] | 0.05 | 6.39 |
| linear | dynamic | auto | central_queue | 16 | 13.88 | [13.53, 14.31] | 0.10 | 9.45 |
| linear | dynamic | auto | work_stealing | 1 | 127.92 | [125.33, 130.76] | 0.07 | 1.00 |
| linear | dynamic | auto | work_stealing | 4 | 28.70 | [28.26, 29.04] | 0.05 | 4.46 |
| linear | dynamic | auto | work_stealing | 8 | 16.19 | [16.13, 16.41] | 0.03 | 7.90 |
| linear | dynamic | auto | work_stealing | 16 | 9.55 | [9.48, 9.65] | 0.04 | 13.40 |
| linear | guided | 64 | central_queue | 1 | 134.92 | [131.58, 137.62] | 0.09 | 1.00 |
| linear | guided | 64 | central_queue | 4 | 36.01 | [35.11, 37.01] | 0.05 | 3.75 |
| linear | guided | 64 | central_queue | 8 | 18.35 | [17.62, 18.86] | 0.09 | 7.35 |
| linear | guided | 64 | central_queue | 16 | 11.49 | [11.21, 11.84] | 0.06 | 11.74 |
| linear | guided | 64 | work_stealing | 1 | 129.92 | [128.47, 134.08] | 0.09 | 1.00 |
| linear | guided | 64 | work_stealing | 4 | 40.72 | [39.89, 41.79] | 0.17 | 3.19 |
| linear | guided | 64 | work_stealing | 8 | 15.04 | [14.88, 15.30] | 0.03 | 8.64 |
| linear | guided | 64 | work_stealing | 16 | 9.66 | [9.09, 10.11] | 0.10 | 13.45 |
| linear | guided | auto | central_queue | 1 | 133.55 | [130.51, 138.58] | 0.07 | 1.00 |
| linear | guided | auto | central_queue | 4 | 39.59 | [38.06, 40.66] | 0.08 | 3.37 |
| linear | guided | auto | central_queue | 8 | 20.70 | [20.13, 21.15] | 0.06 | 6.45 |
| linear | guided | auto | central_queue | 16 | 12.98 | [12.46, 13.57] | 0.09 | 10.29 |
| linear | guided | auto | work_stealing | 1 | 128.85 | [124.65, 133.16] | 0.08 | 1.00 |
| linear | guided | auto | work_stealing | 4 | 28.34 | [28.22, 29.06] | 0.27 | 4.55 |
| linear | guided | auto | work_stealing | 8 | 16.71 | [16.58, 16.90] | 0.04 | 7.71 |
| linear | guided | auto | work_stealing | 16 | 9.62 | [9.45, 9.81] | 0.05 | 13.39 |
| linear | recursive | 64 | central_queue | 1 | 131.59 | [127.76, 136.56] | 0.07 | 1.00 |
| linear | recursive | 64 | central_queue | 4 | 36.45 | [35.44, 37.46] | 0.05 | 3.61 |
| linear | recursive | 64 | central_queue | 8 | 19.41 | [18.79, 19.76] | 0.08 | 6.78 |
| linear | recursive | 64 | central_queue | 16 | 12.28 | [12.14, 12.54] | 0.05 | 10.72 |
| linear | recursive | 64 | work_stealing | 1 | 132.98 | [128.54, 139.10] | 0.09 | 1.00 |
| linear | recursive | 64 | work_stealing | 4 | 37.25 | [35.62, 38.13] | 0.06 | 3.57 |
| linear | recursive | 64 | work_stealing | 8 | 15.59 | [15.24, 15.74] | 0.05 | 8.53 |
| linear | recursive | 64 | work_stealing | 16 | 9.87 | [9.70, 10.27] | 0.08 | 13.48 |
| linear | recursive | auto | central_queue | 1 | 136.40 | [131.03, 138.82] | 0.07 | 1.00 |
| linear | recursive | auto | central_queue | 4 | 38.15 | [37.36, 38.80] | 0.09 | 3.58 |
| linear | recursive | auto | central_queue | 8 | 20.21 | [19.64, 21.15] | 0.08 | 6.75 |
| linear | recursive | auto | central_queue | 16 | 12.14 | [11.88, 12.40] | 0.05 | 11.24 |
| linear | recursive | auto | work_stealing | 1 | 127.44 | [120.41, 131.62] | 0.13 | 1.00 |
| linear | recursive | auto | work_stealing | 4 | 40.83 | [39.96, 42.14] | 0.05 | 3.12 |
| linear | recursive | auto | work_stealing | 8 | 16.52 | [16.09, 16.83] | 0.05 | 7.71 |
| linear | recursive | auto | work_stealing | 16 | 10.14 | [9.78, 10.37] | 0.08 | 12.57 |
| linear | static | 64 | central_queue | 1 | 133.51 | [130.00, 136.49] | 0.09 | 1.00 |
| linear | static | 64 | central_queue | 4 | 37.63 | [36.25, 38.12] | 0.06 | 3.55 |
| linear | static | 64 | central_queue | 8 | 19.91 | [19.44, 20.21] | 0.08 | 6.71 |
| linear | static | 64 | central_queue | 16 | 15.50 | [15.44, 15.64] | 0.14 | 8.61 |
| linear | static | 64 | work_stealing | 1 | 127.96 | [123.19, 134.48] | 0.09 | 1.00 |
| linear | static | 64 | work_stealing | 4 | 26.36 | [26.05, 27.10] | 0.06 | 4.85 |
| linear | static | 64 | work_stealing | 8 | 15.24 | [15.06, 15.40] | 0.02 | 8.40 |
| linear | static | 64 | work_stealing | 16 | 15.08 | [14.99, 15.36] | 0.17 | 8.49 |
| linear | static | auto | central_queue | 1 | 131.83 | [124.92, 135.21] | 0.09 | 1.00 |
| linear | static | auto | central_queue | 4 | 60.10 | [58.72, 64.34] | 0.10 | 2.19 |
| linear | static | auto | central_queue | 8 | 34.18 | [33.08, 36.00] | 0.11 | 3.86 |
| linear | static | auto | central_queue | 16 | 16.69 | [16.31, 17.40] | 0.23 | 7.90 |
| linear | static | auto | work_stealing | 1 | 125.45 | [123.83, 130.46] | 0.07 | 1.00 |
| linear | static | auto | work_stealing | 4 | 46.43 | [46.23, 46.54] | 0.06 | 2.70 |
| linear | static | auto | work_stealing | 8 | 27.96 | [27.65, 28.23] | 0.03 | 4.49 |
| linear | static | auto | work_stealing | 16 | 16.08 | [15.82, 16.30] | 0.04 | 7.80 |
| uniform | dynamic | 64 | central_queue | 1 | 130.23 | [126.76, 136.00] | 0.10 | 1.00 |
| uniform | dynamic | 64 | central_queue | 4 | 34.28 | [33.38, 36.18] | 0.07 | 3.80 |
| uniform | dynamic | 64 | central_queue | 8 | 19.48 | [19.03, 19.62] | 0.04 | 6.68 |
| uniform | dynamic | 64 | central_queue | 16 | 8.56 | [8.26, 8.97] | 0.08 | 15.22 |
| uniform | dynamic | 64 | work_stealing | 1 | 92.57 | [90.79, 94.29] | 0.10 | 1.00 |
| uniform | dynamic | 64 | work_stealing | 4 | 25.92 | [25.74, 26.52] | 0.04 | 3.57 |
| uniform | dynamic | 64 | work_stealing | 8 | 14.22 | [14.10, 14.27] | 0.02 | 6.51 |
| uniform | dynamic | 64 | work_stealing | 16 | 8.21 | [8.10, 8.48] | 0.09 | 11.28 |
| uniform | dynamic | auto | central_queue | 1 | 127.07 | [122.67, 132.74] | 0.09 | 1.00 |
| uniform | dynamic | auto | central_queue | 4 | 34.88 | [34.19, 36.26] | 0.07 | 3.64 |
| uniform | dynamic | auto | central_queue | 8 | 20.61 | [20.10, 21.25] | 0.06 | 6.17 |
| uniform | dynamic | auto | central_queue | 16 | 9.08 | [8.91, 9.37] | 0.09 | 14.00 |
| uniform | dynamic | auto | work_stealing | 1 | 89.85 | [88.99, 90.60] | 0.04 | 1.00 |
| uniform | dynamic | auto | work_stealing | 4 | 25.72 | [25.44, 25.98] | 0.06 | 3.49 |
| uniform | dynamic | auto | work_stealing | 8 | 14.41 | [14.38, 14.51] | 0.02 | 6.24 |
| uniform | dynamic | auto | work_stealing | 16 | 8.12 | [7.80, 8.34] | 0.07 | 11.06 |
| uniform | guided | 64 | central_queue | 1 | 127.60 | [122.61, 132.31] | 0.08 | 1.00 |
| uniform | guided | 64 | central_queue | 4 | 34.72 | [33.84, 35.28] | 0.05 | 3.67 |
| uniform | guided | 64 | central_queue | 8 | 18.97 | [18.27, 19.42] | 0.08 | 6.73 |
| uniform | guided | 64 | central_queue | 16 | 9.76 | [8.79, 10.50] | 0.14 | 13.07 |
| uniform | guided | 64 | work_stealing | 1 | 130.86 | [124.86, 135.16] | 0.08 | 1.00 |
| uniform | guided | 64 | work_stealing | 4 | 26.26 | [25.66, 26.49] | 0.05 | 4.98 |
| uniform | guided | 64 | work_stealing | 8 | 14.68 | [14.50, 14.77] | 0.03 | 8.91 |
| uniform | guided | 64 | work_stealing | 16 | 9.16 | [8.68, 10.09] | 0.16 | 14.29 |
| uniform | guided | auto | central_queue | 1 | 125.79 | [121.47, 130.21] | 0.08 | 1.00 |
| uniform | guided | auto | central_queue | 4 | 35.34 | [34.57, 35.86] | 0.06 | 3.56 |
| uniform | guided | auto | central_queue | 8 | 19.95 | [19.39, 20.48] | 0.08 | 6.31 |
| uniform | guided | auto | central_queue | 16 | 9.44 | [9.20, 9.67] | 0.10 | 13.32 |
| uniform | guided | auto | work_stealing | 1 | 139.78 | [135.34, 145.28] | 0.08 | 1.00 |
| uniform | guided | auto | work_stealing | 4 | 27.55 | [27.06, 28.00] | 0.05 | 5.07 |
| uniform | guided | auto | work_stealing | 8 | 14.79 | [14.66, 14.97] | 0.03 | 9.45 |
| uniform | guided | auto | work_stealing | 16 | 9.00 | [8.57, 9.45] | 0.15 | 15.53 |
| uniform | recursive | 64 | central_queue | 1 | 132.32 | [130.21, 137.42] | 0.09 | 1.00 |
| uniform | recursive | 64 | central_queue | 4 | 34.75 | [33.26, 35.80] | 0.13 | 3.81 |
| uniform | recursive | 64 | central_queue | 8 | 19.14 | [18.84, 19.56] | 0.04 | 6.91 |
| uniform | recursive | 64 | central_queue | 16 | 9.54 | [9.05, 9.79] | 0.07 | 13.87 |
| uniform | recursive | 64 | work_stealing | 1 | 129.75 | [122.16, 131.87] | 0.09 | 1.00 |
| uniform | recursive | 64 | work_stealing | 4 | 26.93 | [26.70, 27.11] | 0.07 | 4.82 |
| uniform | recursive | 64 | work_stealing | 8 | 15.31 | [15.16, 15.81] | 0.04 | 8.48 |
| uniform | recursive | 64 | work_stealing | 16 | 9.34 | [8.99, 9.60] | 0.06 | 13.89 |
| uniform | recursive | auto | central_queue | 1 | 128.42 | [122.45, 131.14] | 0.07 | 1.00 |
| uniform | recursive | auto | central_queue | 4 | 35.49 | [33.99, 36.27] | 0.06 | 3.62 |
| uniform | recursive | auto | central_queue | 8 | 20.36 | [19.55, 21.21] | 0.07 | 6.31 |
| uniform | recursive | auto | central_queue | 16 | 9.19 | [8.95, 9.63] | 0.09 | 13.97 |
| uniform | recursive | auto | work_stealing | 1 | 132.08 | [125.47, 136.59] | 0.08 | 1.00 |
| uniform | recursive | auto | work_stealing | 4 | 26.92 | [26.32, 27.87] | 0.11 | 4.91 |
| uniform | recursive | auto | work_stealing | 8 | 15.60 | [15.31, 15.76] | 0.03 | 8.47 |
| uniform | recursive | auto | work_stealing | 16 | 9.16 | [8.98, 9.48] | 0.06 | 14.42 |
| uniform | static | 64 | central_queue | 1 | 128.41 | [123.12, 134.59] | 0.09 | 1.00 |
| uniform | static | 64 | central_queue | 4 | 38.16 | [36.97, 39.20] | 0.07 | 3.37 |
| uniform | static | 64 | central_queue | 8 | 21.35 | [21.17, 21.95] | 0.04 | 6.01 |
| uniform | static | 64 | central_queue | 16 | 14.86 | [14.56, 15.30] | 0.12 | 8.64 |
| uniform | static | 64 | work_stealing | 1 | 94.55 | [91.36, 94.91] | 0.04 | 1.00 |
| uniform | static | 64 | work_stealing | 4 | 25.26 | [24.46, 25.45] | 0.05 | 3.74 |
| uniform | static | 64 | work_stealing | 8 | 13.99 | [13.89, 14.08] | 0.03 | 6.76 |
| uniform | static | 64 | work_stealing | 16 | 12.69 | [12.13, 13.13] | 0.18 | 7.45 |
| uniform | static | auto | central_queue | 1 | 126.88 | [121.26, 130.78] | 0.09 | 1.00 |
| uniform | static | auto | central_queue | 4 | 38.71 | [37.75, 39.00] | 0.06 | 3.28 |
| uniform | static | auto | central_queue | 8 | 22.66 | [22.22, 22.98] | 0.04 | 5.60 |
| uniform | static | auto | central_queue | 16 | 15.26 | [14.78, 15.47] | 0.16 | 8.31 |
| uniform | static | auto | work_stealing | 1 | 91.89 | [90.12, 93.81] | 0.06 | 1.00 |
| uniform | static | auto | work_stealing | 4 | 23.73 | [23.38, 24.01] | 0.04 | 3.87 |
| uniform | static | auto | work_stealing | 8 | 13.16 | [12.98, 13.40] | 0.04 | 6.98 |
| uniform | static | auto | work_stealing | 16 | 12.00 | [11.45, 12.39] | 0.17 | 7.66 |

