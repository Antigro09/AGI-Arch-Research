#!/bin/zsh
# Phase 3 confirmatory queue (PREREG_PHASE3.md, section 7). Seeds 500-519, each cell once.
# Refuses to start unless the preregistration is LOCKED. A cell whose result file exists is
# skipped, so the queue can be restarted after a crash without rerunning anything.
# Usage, from the repository root:
#   nohup caffeinate -i -s continual/phase3/run_confirmatory.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
CODE=$ROOT/.local-cop2l/code
OUT=$ROOT/continual/results/phase3
LOG=$OUT/logs/confirmatory
DEVICE=${DEVICE:-cpu}
mkdir -p $LOG
grep -q '^STATUS: LOCKED' continual/phase3/PREREG_PHASE3.md || { echo "not locked"; exit 1; }
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "confirmatory queue started at $(git rev-parse HEAD), device $DEVICE"

source .venv-continual/bin/activate
{
for s in {500..519}; do for B in 1536500 6146000; do for sh in 0 0.25; do
  echo "$B $sh $s"
done; done; done
} | xargs -P 4 -L 1 zsh -c '
  f='$OUT'/trackB_confirmatory/c100_dino_vits8_er_ace_int4_B${1}_sh$(printf "%.0f" $(( $2 * 100 )))_code_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase3/track_b3.py --budget-bytes $1 --audit-share $2 --seed $3 --role confirmatory 2>&1 | tail -1' _ >> $LOG/trackb.log &
EPID=$!

VPY=$ROOT/.venv-cop2l/bin/python
if grep -q '"cached": true' continual/phase3/PREREG_PHASE3.md; then
  # patch P2 passed its equivalence check in dev: cached C0/C1 on the CPU, 4 at a time
  {
  for s in {500..519}; do echo "C0 $s"; echo "C1 $s"; done
  } | xargs -P 4 -L 1 zsh -c '
    f='$OUT'/${1}c_confirmatory/$(echo $1 | tr C c)_s${2}.json
    [[ -f $f ]] && exit 0
    OMP_NUM_THREADS=3 '$VPY' continual/phase3/run_cop2l.py --arm $1 --cached --code '$CODE' --seed $2 --role confirmatory --device cpu \
      > '$LOG'/${1}c_seed_${2}.log 2>&1
    echo "$(date "+%F %T") $1 cached seed $2 exit $?"' _ >> $LOG/queue.log
else
  for s in {500..519}; do
    if ! grep -qs '"task_9_p1"' $OUT/C0_confirmatory/cop2l_dino_vit_$s.json; then
      say "C0 seed $s start"
      ( cd $CODE && $VPY class_incremental_cifar100_10_tasks_benchmark.py -m cop2l -r $OUT/C0_confirmatory -d $DEVICE -b vit -s $s ) \
        > $LOG/c0_seed_$s.log 2>&1
      say "C0 seed $s exit $?"
    fi
    if [[ ! -f $OUT/C1_confirmatory/c1_s$s.json ]]; then
      say "C1 seed $s start"
      $VPY continual/phase3/run_cop2l.py --arm C1 --code $CODE --seed $s --role confirmatory --device $DEVICE > $LOG/c1_seed_$s.log 2>&1
      say "C1 seed $s exit $?"
    fi
  done
fi
wait $EPID
$VPY continual/phase3/score_phase3.py --code $CODE > $OUT/CONFIRMATORY_RESULT.md 2>> $LOG/score.log
say "confirmatory queue done"
