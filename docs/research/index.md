# Research

The Atlas research programme studies **adaptive scheduling and memory behaviour in irregular computational workloads**. All research material lives in the repository's `research/` directory:

| Material | Location |
|---|---|
| Research questions RQ1–RQ4, hypotheses, hypothesis template | `research/research_questions/` |
| Experiment configurations (AtlasBench configs) | `research/experiment_configs/` |
| Run and analysis scripts | `research/experiment_scripts/` |
| Raw results (JSON/CSV + metadata), generated reports and analyses | `research/results/` |
| Experiment reports, report template, technical paper template | `research/reports/` |
| Dataset policy | `research/datasets/README.md` |

## Flagship investigation

1. **Static vs dynamic scheduling** and **workload irregularity**: experiment E1 (pilot run), using the `research.irregular_loop` workload with uniform, linear and heavy-tailed iteration costs.
2. **Work-stealing behaviour**: the E1 scheduler dimension (work stealing vs a central queue), plus steal counters in `RuntimeStats`.
3. **Task granularity**: E1 compares grain = auto with grain = 64; a dedicated sweep (E3) is planned.
4. **Thread-count scaling**: every E1 configuration runs at 1, 2, 4, 8 and 16 threads.
5. **Memory locality interactions**: planned (RQ4); requires hardware-counter support.

## Reproducing E1

```sh
cmake --preset release && cmake --build --preset release
python research/experiment_scripts/run_experiment.py research/experiment_configs/scheduling_study.cfg
python research/experiment_scripts/analyze_scheduling.py research/results/<run>/results.json
```

## Integrity rules

- Hypotheses are written down before running, and any deviation is disclosed. The H1 hypotheses, for example, carry a note on their registration status.
- Reports cite raw result directories and contain only numbers produced by committed scripts.
- Methodological errors are corrected openly: flawed runs move to `results/superseded/` together with an explanation.
- Pilot results from a single machine are labelled exploratory.
