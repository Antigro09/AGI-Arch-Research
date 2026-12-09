#!/bin/sh
# Timing pass for baseline (a): the round-3 arm, unchanged, at its dev-best audit sizes for
# claim 1, rerun alone on the machine so that its wall time can be set next to the round-4
# variant's. The accuracies and floors must equal the committed round-3 files.
set -x
PY=".venv-continual/bin/python -I"
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 200 --skip-existing
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 100 --skip-existing
