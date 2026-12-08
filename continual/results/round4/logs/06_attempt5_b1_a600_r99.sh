#!/bin/sh
# Attempt 5: 1-bit audit storage (600 per task) and 1-bit replay rows, stored packed and
# charged at 99 bytes per slot. Run from the repo root.
set -x
PY=".venv-continual/bin/python -I"
$PY continual/run_round4.py --benchmark split --codec b1 --audit 600 --replay-bytes 99 --skip-existing
$PY continual/run_round4.py --benchmark permuted --codec b1 --audit 600 --replay-bytes 99 --skip-existing
