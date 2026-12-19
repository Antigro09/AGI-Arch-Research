#!/bin/zsh
# Phase 4 confirmatory queue (PREREG_PHASE4.md, section 7). Seeds 600-619, each cell once,
# cached C runs. Refuses unless the preregistration is LOCKED. Existing result files are skipped.
#   nohup caffeinate -i -s continual/phase4/run_confirmatory4.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
CODE=$ROOT/.local-cop2l-tiny/code
VPY=$ROOT/.venv-cop2l/bin/python
OUT=$ROOT/continual/results/phase4
LOG=$OUT/logs/confirmatory
mkdir -p $LOG
grep -q '^STATUS: LOCKED' continual/phase4/PREREG_PHASE4.md || { echo "not locked"; exit 1; }
CONTROL=$(grep -q '"control": true' continual/phase4/PREREG_PHASE4.md && echo 1 || echo 0)
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "confirmatory queue started at $(git rev-parse HEAD), control $CONTROL"

source .venv-continual/bin/activate
{
for s in {600..619}; do for B in 1536500 6146000; do for sh in 0 0.25; do echo "$B $sh $s"; done; done; done
} | xargs -P 4 -L 1 zsh -c '
  f='$OUT'/trackB_confirmatory/tiny_dino_vits8_er_ace_int4_B${1}_sh$(printf "%.0f" $(( $2 * 100 )))_code_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase4/track_b4.py --budget-bytes $1 --audit-share $2 --seed $3 --role confirmatory 2>&1 | tail -1' _ >> $LOG/trackb.log &
EPID=$!
{
for s in {600..619}; do echo "C0 dino $s"; echo "C1 dino $s"; done
if [[ $CONTROL == 1 ]]; then for s in {600..619}; do echo "C0 places365 $s"; echo "C1 places365 $s"; done; fi
} | xargs -P 4 -L 1 zsh -c '
  tag=$([[ $2 == dino ]] && echo c || echo p)
  f='$OUT'/${1}${tag}_confirmatory/$(echo $1 | tr C c)_s${3}.json
  [[ -f $f ]] && exit 0
  OMP_NUM_THREADS=3 '$VPY' continual/phase4/run_cop2l4.py --arm $1 --encoder $2 --code '$CODE' --seed $3 --role confirmatory --device cpu \
    > '$LOG'/${1}${tag}_seed_${3}.log 2>&1
  echo "$(date "+%F %T") $1 $2 seed $3 exit $?"' _ >> $LOG/queue.log
wait $EPID
$VPY continual/phase4/score4.py confirmatory --code $CODE > $OUT/CONFIRMATORY_RESULT.md 2>> $LOG/score.log
say "confirmatory queue done"
