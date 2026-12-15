"""Descriptive tables for the Phase 2 packet section. Computed after scoring; decides nothing."""
import glob, json, os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, ".."))
from gate import clopper_pearson_lb as cp  # noqa: E402
T, S = 10, range(300, 320)
R = {}
for p in glob.glob(os.path.join(HERE, "..", "results", "phase2", "trackB_confirmatory", "*.json")):
    r = json.load(open(p))
    R[(r["dataset"], r["encoder"], r["method"], r["quant"], r["budget_bytes"], round(r["audit_share"], 2), r["audit_store"], r["seed"])] = r
ms = lambda x: f"{np.mean(x):.2f} ({np.std(x, ddof=1) / np.sqrt(len(x)):.2f})"  # noqa: E731
cells = [("T", "tiny", "places365"), ("T-control", "tiny", "task1"), ("C-P", "c100", "places365"), ("reported only", "tiny", "imagenet")]
g = lambda d, e, m, q, b, sh, st: [R[(d, e, m, q, b, sh, st, s)] for s in S]  # noqa: E731
print("### Arms (mean (SE), seeds 300 to 319)\n")
print("| Claim | Dataset / encoder | Budget | Arm | Audit/task | FAA | F1 | Old-task test acc | Old-task audit acc |")
print("|---|---|---|---|---|---|---|---|---|")
arms = [("B0 class means", "ncm", "int4", 0., "code"), ("class means + audit", "ncm", "int4", .25, "code"), ("B1 float32 replay", "er_ace", "fp32", 0., "code"),
        ("B2 4-bit replay", "er_ace", "int4", 0., "code"), ("B3 candidate", "er_ace", "int4", .25, "code"), ("B4 float32 audit", "er_ace", "int4", .25, "fp32")]
old = lambda r: 100 * np.mean(r["acc_test"][T - 1][:T - 1])  # noqa: E731
for c, d, e in cells:
    for b in (1536500, 6146000):
        for n, m, q, sh, st in arms:
            rs = g(d, e, m, q, b, sh, st); fl = rs[0]["floors"]
            print(f"| {c} | {d} / {e} | {b:,} | {n} | {rs[0]['audit_per_task']} | {ms([r['faa_test'] for r in rs])} | {ms([r['floors']['F1'] for r in rs]) if fl else ''} | {ms([old(r) for r in rs])} | "
                  + (ms([100 * np.mean(r['floors']['audit_acc'][T - 1][:T - 1]) for r in rs]) if fl else "") + " |")
print("\n### Lever against arithmetic, paired price, and how close the floors came to test accuracy (B3)\n")
print("| Claim | Budget | Lever (SE) | Lever predicted from per-task test accuracy | Price (SE) | Seeds lever > 0 | Runs with a final floor above test acc | Smallest (test acc - floor) | Runs with a final floor above pool-remainder acc |")
print("|---|---|---|---|---|---|---|---|---|")
for c, d, e in cells:
    for b in (1536500, 6146000):
        b3, b4, b2 = g(d, e, "er_ace", "int4", b, .25, "code"), g(d, e, "er_ace", "int4", b, .25, "fp32"), g(d, e, "er_ace", "int4", b, 0., "code")
        lev = [x["floors"]["F1"] - y["floors"]["F1"] for x, y in zip(b3, b4)]
        pr = [x["faa_test"] - y["faa_test"] for x, y in zip(b2, b3)]
        n3, n4 = b3[0]["audit_per_task"], b4[0]["audit_per_task"]
        pred = np.mean([100 * np.mean([cp(round(p * n3), n3, .05 / 55) - cp(round(p * n4), n4, .05 / 55) for p in r["acc_test"][T - 1][:T - 1]]) for r in b3])
        gap = [100 * np.min(np.array(r["acc_test"][T - 1][:T - 1]) - np.array(r["floors"]["floors"][T - 1][:T - 1])) for r in b3]
        rem = b3[0]["heldout_per_task"] - n3
        vr = f"{sum(r['floors']['final_violations_vs_reference'] > 0 for r in b3)}/20 ({rem} images)" if rem > 0 else "no remainder"
        print(f"| {c} | {b:,} | {ms(lev)} | {pred:+.2f} | {ms(pr)} | {sum(x > 0 for x in lev)}/20 | {sum(x < 0 for x in gap)}/20 | {min(gap):.2f} | {vr} |")
