#!/bin/sh
# Attempt 4: 1-bit audit storage, 600 audit examples per task, replay slots charged at 785 bytes.
# Run from the repo root, with no other run of this project on the machine.
set -x
PY=".venv-continual/bin/python -I"
$PY continual/run_round4.py --benchmark split --codec b1 --audit 600 --skip-existing
$PY continual/run_round4.py --benchmark permuted --codec b1 --audit 600 --skip-existing
