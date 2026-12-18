#!/bin/zsh
# Phase 3 dev queue (PREREG_PHASE3_DRAFT.md, sections 3 and 6). Dev seeds 40-44, dev val split
# only for C1/E0/E1 (no audit pool, no test file); C0 as published scores the test file.
# Patch P2 (cached DINO features) runs C0/C1 on the CPU while run_gate.sh holds the GPU. When
# the gate is done, check_p2.py compares cached C0 (40-42) with the gate's uncached runs; if
# that fails, P2 is dropped and the uncached C runs follow on the GPU.
# A result file that exists is skipped, so the queue can be restarted. From the repo root:
#   nohup caffeinate -i -s continual/phase3/run_dev.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
CODE=$ROOT/.local-cop2l/code
OUT=$ROOT/continual/results/phase3
LOG=$OUT/logs/dev
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "dev queue started at $(git rev-parse HEAD)"
[[ -f $CODE/PHASE3_PATCHED ]] || { say "no patched code; run run_gate.sh first"; exit 1 }
VPY=$ROOT/.venv-cop2l/bin/python

# 1. DINO ViT-S/8 feature cache (project environment, MPS), used by E0/E1 and by P2
source .venv-continual/bin/activate
python continual/phase3/encoders3.py --device mps >> $LOG/encoders.log 2>&1 || { say "encoders failed"; exit 1 }
say "features done"

# 2. E0 / E1 (CPU, 4 workers) and cached C0 / C1 (CPU, 4 workers), side by side
{
for s in 40 41 42 43 44; do for B in 1536500 6146000; do for sh in 0 0.25; do echo "$B $sh $s"; done; done; done
} | xargs -P 4 -L 1 zsh -c '
  f='$OUT'/trackB_dev/c100_dino_vits8_er_ace_int4_B${1}_sh$(printf "%.0f" $(( $2 * 100 )))_code_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase3/track_b3.py --budget-bytes $1 --audit-share $2 --seed $3 --role dev 2>&1 | tail -1' _ >> $LOG/trackb.log &
EPID=$!
{
for s in 40 41 42 43 44; do echo "C0 $s"; echo "C1 $s"; done
} | xargs -P 4 -L 1 zsh -c '
  f='$OUT'/${1}c_dev/$(echo $1 | tr C c)_s${2}.json
  [[ -f $f ]] && exit 0
  OMP_NUM_THREADS=3 '$VPY' continual/phase3/run_cop2l.py --arm $1 --cached --code '$CODE' --seed $2 --role dev --device cpu \
    > '$LOG'/${1}c_seed_${2}.log 2>&1
  echo "$(date "+%F %T") $1 cached seed $2 exit $?"' _ >> $LOG/queue.log &
CPID=$!
wait $EPID $CPID
say "E and cached C dev runs done"

# 3. gate result, then the P2 equivalence check
while [[ ! -f $OUT/gate/GATE_RESULT.md ]]; do sleep 300; done
if ! grep -q "Gate G-R: PASS" $OUT/gate/GATE_RESULT.md; then
  say "gate G-R did not pass; stopping before thresholds"; exit 1
fi
$VPY continual/phase3/check_p2.py --code $CODE > $OUT/P2_EQUIVALENCE.md 2>> $LOG/score.log
if grep -q "P2 equivalence: PASS" $OUT/P2_EQUIVALENCE.md; then
  $VPY continual/phase3/claims3.py --code $CODE --cached > $OUT/DEV_SUMMARY.md 2>> $LOG/score.log
  say "dev queue done (P2 used)"
  exit 0
fi

# 4. P2 failed: uncached C0 (seeds 43-44; 40-42 are the gate) and C1 on the GPU
say "P2 equivalence failed; uncached C runs"
for s in 43 44; do
  [[ -f $OUT/C0_dev/cop2l_dino_vit_$s.json ]] && grep -q '"task_9_p1"' $OUT/C0_dev/cop2l_dino_vit_$s.json && continue
  ( cd $CODE && $VPY class_incremental_cifar100_10_tasks_benchmark.py -m cop2l -r $OUT/C0_dev -d cpu -b vit -s $s ) \
    > $LOG/c0_seed_$s.log 2>&1
  say "C0 seed $s exit $?"
done
for s in 40 41 42 43 44; do
  [[ -f $OUT/C1_dev/c1_s$s.json ]] && continue
  $VPY continual/phase3/run_cop2l.py --arm C1 --code $CODE --seed $s --role dev --device cpu > $LOG/c1_seed_$s.log 2>&1
  say "C1 seed $s exit $?"
done
$VPY continual/phase3/claims3.py --code $CODE > $OUT/DEV_SUMMARY.md 2>> $LOG/score.log
say "dev queue done (uncached)"
