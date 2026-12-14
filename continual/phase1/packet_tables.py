"""Descriptive tables for the paper packet. Reads confirmatory result files; decides nothing."""
import glob, json, sys, numpy as np
base = sys.argv[1]
T = 10
def ms(x):
    x = np.array(x, float); return f"{x.mean():.2f} ({x.std(ddof=1)/np.sqrt(len(x)):.2f})"
def rng(x): return f"{min(x):.2f} to {max(x):.2f}"
B = {}
for p in glob.glob(base + "/trackB_confirmatory/*.json"):
    r = json.load(open(p)); B[(r["encoder"], r["method"], r["quant"], r["budget_bytes"], round(r["audit_share"], 2), r["audit_store"], r["seed"])] = r
A = {}
for p in glob.glob(base + "/confirmatory/*.json"):
    r = json.load(open(p)); A[(r["method"], r["budget_bytes"], r["audit_per_task"], r["seed"])] = r
S = range(100, 120)
print("## Track B arms (mean (SE) over 20 seeds; FAA on test file)\n")
print("| Encoder | Budget | Arm | Audit items/task | Buffer items | FAA | F1 | Mean final floor, all tasks | Min final floor | Old-task test acc | Old-task audit acc |")
print("|---|---|---|---|---|---|---|---|---|---|---|")
arms = [("B0 class means, no audit", "ncm", "int4", 0.0, "code"), ("class means + code audit", "ncm", "int4", 0.25, "code"),
        ("B1 float32 replay, no audit", "er_ace", "fp32", 0.0, "code"), ("B2 4-bit replay, no audit", "er_ace", "int4", 0.0, "code"),
        ("B3 4-bit replay + 4-bit audit (candidate)", "er_ace", "int4", 0.25, "code"), ("B4 4-bit replay + float32 audit", "er_ace", "int4", 0.25, "fp32")]
for enc in ("imagenet", "task1"):
    for bud in (1536500, 6146000):
        for name, m, q, sh, st in arms:
            rs = [B[(enc, m, q, bud, sh, st, s)] for s in S]
            fl = rs[0]["floors"] is not None
            old = [100 * np.mean(r["acc_test"][T - 1][:T - 1]) for r in rs]
            print(f"| {enc} | {bud:,} | {name} | {rs[0]['audit_per_task']} | {rs[0]['buffer_items']} | {ms([r['faa_test'] for r in rs])} | "
                  + (f"{ms([r['floors']['F1'] for r in rs])} | {ms([r['floors']['mean_final_floor_all_tasks'] for r in rs])} | {ms([r['floors']['min_final_floor'] for r in rs])}" if fl else " | | ")
                  + f" | {ms(old)} | " + (ms([100 * np.mean(r['floors']['audit_acc'][T - 1][:T - 1]) for r in rs]) if fl else "") + " |")
print("\n## Track B paired differences (per-seed, mean (SE), range, seeds with the claimed sign)\n")
print("| Encoder | Budget | Lever F1(B3)-F1(B4) | Price FAA(B2)-FAA(B3) | Replay FAA(B3)-FAA(class means+audit) |")
print("|---|---|---|---|---|")
for enc in ("imagenet", "task1"):
    for bud in (1536500, 6146000):
        g = lambda m, q, sh, st, k: np.array([(B[(enc, m, q, bud, sh, st, s)]["floors"]["F1"] if k == "F1" else B[(enc, m, q, bud, sh, st, s)]["faa_test"]) for s in S])
        lev = g("er_ace", "int4", .25, "code", "F1") - g("er_ace", "int4", .25, "fp32", "F1")
        pr = g("er_ace", "int4", 0., "code", "faa") - g("er_ace", "int4", .25, "code", "faa")
        rp = g("er_ace", "int4", .25, "code", "faa") - g("ncm", "int4", .25, "code", "faa")
        print(f"| {enc} | {bud:,} | {ms(lev)}, {rng(lev)}, {int((lev>0).sum())}/20 | {ms(pr)}, {rng(pr)} | {ms(rp)}, {rng(rp)}, {int((rp>0).sum())}/20 |")
print("\n## Track A (from scratch)\n")
print("| Method | Seeds | Budget | Audit/task | Buffer | FAA | F1 | Min final floor | Old-task test acc | Old-task audit acc | Runs with a final old-task floor above test acc | ...above pool-remainder acc |")
print("|---|---|---|---|---|---|---|---|---|---|---|---|")
for m in ("er_ace", "derpp"):
    for bud, a in ((6146000, 50), (15365000, 125)):
        for aa in (0, a):
            rs = [A[k] for k in sorted(A) if k[0] == m and k[1] == bud and k[2] == aa]
            if not rs: continue
            fl = aa > 0
            old = [100 * np.mean(r["acc_cil"][T - 1][:T - 1]) for r in rs]
            v = sum(bool(np.any(np.array(r["floors"]["floors"][T-1][:T-1]) > np.array(r["acc_cil"][T-1][:T-1]))) for r in rs) if fl else ""
            vr = sum(r["floors"]["final_violations_vs_reference"] > 0 for r in rs) if fl else ""
            print(f"| {m} | {len(rs)} ({min(r['seed'] for r in rs)}-{max(r['seed'] for r in rs)}) | {bud:,} | {aa} | {rs[0]['buffer_examples']} | {ms([r['faa_cil'] for r in rs])} | "
                  + (f"{ms([r['floors']['F1'] for r in rs])} | {ms([r['floors']['min_final_floor'] for r in rs])}" if fl else " | ")
                  + f" | {ms(old)} | " + (ms([100*np.mean(r['floors']['audit_acc'][T-1][:T-1]) for r in rs]) if fl else "") + f" | {v} | {vr} |")
print("\nTrack A paired (ER-ACE, 20 seeds): ")
for bud, a in ((6146000, 50), (15365000, 125)):
    pr = np.array([A[("er_ace", bud, 0, s)]["faa_cil"] - A[("er_ace", bud, a, s)]["faa_cil"] for s in S])
    f1 = [A[("er_ace", bud, a, s)]["floors"]["F1"] for s in S]
    print(f"- {bud:,}: price {ms(pr)}, range {rng(pr)}; F1 range {rng(f1)}; seeds with F1 above threshold {sum(x >= (18 if a==50 else 30) for x in f1)}/20")
print("\n## Track B validity detail (B3): runs with a final old-task floor above pool-remainder accuracy (only where remainder exists)\n")
for enc in ("imagenet", "task1"):
    for bud in (1536500, 6146000):
        rs = [B[(enc, "er_ace", "int4", bud, .25, "code", s)] for s in S]
        gap = [np.min(np.array(r["acc_test"][T-1][:T-1]) - np.array(r["floors"]["floors"][T-1][:T-1])) * 100 for r in rs]
        print(f"- {enc} {bud:,}: a={rs[0]['audit_per_task']}, remainder {500-rs[0]['audit_per_task']}/task; runs violating vs remainder: {sum(r['floors']['final_violations_vs_reference']>0 for r in rs)}/20; smallest (test acc - floor) over old tasks and runs: {min(gap):.2f} points")
for bud, a in ((6146000, 50), (15365000, 125)):
    rs = [A[("er_ace", bud, a, s)] for s in S]
    gap = [np.min(np.array(r["acc_cil"][T-1][:T-1]) - np.array(r["floors"]["floors"][T-1][:T-1])) * 100 for r in rs]
    print(f"- track A {bud:,}: smallest (test acc - floor): {min(gap):.2f} points; any of the 55 floors above remainder acc, total count over runs: {sum(r['floors']['any_violation_vs_reference'] for r in rs)} of {55*20}")
