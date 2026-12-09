#!/bin/sh
# Baseline (b), `lid` with a buffer of 2000 on Permuted-MNIST, one minimum accuracy per call.
# Usage: sh 02_lid_permuted_buffer.sh 0.65     (from the repo root; three of these ran side by side)
set -x
.venv-continual/bin/python -I continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 2000 --lid-min-acc "$1" --threads 2 --skip-existing
