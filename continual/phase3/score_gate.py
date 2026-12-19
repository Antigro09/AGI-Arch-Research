"""Score gate G-R (PREREG_PHASE3_DRAFT.md, section 5) from the authors' result files.

Pass: 3-seed mean final average accuracy within 2.0 points of 73.49 (their Table 9, CIFAR-100,
10 tasks, class-incremental, DINO ViT), and len(full_dataset) == 50,000 in every seed.
Also prints fact F's quantity (old-task training bytes read by the final bound computation) and
CoP2L's final per-task floors at delta 0.01 (published) and 0.05 (recomputed with their function).

Usage: python score_gate.py RESULT_DIR [CODE_DIR]
"""
from __future__ import annotations

import json
import pathlib
import statistics as st
import sys

PUBLISHED_FAA = 73.49
TOL = 2.0
SEEDS = (40, 41, 42)
BYTES_PER_IMAGE = 3072 + 1
T = 10


def load(out: pathlib.Path, s: int) -> dict | None:
    f = out / f"cop2l_dino_vit_{s}.json"
    return json.loads(f.read_text()) if f.exists() else None


def final_accs(d: dict) -> list[float]:
    last = d[f"task_{T-1}"]
    return [100 * last[f"Top1_Acc_Exp/eval_phase/test_stream/Task000/Exp{n:03d}"] for n in range(T)]


def main() -> None:
    out = pathlib.Path(sys.argv[1])
    code = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else pathlib.Path(".local-cop2l/code")
    kl = None
    if (code / "bound" / "bound_kl.py").exists():
        sys.path.insert(0, str(code))
        from bound.bound_kl import kl_bound_for_update as kl  # their function, unchanged

    rows, faas, ok_len = [], [], True
    for s in SEEDS:
        d = load(out, s)
        if d is None:
            rows.append(f"| {s} | missing | | | | | |")
            ok_len = False
            continue
        accs = final_accs(d)
        faa = st.mean(accs)
        faas.append(faa)
        p1 = d["bound"][f"task_{T-1}_p1"]
        ok_len &= p1["full_dataset_len"] == 50000
        old_bytes = p1["old_task_indices_read"] * BYTES_PER_IMAGE
        b01 = [d["bound"][f"task_{T-1}_bound"][str(j)] for j in range(T)]
        f01 = st.mean(100 * (1 - b) for b in b01[:-1])
        f05 = float("nan")
        if kl is not None:
            b05 = [
                kl(p1["first_compression_size"][j], p1["second_compression_size"][j], p1["dataset_size"][j],
                   p1["complement_error"][j], T - 1, p1["c_star_list"], p1["k"], 0.05)
                for j in range(T)
            ]
            f05 = st.mean(100 * (1 - b) for b in b05[:-1])
        mins = d["time"]["total_time"] / 60
        rows.append(
            f"| {s} | {faa:.2f} | {st.mean(accs[:-1]):.2f} | {f01:.2f} | {f05:.2f} | "
            f"{p1['full_dataset_len']} | {old_bytes:,} | {mins:.0f} |"
        )

    print("# Phase 3 gate G-R: CoP2L reproduction\n")
    print("| Seed | FAA | Old-task acc | CoP2L F1 (delta 0.01) | CoP2L F1 (delta 0.05) | len(full_dataset) | Old-task bytes read by final bound | Minutes |")
    print("|---|---|---|---|---|---|---|---|")
    print("\n".join(rows))
    if len(faas) == len(SEEDS):
        m = st.mean(faas)
        verdict = abs(m - PUBLISHED_FAA) <= TOL and ok_len
        print(f"\nMean FAA {m:.2f} vs published {PUBLISHED_FAA} (tolerance {TOL}); "
              f"len(full_dataset) == 50000 in every seed: {ok_len}.")
        print(f"\n**Gate G-R: {'PASS' if verdict else 'FAIL'}**")
    else:
        print("\n**Gate G-R: INCOMPLETE** (a seed is missing)")


if __name__ == "__main__":
    main()
