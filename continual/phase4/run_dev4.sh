#!/bin/zsh
# Phase 4 dev queue (PREREG_PHASE4_DRAFT.md, sections 5 and 6). Dev seeds 60-64, dev val split
# for C1/E0/E1 (no audit pool, no test file for them); C0 as published scores the test file.
# All C runs use cached features (patch P2). CONTROL=0 skips the Places365 control arms.
# A result file that exists is skipped, so the queue can be restarted. From the repo root:
#   nohup caffeinate -i -s continual/phase4/run_dev4.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
ZIP=${COP2L_ZIP:-$ROOT/CoP2L_paper_code-0058.zip}
CODE=$ROOT/.local-cop2l-tiny/code
VPY=$ROOT/.venv-cop2l/bin/python
OUT=$ROOT/continual/results/phase4
LOG=$OUT/logs/dev
CONTROL=${CONTROL:-1}
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "dev queue started at $(git rev-parse HEAD), control $CONTROL"
[[ -x $VPY ]] || { say "no .venv-cop2l (built by Phase 3's run_gate.sh)"; exit 1 }

# 1. patched code (P0-T, P0b, P1; refuses if the zip hash or any anchor differs)
if [[ ! -f $CODE/PHASE4_PATCHED ]]; then
  mkdir -p $ROOT/.local-cop2l-tiny
  $VPY continual/phase4/patch_tiny.py --zip $ZIP --out $CODE >> $LOG/patch.log 2>&1 || { say "patch failed"; exit 1 }
fi

# 2. DINO ViT-S/8 features of Tiny ImageNet (project environment; mps checked against the CPU)
source .venv-continual/bin/activate
python continual/phase4/encoders4.py --device ${FEAT_DEVICE:-mps} >> $LOG/encoders.log 2>&1 || { say "encoders failed"; exit 1 }
if [[ $CONTROL == 1 && ! -f continual/data/phase2_features/tiny_places365.npz ]]; then
  say "Places365 cache missing (Phase 2's encoders.py --dataset tiny --encoder places365)"; exit 1
fi
say "features done"

# 3. E0 / E1 (CPU, 4 workers) and cached C runs (CPU, 4 workers), side by side.
#    Gate seeds first so GATE_RESULT.md can be written as early as possible.
{
for s in 60 61 62 63 64; do for B in 1536500 6146000; do for sh in 0 0.25; do echo "$B $sh $s"; done; done; done
} | xargs -P 4 -L 1 zsh -c '
  f='$OUT'/trackB_dev/tiny_dino_vits8_er_ace_int4_B${1}_sh$(printf "%.0f" $(( $2 * 100 )))_code_s${3}.json
  [[ -f $f ]] && exit 0
  python continual/phase4/track_b4.py --budget-bytes $1 --audit-share $2 --seed $3 --role dev 2>&1 | tail -1' _ >> $LOG/trackb.log &
EPID=$!
{
for s in 60 61 62; do echo "C0 dino $s"; done
for s in 63 64; do echo "C0 dino $s"; done
for s in 60 61 62 63 64; do echo "C1 dino $s"; done
if [[ $CONTROL == 1 ]]; then for s in 60 61 62 63 64; do echo "C0 places365 $s"; echo "C1 places365 $s"; done; fi
} | xargs -P 4 -L 1 zsh -c '
  tag=$([[ $2 == dino ]] && echo c || echo p)
  f='$OUT'/${1}${tag}_dev/$(echo $1 | tr C c)_s${3}.json
  [[ -f $f ]] && exit 0
  OMP_NUM_THREADS=3 '$VPY' continual/phase4/run_cop2l4.py --arm $1 --encoder $2 --code '$CODE' --seed $3 --role dev --device cpu \
    > '$LOG'/${1}${tag}_seed_${3}.log 2>&1
  echo "$(date "+%F %T") $1 $2 seed $3 exit $?"' _ >> $LOG/queue.log &
CPID=$!
wait $EPID $CPID
say "E and C dev runs done"

# 4. gate, then the dev summary with the threshold rule
$VPY continual/phase4/score4.py gate --code $CODE > $OUT/GATE_RESULT.md 2>> $LOG/score.log
if ! grep -q "Gate G-R: PASS" $OUT/GATE_RESULT.md; then
  say "gate G-R did not pass; stopping before thresholds"; exit 1
fi
$VPY continual/phase4/score4.py dev --code $CODE $([[ $CONTROL == 1 ]] && echo --control) > $OUT/DEV_SUMMARY.md 2>> $LOG/score.log
say "dev queue done"
