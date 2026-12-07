#!/usr/bin/env bash
set -euo pipefail
d="$(cd "$(dirname "$0")" && pwd)"
out="$(mktemp -d)"
echo "Public output: $out"
"${CXX:-c++}" -O3 -std=c++17 -Wall -Wextra -Werror "$d/composition_pilot.cpp" -o "$out/composition_pilot"
for f in 0 1 2; do "$out/composition_pilot" "$out" "$f"; done
python3 "$d/composition_replay.py" "$out" "$out/summary.json"
