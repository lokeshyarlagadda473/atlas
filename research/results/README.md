# Research results

Each subdirectory is one experiment run, created by `experiment_scripts/run_experiment.py`:

```
<UTC timestamp>_<label>/
  config.cfg     exact configuration
  command.txt    exact command (repo-relative paths)
  results.json   raw samples + statistics + hardware/compiler/build metadata
  results.csv    one row per instance
  report.md      generic AtlasBench report
  analysis.md    experiment-specific analysis (from analyze_*.py)
```

Directories are never edited after creation, except to remove personal information. `superseded/` holds runs whose methodology was later found to be flawed. They are kept so that the correction can be checked; see the README there.
