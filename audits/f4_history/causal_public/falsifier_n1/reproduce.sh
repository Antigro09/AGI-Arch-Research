#!/bin/zsh
# Falsifier N1: exact build and run commands, from the repository root.
# usage: zsh audits/f4_history/causal_public/falsifier_n1/reproduce.sh EMPTY_SCRATCH_DIR NEW_OUTPUT_DIR
# Binaries and large intermediates go to $1. Outputs go to $2, which must not exist.
# This is a transcription of the commands that were run (the stored outputs in this
# directory came from them); it has not itself been executed end to end.
# Apple clang, Python 3.9 standard library, 8 threads. Longest step: about 3 minutes.
set -eu
BIN="$1"; OUT="$2"; A=audits/f4_history/causal_public; F=$A/falsifier_n1; N1=$A/cycle_n1
mkdir "$OUT" "$OUT/reprice_runs" "$OUT/search_runs"
FLAGS=(-O2 -std=c++17 -ffp-contract=off -Wall -Wextra)

# programs: the unmodified N1 program, the derived re-pricing program, the independent enumerator, the N0 probe
clang++ $FLAGS -o "$BIN/n1_capped" $N1/n1_capped.cpp
python3 -B -I $F/build_reprice.py $N1/n1_capped.cpp "$OUT/n1_reprice.cpp"
clang++ $FLAGS -o "$BIN/n1_reprice" "$OUT/n1_reprice.cpp"
python3 -B -I $F/build_bf_ctrl.py $A/falsifier_m1/bf_enum.cpp "$OUT/bf_ctrl.cpp"
clang++ $FLAGS -o "$BIN/bf_ctrl" "$OUT/bf_ctrl.cpp"
for T in 4 8 9 10 11 12 13 14 15 16; do clang++ $FLAGS -DPROBE_T=$T -o "$BIN/n0_probe_T$T" $A/falsifier_m1/n0_probe.cpp; done

# 1. price list (C3): baseline reproduction of run2/run3, then stricter lists
python3 -B -I $F/reprice_sweep.py "$BIN/n1_reprice" $N1/shortlist.tsv "$OUT/reprice_runs" "$OUT/reprice_summary.tsv"
X_CUR2=124 "$BIN/n1_reprice" list "$OUT/reprice_runs/cur2_124_declared.json" 8 $N1/shortlist.tsv
X_CUR2=124 "$BIN/n1_reprice" list_tiebreak "$OUT/reprice_runs/cur2_124_tiebreak.json" 8 $N1/shortlist.tsv

# 2. evaluated cost by independent code (24 exact rows, case C, then all 25 passive rows exactly)
python3 -B -I $F/bf_check.py "$BIN/bf_ctrl" "$OUT/reprice_runs/P0_declared.json" "$OUT/reprice_runs/P0_tiebreak.json" $N1/run1/declared.json "$OUT/bf_check.json"
python3 -B -I $F/bf_passive_all.py "$BIN/bf_ctrl" "$OUT/reprice_runs/P0_declared.json" "$OUT/reprice_runs/P0_tiebreak.json" "$OUT/bf_passive_all.json"

# 3. search (families in the order they were run; C9, C10, R2 were added after B9/B10 fell short)
for fam in A8 B9 B10 R C9 C10 R2; do
  python3 -B -I $F/search.py $fam 1 "$BIN/n1_reprice" "$BIN" "$BIN/search" "$OUT/search_runs/${fam}_s1.json"
done

# 4. confirmation of the reported environments: N0 probe, UNMODIFIED n1_capped (multipliers 1, 2),
#    derived program (multiplier 4), independent enumerator
python3 -B -I $F/confirm.py $F/confirm_x2.envs "$BIN/n1_capped" "$BIN/n1_reprice" "$BIN/bf_ctrl" "$BIN" "$BIN/confirm" "$OUT/counterexample_x2.tsv" "$OUT/confirm_x2.json"
python3 -B -I $F/confirm.py $F/confirm_x4.envs "$BIN/n1_capped" "$BIN/n1_reprice" "$BIN/bf_ctrl" "$BIN" "$BIN/confirm" "$OUT/counterexample_x4.tsv" "$OUT/confirm_x4.json"

# Shortest trace for the multiplier-2 counterexample, with the N1 program alone and the stored list file:
#   "$BIN/n1_capped" list          NEW1.json 8 $F/counterexample_x2.tsv
#   "$BIN/n1_capped" list_tiebreak NEW2.json 8 $F/counterexample_x2.tsv
# expected stdout (both): environments 4 passive 0 check_failures 0 ... H_x2>0.05 4 largest_H_x1 0.2250169775 (row 0) largest_H_x2 0.2250169775 (row 0)
# Rows 0-2 (E1-E3) have simple-rule headroom 0.0600; row 3 (E4) has 0.0480 and is the multiplier-4 near miss.
# Simple rules for row 0, independently of the probe:
#   "$BIN/bf_ctrl" sched=5:0,15:0,15:0,15:0,15:0,14:1,11:1,10:1 R=8 passive=0 price=2.5 rel=0.99 erase=0.0 prior=.25,.25,.25,.25 bits=relevant cancel=1 policy=opt     -> 0.1499830225
#   ... policy=set -> 0.2100080225   policy=myopic -> 0.375   policy=never -> 0.375
#   ... policy=ctrl dfit=3,3,3,3,3,3,4,2 -> 0.375   (the depths n1_capped uses at multiplier 2)
