#!/bin/sh
# Addendum 1: wall seconds of baseline (a) on the two MNIST benchmarks, at its dev-best audit
# size for claim 1 and for claim 2, one process at a time. The unchanged round-3 arm through
# the round-4 runner, dev seeds 0 to 4. Results go to results/round4/timing_addendum/ and
# never replace the round-3 files, which they must equal (13_addendum_timing_table.py checks).
# Run from the repo root, after 11_addendum_dev_runs.sh has finished.
set -x
PY=".venv-continual/bin/python -I"
OUT=continual/results/round4/timing_addendum
uptime
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 200 --out $OUT --skip-existing
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 50 --out $OUT --skip-existing
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 100 --out $OUT --skip-existing
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 50 --out $OUT --skip-existing
uptime
