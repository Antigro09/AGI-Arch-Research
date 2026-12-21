#!/bin/zsh
# Phase 6 queues (PREREG_PHASE6_DRAFT.md). CPU. A result that exists is skipped, so every stage can
# be restarted. From the repo root, after ../phase5/setup5.sh and with Phase 1's cached features
# (continual/data/phase1_features/imagenet.npz):
#   nohup caffeinate -i -s continual/phase6/run_queue6.sh tune > /dev/null 2>&1 &
#   ... tune          PSMU's grid on seeds 85-87, then writes psmu_config.json
#   ... dev           seeds 80-84, all arms, then DEV_SUMMARY.json
#   ... confirmatory  seeds 800-819, all arms; refuses unless PREREG_PHASE6.md is locked
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
STAGE=$1
P6=$ROOT/continual/phase6
OUT=$ROOT/continual/results/phase6/$STAGE
LOG=$OUT/logs
VPY=$ROOT/.venv-psmu/bin/python
REPO=$ROOT/.local-psmu/repo
case $STAGE in
  tune) ;;
  dev) [[ -f $P6/psmu_config.json ]] || { echo "tune first"; exit 1 } ;;
  confirmatory) grep -q "^STATUS: LOCKED" $P6/PREREG_PHASE6.md 2>/dev/null || { echo "not locked"; exit 1 } ;;
  *) echo "usage: run_queue6.sh tune|dev|confirmatory"; exit 1 ;;
esac
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
export P6 OUT LOG VPY REPO OMP_NUM_THREADS=2

# stdin: "<arm> <seed> [<json settings>]" per line
work() {
  tr '\n' '\0' | xargs -0 -P ${WORKERS:-4} -n 1 zsh -c '
    f=(${(s: :)1}); arm=$f[1]; seed=$f[2]; hp=$f[3]
    case $arm in
      P1|P2) cmd=($VPY $P6/run_psmu6.py) ;;
      *)     cmd=($VPY $P6/run_ours6.py) ;;
    esac
    [[ -n $hp ]] && cmd+=(--hp $hp)
    name=${arm}_s${seed}${hp:+_$(echo $hp | tr -cd "a-z0-9.")}
    $cmd --arm $arm --repo $REPO --seed $seed --out $OUT > $LOG/$name.log 2>&1
    echo "$(date "+%F %T") $name exit $?" >> $LOG/queue.log' _
}

say "$STAGE queue started at $(git rev-parse HEAD)"
if [[ $STAGE == tune ]]; then
  for s in 85 86 87; do $VPY $P6/tune6.py --list P1 --res $OUT | sed "s/^/P1 $s /"; done | work
  for s in 85 86 87; do $VPY $P6/tune6.py --list P2 --res $OUT | sed "s/^/P2 $s /"; done | work
  for arm in P1 P2; do for s in 85 86 87; do
    $VPY $P6/tune6.py --list $arm --edge --res $OUT | sed "s/^/$arm $s /"; done; done | work
  $VPY $P6/tune6.py --pick --res $OUT > $OUT/TUNE_RANKING.json 2>> $LOG/score.log
else
  if [[ $STAGE == dev ]]; then seeds=({80..84}); else seeds=({800..819}); fi
  { for s in $seeds; do echo "P2 $s"; done   # longest first
    for s in $seeds; do for arm in P1 U Ubox V Vbox; do echo "$arm $s"; done; done } | work
  if [[ $STAGE == dev ]]; then
    $VPY $P6/score6.py --res $OUT --dev > $OUT/DEV_SUMMARY.json 2>> $LOG/score.log
  else
    $VPY $P6/score6.py --res $OUT --confirmatory --lock $P6/PREREG_PHASE6.md > $OUT/CONFIRMATORY_RESULT.json 2>> $LOG/score.log
  fi
fi
say "$STAGE done"
