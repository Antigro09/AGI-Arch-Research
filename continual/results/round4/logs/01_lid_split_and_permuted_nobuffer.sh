#!/bin/sh
# Baseline (b), `lid`: every Split-MNIST configuration, then Permuted-MNIST without a buffer.
# Run from the repo root. Dev seeds 0-4 (the runner's default).
set -x
PY=".venv-continual/bin/python -I"
for ACC in 0.65 0.80 0.90; do
  $PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 0 --lid-min-acc $ACC --skip-existing
done
$PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 0 --lid-min-acc 0.65 --lid-literal --skip-existing
for ACC in 0.65 0.80 0.90; do
  $PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 2000 --lid-min-acc $ACC --skip-existing
done
for ACC in 0.65 0.80 0.90; do
  $PY continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 0 --lid-min-acc $ACC --skip-existing
done
$PY continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 0 --lid-min-acc 0.65 --lid-literal --skip-existing
