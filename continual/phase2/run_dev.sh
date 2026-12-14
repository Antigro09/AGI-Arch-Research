#!/bin/zsh
# Phase 2 dev queue (PREREG_PHASE2_DRAFT.md, section 6). Dev seeds 20-24, dev val split only;
# no audit pool, no test file. A cell whose result file exists is skipped, so the queue can
# be restarted after a crash. Usage, from the repository root:
#   nohup caffeinate -i -s continual/phase2/run_dev.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
OUT=continual/results/phase2
LOG=$OUT/logs/dev
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "dev queue started at $(git rev-parse HEAD)"

# 1. features (MPS): Places365 on both datasets, ImageNet on Tiny (reported only), and one
#    task-1 encoder per dev seed on Tiny
python continual/phase2/encoders.py --dataset tiny --encoder places365 >> $LOG/encoders.log 2>&1
python continual/phase2/encoders.py --dataset c100 --encoder places365 >> $LOG/encoders.log 2>&1
python continual/phase2/encoders.py --dataset tiny --encoder imagenet >> $LOG/encoders.log 2>&1
for s in {20..24}; do
  python continual/phase2/encoders.py --dataset tiny --encoder task1 --enc-seed $s >> $LOG/encoders.log 2>&1
done
say "encoders done"

# 2. track B (CPU, 8 workers)
{
for s in {20..24}; do for de in "tiny places365" "tiny task1" "c100 places365" "tiny imagenet"; do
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
  f='$OUT'/trackB_dev/${1}_${2}_${3}_${4}_B${5}_sh$(printf "%.0f" $(( $6 * 100 )))_${7}_s${8}.json
  [[ -f $f ]] && exit 0
  es=0; [[ $2 == task1 ]] && es=$8
  python continual/phase2/track_b2.py --dataset $1 --encoder $2 --enc-seed $es --method $3 --quant $4 \
    --budget-bytes $5 --audit-share $6 --audit-store $7 --seed $8 --role dev 2>&1 | tail -1' _ >> $LOG/trackb.log
say "track B dev done: $(ls $OUT/trackB_dev | wc -l) files"
python continual/phase2/summarize_dev.py > $OUT/DEV_SUMMARY.md 2>> $LOG/queue.log
say "summarised"
