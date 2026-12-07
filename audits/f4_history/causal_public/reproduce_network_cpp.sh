#!/usr/bin/env bash
set -euo pipefail
src=$(cd "$(dirname "$0")" && pwd)
out=$(mktemp -d)
mkdir "$out/run"
compiler="${CXX:-c++}"
for f in network_pilot network_bound_replay network_exact network_exact_replay network_expected_tree; do
  "$compiler" -O3 -std=c++17 -Wall -Wextra -Werror "$src/$f.cpp" -o "$out/$f"
done
for f in 0 1 2; do "$out/network_pilot" "$out/run" "$f"; done
python3 -B "$src/network_replay.py" "$out/run" "$out/summary.json"
"$out/network_bound_replay" "$out/run" > "$out/bound_replay.json"
for f in 0 1; do
  "$out/network_exact" "$out/exact_$f.tsv" "$f" 64
  "$out/network_exact_replay" "$f" "$out/exact_$f.tsv" > "$out/exact_replay_$f.json"
  "$out/network_expected_tree" "$f" "$out/expected_tree_$f.tsv"
done
python3 -B "$src/network_expected_replay.py" "$out" "$out/expected_replay.json"
printf '%s\n' "$out"
