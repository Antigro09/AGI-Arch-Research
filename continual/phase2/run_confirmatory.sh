#!/bin/zsh
# Phase 2 confirmatory queue (PREREG_PHASE2.md, section 7). Seeds 300-319, each cell once.
# Refuses to start unless the preregistration is LOCKED. A cell whose result file exists is
# skipped, so the queue can be restarted after a crash without rerunning anything.
# Usage, from the repository root:
#   nohup caffeinate -i -s continual/phase2/run_confirmatory.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
grep -q '^STATUS: LOCKED' continual/phase2/PREREG_PHASE2.md || { echo "not locked"; exit 1; }
OUT=continual/results/phase2
LOG=$OUT/logs/confirmatory
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "queue started at $(git rev-parse HEAD)"

# 1. features: the Places365 and ImageNet caches from dev are reused (same weights, same
#    images); one task-1 encoder per confirmatory seed on Tiny
for s in {300..319}; do
  python continual/phase2/encoders.py --dataset tiny --encoder task1 --enc-seed $s >> $LOG/encoders.log 2>&1
done
say "encoders done"

# 2. track B (CPU, 8 workers)
{
for s in {300..319}; do for de in "tiny places365" "tiny task1" "c100 places365" "tiny imagenet"; do
  for B in 1536500 6146000; do
    echo "$de ncm int4 $B 0 code $s"
    echo "$de ncm int4 $B 0.25 code $s"
    echo "$de er_ace fp32 $B 0 code $s"
    echo "$de er_ace int4 $B 0 code $s"
    echo "$de er_ace int4 $B 0.25 code $s"
    echo "$de er_ace int4 $B 0.25 fp32 $s"
  done
done; done
} | xargs -P 8 -L 1 zsh -c '
  f='$OUT'/trackB_confirmatory/${1}_${2}_${3}_${4}_B${5}_sh$(printf "%.0f" $(( $6 * 100 )))_${7}_s${8}.json
  [[ -f $f ]] && exit 0
  es=0; [[ $2 == task1 ]] && es=$8
  python continual/phase2/track_b2.py --dataset $1 --encoder $2 --enc-seed $es --method $3 --quant $4 \
    --budget-bytes $5 --audit-share $6 --audit-store $7 --seed $8 --role confirmatory 2>&1 | tail -1' _ >> $LOG/trackb.log
say "track B done: $(ls $OUT/trackB_confirmatory | wc -l) files"
python continual/phase2/score_phase2.py > $OUT/CONFIRMATORY_RESULT.md 2>> $LOG/queue.log
say "scored"
