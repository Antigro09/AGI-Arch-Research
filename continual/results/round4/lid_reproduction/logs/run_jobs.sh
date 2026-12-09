#!/bin/sh
# Runs the jobs of a job file, a few at a time, one thread each. Run from the repo root.
# Job file: one job per line, "LOGNAME FLAGS...".
# Usage: run_jobs.sh JOBFILE OUTDIR [JOBS_AT_A_TIME, default 8]
JOBS=$1
OUT=$2
N=${3:-8}
LOG=continual/results/round4/lid_reproduction/logs
grep -v '^#' "$JOBS" | grep -v '^ *$' | xargs -P "$N" -L 1 sh -c '
  name=$1; shift
  .venv-continual/bin/python -I continual/run_lid_paper.py --out "$0" --threads 1 "$@" > "'$LOG'/$name.log" 2>&1
' "$OUT"
