#!/bin/sh
# Search batch 1 (NOTES.md): 8 configurations, reproduction seeds 0 to 4, one thread each.
# Run from the repo root.
PY=".venv-continual/bin/python -I"
OUT=continual/results/round4/lid_reproduction/search
LOG=continual/results/round4/lid_reproduction/logs
n=0
for layout in pool nopool; do
  for acc in 0.65 0.85; do
    for rule in literal until_active; do
      n=$((n + 1))
      $PY continual/run_lid_paper.py --out $OUT --layout $layout --min-acc $acc --iter-rule $rule \
        --seeds 0 1 2 3 4 --threads 1 > $LOG/01_search_batch1_$n.log 2>&1 &
    done
  done
done
wait
