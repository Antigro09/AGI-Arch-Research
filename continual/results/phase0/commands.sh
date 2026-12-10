#!/bin/sh
# Phase 0 confirmatory run (continual/PREREG_PHASE0.md). Run from the repo root, once, after the
# lock commit. Every runner call is refused until PREREG_PHASE0.md holds "STATUS: LOCKED".
# A result file that exists is never replaced; if the run is interrupted, run only the seeds
# of a call that have no result file yet. Six calls run at a time, 3 threads each, CPU only.
set -e
PY=".venv-continual/bin/python -I"
A="200 201 202 203 204 205 206 207 208 209"
B="210 211 212 213 214 215 216 217 218 219"
mkdir -p continual/results/phase0/logs
for bench in split permuted; do
  for arm in variant baseline control; do
    for half in A B; do
      eval seeds=\$$half
      $PY continual/run_phase0.py --benchmark $bench --arm $arm --seeds $seeds --confirm --threads 3 \
        > continual/results/phase0/logs/${bench}_${arm}_${half}.log 2>&1 &
    done
  done
  wait
done
$PY continual/summarize_phase0.py --json continual/results/phase0/summary.json \
  > continual/results/phase0/SUMMARY.md
