#!/bin/sh
# Reruns five stored search runs with the final code and compares them with the stored
# results. The stored runs were made with earlier versions of lid_paper.py (the options
# added later default to the earlier behaviour). One thread. Run from the repo root.
PY=".venv-continual/bin/python -I"
R=continual/results/round4/lid_reproduction
OUT=$R/checks/final_code
run() { $PY continual/run_lid_paper.py --out $OUT --threads 1 --skip-existing "$@"; }
run --layout pool --min-acc 0.65 --iter-rule literal --select largest_valid --seeds 0
run --layout pool --min-acc 0.65 --iter-rule literal --select last --head seen --seeds 0
run --layout nopool --min-acc 0.80 --iter-rule literal --select last --size-scale 10 --seeds 1
run --layout nopool --min-acc 0.80 --iter-rule literal --select last --size-scale 10 --on-miss search --seeds 1
run --layout nopool --min-acc 0.80 --iter-rule literal --select last --size-scale 30 --seeds 3
$PY - "$R" <<'PYEOF'
import glob, json, sys
root = sys.argv[1]
keys = ["pairs", "acc_curve", "cert_curve", "R", "C", "buffer_calls_per_task", "n_params", "box_mean_radius_per_layer", "lid_log"]
bad = 0
for f in sorted(glob.glob(f"{root}/checks/final_code/*/b0/s*.json")):
    new = json.load(open(f))
    old = json.load(open(f.replace("/checks/final_code/", "/search/")))
    same = all(new[k] == old[k] for k in keys)
    bad += not same
    print(f"{new['name']} seed {new['seed']}: stored code {str(old.get('code_sha256', 'not recorded'))[:12]}, "
          f"final code {new['code_sha256'][:12]}, {'identical' if same else 'DIFFERENT'} "
          f"(pairs, curves, per-task tables, every box search)")
print("all identical" if not bad else f"{bad} DIFFERENT")
PYEOF
