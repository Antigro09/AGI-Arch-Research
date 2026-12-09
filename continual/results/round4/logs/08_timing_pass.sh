#!/bin/sh
# Timing pass on dev seeds 0-4, run alone on the machine, one process at a time, so that the
# wall seconds of the frozen variant and of both baselines can be set next to each other.
# Results go to results/round4/timing/ and never replace the dev results. Accuracies and
# floors must equal the dev results (runs are deterministic); 09_timing_table.py checks it.
set -x
PY=".venv-continual/bin/python -I"
OUT=continual/results/round4/timing
for B in split permuted; do
  $PY continual/run_round4.py --benchmark $B --codec b1 --audit 600 --replay-bytes 99 --out $OUT --skip-existing
done
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 200 --out $OUT --skip-existing
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 100 --out $OUT --skip-existing
for B in split permuted; do
  $PY continual/run_round4.py --benchmark $B --baseline lid --lid-memory 0 --lid-min-acc 0.65 --lid-literal --out $OUT --skip-existing
done
$PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 2000 --lid-min-acc 0.80 --out $OUT --skip-existing
$PY continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 0 --lid-min-acc 0.90 --out $OUT --skip-existing
