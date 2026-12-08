#!/bin/sh
# Falsifier N2: reproduce the counterexamples, the rule-defined family and the independent checks.
# usage (from the repository root): sh audits/f4_history/causal_public/falsifier_n2/reproduce.sh NEW_SCRATCH_DIR [THREADS]
# Writes only into NEW_SCRATCH_DIR (must not exist). About four minutes on 16 threads.
# Not rerun here (commands for the record; both are guided, post-selected searches / exploration grids):
#   python3 -B -I $F/search_n2.py BIN/n2_portfolio SCRATCH NEW_PREFIX 3 1 30 5      (and with 6 in place of 3)
#   python3 -B -I $F/pivot_grid.py    BIN/n2_portfolio $F/gen_pivot_family.py    SCRATCH NEW.tsv 1000 1 16 GRID
#   python3 -B -I $F/balanced_grid.py BIN/n2_portfolio $F/gen_balanced_family.py SCRATCH NEW.tsv 1000 1 16 GRID
set -eu
D=audits/f4_history/causal_public
F=$D/falsifier_n2
S=$1
TH=${2:-16}
mkdir "$S"
CXX="clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra"
$CXX -o "$S/n2_portfolio" $D/cycle_n2/n2_portfolio.cpp
$CXX -o "$S/p3_indep" $F/p3_indep.cpp
echo "== 1. counterexamples F1..F4, unmodified N2 program"
"$S/n2_portfolio" list "$S/cx_n2.tsv" 4 $F/counterexample_n2.tsv
cut -f2,5-9 "$S/cx_n2.tsv"
echo "== 2. the same four, independent program (own optimum; P3a/P3b under three readings of the second slot)"
"$S/p3_indep" run "$S/cx_indep.tsv" 4 $F/counterexample_n2.tsv 012 1 1
cut -f2-5,8 "$S/cx_indep.tsv"
echo "== 3. rule-defined family 2.3 at price 4.5, reliability .99, erasure 0: every member, unmodified N2 program"
python3 -B -I $F/balanced_grid.py "$S/n2_portfolio" $F/gen_balanced_family.py "$S/family" "$S/family_summary.tsv" 0 0 "$TH" "2.3,4.5,0.99,0.0"
echo "== 4. independent replication of one stored set (R); gen_families.py rewrites the list"
python3 -B -I $D/cycle_n2/gen_families.py R 1 "$S/R_s1.tsv"
"$S/p3_indep" run "$S/R_indep.tsv" "$TH" "$S/R_s1.tsv" 012 1 1
R=$D/cycle_n2/run1/R.tsv
[ -f "$R" ] || R=$R.gz
python3 -B -I $F/compare_indep.py "$S/R_indep.tsv" "$R" R
echo "== 5. RESULTS.md tables recomputed from the stored rows"
python3 -B -I $F/check_tables.py $D/cycle_n2 $D/cycle_n1 $D/falsifier_n1
