#!/bin/zsh
# Gate G0 queue (README.md, "Gate G0"). Seed 0 first so a gross miss shows early.
# Usage: continual/phase1/run_g0.sh [parallel workers, default 3]
# Skips runs whose JSON already exists. Logs to continual/results/phase1/logs/.
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
W=${1:-3}
OUT=continual/results/phase1
mkdir -p $OUT/logs $OUT/protocol
jobs_list=()
for s in 0 1 2; do
  for m in 500 2000; do
    jobs_list+=("derpp $m $s" "er_ace $m $s")
  done
  [[ $s == 0 ]] && jobs_list+=("sgd 0 0" "joint 0 0")
done
printf '%s\n' "${jobs_list[@]}" | xargs -P $W -L 1 zsh -c '
  f='$OUT'/protocol/${1}_m${2}_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase1/run.py --method $1 --buffer $2 --seed $3 --role protocol \
    > '$OUT'/logs/g0_${1}_m${2}_s${3}.log 2>&1' _
echo "G0 queue finished $(date)"
