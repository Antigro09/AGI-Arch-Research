#!/bin/sh
# Falsifier M1/N0: exact build and run commands (from the repository root).
# Binaries go to a scratch directory given as $1; every output path below must not exist.
# Apple clang 21, Python 3.9 standard library. Peak memory about 1.6 GB (bf_enum, R=3 with
# all eight bits, or R=8 on relevant bits); the cap sweep uses 3 threads.
set -eu
BIN="$1"; A=audits/f4_history/causal_public; F=$A/falsifier_m1; INC=.local-f4-m/extracted/f4_search_diagnostic
FLAGS="-O2 -std=c++17 -ffp-contract=off -Wall -Wextra"
clang++ $FLAGS -o "$BIN/bf_enum" $F/bf_enum.cpp
clang++ $FLAGS -I $INC -o "$BIN/m1_bound" $A/cycle_m1/m1_bound.cpp
clang++ $FLAGS -I $INC -DF4_SEARCH_MULTIPLIER=4 -o "$BIN/m1_bound_4x" $A/cycle_m1/m1_bound.cpp
python3 -B -I $A/cycle_m1/build_universal_variant.py $A/cycle_m1/m1_bound.cpp $F/m1_bound_universal_variant_new.cpp
clang++ $FLAGS -I $INC -o "$BIN/m1_bound_univ" $F/m1_bound_universal_variant_new.cpp
clang++ $FLAGS -I $INC -o "$BIN/law_tab" $F/law_tab.cpp
clang++ -O2 -std=c++17 -o "$BIN/seed_bias" $F/seed_bias.cpp
python3 -B -I $F/build_n0_probe.py $A/cycle_n0/n0_map.cpp $F/n0_probe_new.cpp
clang++ $FLAGS -o "$BIN/n0_probe" $F/n0_probe_new.cpp
clang++ $FLAGS -DPROBE_T=4 -o "$BIN/n0_probe_T4_A4" $F/n0_probe_new.cpp
# Claim A
python3 -B -I $F/bf_p4_reveals.py "$BIN/bf_enum" "$BIN/m1_bound" "$BIN/m1_bound_univ" $F/bf_p4_reveals_new
python3 -B -I $F/bf_vs_solver.py "$BIN/m1_bound" "$BIN/bf_enum" $A/cycle_m1/roster_stationary $F/bf_vs_solver_new
"$BIN/law_tab" 3000000 100000 > $F/law_tab_new.json
python3 -B -I $F/receipts_check.py $A/cycle_m1/roster_stationary/roster.json $A/cycle_m1/roster_stationary/family_summary.json
python3 -B -I $F/batch_means.py $A/cycle_m1/case_p4/episodes.tsv
python3 -B -I $F/cap_sweep.py "$BIN/m1_bound" "$BIN/m1_bound_4x" $A/cycle_m1/roster_stationary/roster.json $F/cap_sweep_new 20000 3
# Claim B
python3 -B -I $F/n0_rule_check.py "$BIN/bf_enum" $A/cycle_n0/run1/map.json $F/n0_rule_check_new.json
python3 -B -I $F/n0_counterexamples.py "$BIN/n0_probe" "$BIN/n0_probe_T4_A4" "$BIN/bf_enum" $F/n0_counterexamples_new.json
python3 -B -I $F/n0_mclass_envs.py 0 > "$BIN/mclass_nopassive.env"
"$BIN/n0_probe" 1 "$BIN/mclass_nopassive.env" > "$BIN/mclass_nopassive.jsonl"
