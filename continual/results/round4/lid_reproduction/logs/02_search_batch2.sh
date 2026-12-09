#!/bin/sh
# Search batch 2 (NOTES.md): 8 configurations, reproduction seeds 0 to 4, one thread each,
# four at a time. Run from the repo root.
PY=".venv-continual/bin/python -I"
OUT=continual/results/round4/lid_reproduction/search
LOG=continual/results/round4/lid_reproduction/logs
run() {  # number, then runner flags
  n=$1; shift
  $PY continual/run_lid_paper.py --out $OUT --iter-rule literal --seeds 0 1 2 3 4 --threads 1 "$@" > $LOG/02_search_batch2_$n.log 2>&1 &
}
run 9  --layout pool --head seen --min-acc 0.65 --select largest_valid
run 10 --layout pool --head seen --min-acc 0.65 --select last
run 11 --layout pool --head seen --min-acc 0.85 --select last
run 12 --layout pool --head all --min-acc 0.65 --select last
wait
run 13 --layout pool --head all --min-acc 0.85 --select last
run 14 --layout pool --head seen --min-acc 0.75 --select last
run 15 --layout stride --head seen --min-acc 0.65 --select last
run 16 --layout nopool --head seen --min-acc 0.65 --select last
wait
