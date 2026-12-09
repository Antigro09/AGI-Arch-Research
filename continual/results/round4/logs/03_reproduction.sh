#!/bin/sh
# The round-3 arm through the round-4 runner (raw storage, 100 audit examples per task).
# Not an attempt: it checks the new runner against round 3 and stores per-example outcomes,
# which the bound-only attempts are scored from.
set -x
PY=".venv-continual/bin/python -I"
$PY continual/run_round4.py --benchmark split --codec u8 --audit 100 --skip-existing
$PY continual/run_round4.py --benchmark permuted --codec u8 --audit 100 --skip-existing
