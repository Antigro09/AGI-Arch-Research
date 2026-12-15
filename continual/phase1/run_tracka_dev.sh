#!/bin/zsh
# Track A dev: from-scratch learners at the byte budget with a write-only raw-image audit.
# Dev seed 10, role dev (validation split; audit pool and test file not read).
# Usage: run_tracka_dev.sh [workers]
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
W=${1:-3}
OUT=continual/results/phase1
mkdir -p $OUT/logs
{
for m in er_ace derpp; do
  for a in 0 50 100; do echo "$m 6146000 $a 10"; done
  for a in 0 125 250; do echo "$m 15365000 $a 10"; done
done
} | xargs -P $W -L 1 zsh -c '
  ls '$OUT'/dev/${1}_m*_B${2}_a${3}_s${4}.json >/dev/null 2>&1 && exit 0
  python continual/phase1/run.py --method $1 --budget-bytes $2 --audit-per-task $3 --seed $4 --role dev \
    --save-correct > '$OUT'/logs/trackA_dev_${1}_B${2}_a${3}_s${4}.log 2>&1' _
echo "track A dev finished $(date)" >> $OUT/logs/trackA_dev_queue.log
