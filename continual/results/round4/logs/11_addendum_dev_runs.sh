#!/bin/sh
# Addendum 1, sections A, B and C: dev seeds 0 to 4 only. One process at a time with nothing
# else started by this session, so the wall seconds in the result files are the ones that
# are reported. Run from the repo root. uptime is printed so the load can be seen.
set -x
PY=".venv-continual/bin/python -I"
uptime
# A. The variant with example ids, the outcome log and the counts charged (attempt 6).
$PY continual/run_round4.py --benchmark split --codec b1 --audit 600 --replay-bytes 99 --charged --skip-existing
$PY continual/run_round4.py --benchmark permuted --codec b1 --audit 600 --replay-bytes 99 --charged --skip-existing
# B. The uncertified control: the same replay learner on the same 1-bit rows, no audit.
$PY continual/run_round4.py --benchmark split --control --skip-existing
$PY continual/run_round4.py --benchmark permuted --control --skip-existing
# C. Split CIFAR-10: the variant, baseline (a) at its three audit sizes, the control.
$PY continual/run_round4.py --benchmark split_cifar10 --codec b1 --audit 600 --replay-bytes 385 --charged --skip-existing
for A in 50 100 200; do
  $PY continual/run_round4.py --benchmark split_cifar10 --codec u8 --audit $A --skip-existing
done
$PY continual/run_round4.py --benchmark split_cifar10 --control --skip-existing
uptime
