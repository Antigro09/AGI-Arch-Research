#!/bin/zsh
# Phase 3 dev queue (PREREG_PHASE3_DRAFT.md, section 6). Dev seeds 40-44, dev val split only:
# no audit pool, no test file for C1/E0/E1. C0 (the authors' run as published) reads the test
# file, as in gate G-R. A result file that exists is skipped, so the queue can be restarted.
# Runs after run_gate.sh has set up .venv-cop2l and .local-cop2l/code. Usage, from the repo root:
#   nohup caffeinate -i -s continual/phase3/run_dev.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
CODE=$ROOT/.local-cop2l/code
OUT=$ROOT/continual/results/phase3
LOG=$OUT/logs/dev
DEVICE=${DEVICE:-mps}
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "dev queue started at $(git rev-parse HEAD), device $DEVICE"
[[ -f $CODE/PHASE3_PATCHED ]] || { say "no patched code; run run_gate.sh first"; exit 1 }

# 1. DINO ViT-S/8 feature cache for E0/E1 (project environment, MPS)
source .venv-continual/bin/activate
python continual/phase3/encoders3.py --device $DEVICE >> $LOG/encoders.log 2>&1 || { say "encoders failed"; exit 1 }
say "features done"

# 2. E0 / E1 (CPU, 8 workers), in the background while the GPU runs C0/C1
{
for s in 40 41 42 43 44; do for B in 1536500 6146000; do for sh in 0 0.25; do
  echo "$B $sh $s"
done; done; done
} | xargs -P 8 -L 1 zsh -c '
  f='$OUT'/trackB_dev/c100_dino_vits8_er_ace_int4_B${1}_sh$(printf "%.0f" $(( $2 * 100 )))_code_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase3/track_b3.py --budget-bytes $1 --audit-share $2 --seed $3 --role dev 2>&1 | tail -1' _ >> $LOG/trackb.log &
EPID=$!

# 3. wait for gate G-R; C runs only if it passed
while [[ ! -f $OUT/gate/GATE_RESULT.md ]]; do sleep 300; done
if ! grep -q "Gate G-R: PASS" $OUT/gate/GATE_RESULT.md; then
  say "gate G-R did not pass; C0/C1 dev runs not started"; wait $EPID; exit 1
fi
VPY=$ROOT/.venv-cop2l/bin/python
for s in 43 44; do  # C0 seeds 40-42 are the gate runs
  [[ -f $OUT/C0_dev/cop2l_dino_vit_$s.json ]] && continue
  say "C0 seed $s start"
  ( cd $CODE && $VPY class_incremental_cifar100_10_tasks_benchmark.py -m cop2l -r $OUT/C0_dev -d $DEVICE -b vit -s $s ) \
    > $LOG/c0_seed_$s.log 2>&1
  say "C0 seed $s exit $?"
done
for s in 40 41 42 43 44; do
  [[ -f $OUT/C1_dev/c1_s$s.json ]] && continue
  say "C1 seed $s start"
  $VPY continual/phase3/run_c1.py --code $CODE --seed $s --role dev --device $DEVICE > $LOG/c1_seed_$s.log 2>&1
  say "C1 seed $s exit $?"
done
wait $EPID
$VPY continual/phase3/claims3.py --code $CODE > $OUT/DEV_SUMMARY.md 2>> $LOG/score.log
say "dev queue done"
