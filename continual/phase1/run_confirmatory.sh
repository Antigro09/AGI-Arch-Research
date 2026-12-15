#!/bin/zsh
# Phase 1 confirmatory queue (PREREG_PHASE1.md, section 5). Seeds 100-119, each cell once.
# Refuses to start unless the preregistration is LOCKED. A cell whose result file exists is
# skipped, so the queue can be restarted after a crash without rerunning anything.
# Usage: nohup caffeinate -i -s continual/phase1/run_confirmatory.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
grep -q '^STATUS: LOCKED' continual/phase1/PREREG_PHASE1.md || { echo "not locked"; exit 1; }
OUT=continual/results/phase1
LOG=$OUT/logs/confirmatory
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "queue started at $(git rev-parse HEAD)"

# 1. frozen encoders: ImageNet (cached already) and one task-1 encoder per run seed
for s in {100..119}; do
  python continual/phase1/features.py --encoder task1 --enc-seed $s >> $LOG/encoders.log 2>&1
done
say "encoders done"

# 2. track B (CPU, 8 workers): B0 ncm no audit, B1 fp32 replay no audit, B2, B3, B4, ncm with audit
{
for s in {100..119}; do for enc in imagenet task1; do for B in 1536500 6146000; do
  echo "$enc ncm int4 $B 0 code $s"
  echo "$enc ncm int4 $B 0.25 code $s"
  echo "$enc er_ace fp32 $B 0 code $s"
  echo "$enc er_ace int4 $B 0 code $s"
  echo "$enc er_ace int4 $B 0.25 code $s"
  echo "$enc er_ace int4 $B 0.25 fp32 $s"
done; done; done
} | xargs -P 8 -L 1 zsh -c '
  f='$OUT'/trackB_confirmatory/${1}_${2}_${3}_B${4}_sh$(printf "%.0f" $(( $5 * 100 )))_${6}_s${7}.json
  [[ -f $f ]] && exit 0
  es=0; [[ $1 == task1 ]] && es=$7
  python continual/phase1/track_b.py --encoder $1 --enc-seed $es --method $2 --quant $3 --budget-bytes $4 \
    --audit-share $5 --audit-store $6 --seed $7 --lr 0.01 --role confirmatory 2>&1 | tail -1' _ >> $LOG/trackb.log
say "track B done: $(ls $OUT/trackB_confirmatory | wc -l) files"

# 3. track A (MPS, 3 workers): ER-ACE seeds 100-119 (claimed), then DER++ seeds 100-104 (reported)
{
for s in {100..119}; do
  echo "er_ace 6146000 0 $s"; echo "er_ace 6146000 50 $s"
  echo "er_ace 15365000 0 $s"; echo "er_ace 15365000 125 $s"
done
for s in {100..104}; do
  echo "derpp 6146000 0 $s"; echo "derpp 6146000 50 $s"
  echo "derpp 15365000 0 $s"; echo "derpp 15365000 125 $s"
done
} | xargs -P 3 -L 1 zsh -c '
  ls '$OUT'/confirmatory/${1}_m*_B${2}_a${3}_s${4}.json >/dev/null 2>&1 && exit 0
  python continual/phase1/run.py --method $1 --budget-bytes $2 --audit-per-task $3 --seed $4 --role confirmatory \
    > '$LOG'/trackA_${1}_B${2}_a${3}_s${4}.log 2>&1' _
say "track A done: $(ls $OUT/confirmatory/*.json | wc -l) files"
python continual/phase1/score_confirmatory.py > $OUT/CONFIRMATORY_RESULT.md 2>> $LOG/queue.log
say "scored"
