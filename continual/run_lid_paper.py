"""Reproduction check of the `lid` baseline in the paper's own Split-MNIST setting
(results/round4/DECLARATION_ADDENDUM_1.md, section D). One JSON per configuration and seed.

Run a configuration (from the repo root):
  python continual/run_lid_paper.py --out continual/results/round4/lid_reproduction/search \
      --layout pool --min-acc 0.65 --iter-rule literal --seeds 0 1 2 3 4

Print the table of a folder against the paper's numbers:
  python continual/run_lid_paper.py --summarize continual/results/round4/lid_reproduction/search

Seeds here are reproduction seeds. They pick the digit allocation and the training randomness
of this check and are unrelated to the benchmark's dev and held-out seeds. Seeds of 100 and
above are refused all the same.
"""
from __future__ import annotations

import argparse
import glob
import hashlib
import json
import os
import platform
import sys
import traceback

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import data  # noqa: E402
import lid_paper  # noqa: E402

MAX_SEED = 99
# The paper's Fig. 3, class-incremental panel, read from the figure's vector file
# (results/round4/lid_reproduction/paper_fig3/). After tasks 1 to 5, averaged over tasks seen.
PAPER = {
    0: {"acc": [0.991, 0.674, 0.463, 0.346, 0.277], "cert": [0.878, 0.595, 0.410, 0.308, 0.248]},  # no buffer
    1000: {"acc": [0.996, 0.843, 0.718, 0.566, 0.455], "cert": [0.844, 0.714, 0.579, 0.448, 0.380]},  # small buffer
}
TOLERANCE = 0.05


def code_sha256() -> str:
    """Hash of the code a result depends on, recorded in every result file."""
    h = hashlib.sha256()
    for name in ("lid.py", "lid_paper.py", "run_lid_paper.py"):
        h.update(name.encode())
        h.update(open(os.path.join(HERE, name), "rb").read())
    return h.hexdigest()


def scrub(text: str) -> str:
    """Remove machine-local paths from text that is written to a committed file."""
    return text.replace(os.path.dirname(HERE), "<repo>").replace(os.path.expanduser("~"), "<home>")


def config_name(c: dict) -> str:
    parts = [c["layout"], f"acc{int(round(100 * c['min_acc']))}", c["iter_rule"], c["select"], c["opt"]]
    if c.get("head", "all") != "all":
        parts.append(f"head-{c['head']}")
    if c.get("size_scale", 1.0) != 1.0:
        parts.append(f"size{c['size_scale']:g}")
    if c.get("on_miss", "skip") != "skip":
        parts.append(f"miss-{c['on_miss']}")
    if c.get("cert_report", "current") != "current":
        parts.append(f"cert-{c['cert_report']}")
    if c["debias"] != 0.01:
        parts.append(f"debias{c['debias']:g}")
    if c["l2"] != 0.01:
        parts.append(f"l2{c['l2']:g}")
    return "_".join(parts)


def to_cfg(c: dict) -> dict:
    cfg = dict(layout=c["layout"], min_acc=c["min_acc"], select=c["select"], opt=c["opt"], debias=c["debias"], l2=c["l2"],
               buffer=c["buffer"], head=c.get("head", "all"), size_scale=c.get("size_scale", 1.0),
               on_miss=c.get("on_miss", "skip"), cert_report=c.get("cert_report", "current"))
    # "literal": the paper's 200 iterations. "until_active": lid.py's rule, 200 iterations
    # after a constraint first becomes active, capped at 5000.
    cfg["max_iters"] = 200 if c["iter_rule"] == "literal" else 5000
    return cfg


def score(curves: dict, buffer: int) -> float:
    """Largest absolute difference from the paper over the 10 numbers of one algorithm."""
    return max(abs(o - p) for key in ("acc", "cert") for o, p in zip(curves[key], PAPER[buffer][key]))


def summarize(folder: str):
    groups = {}
    for f in sorted(glob.glob(os.path.join(folder, "*", "b*", "s*.json"))):
        r = json.load(open(f))
        groups.setdefault((r["name"], r["buffer"]), []).append(r)
    rows = []
    for (name, buffer), recs in sorted(groups.items()):
        ok = [r for r in recs if "error" not in r]
        if not ok:
            rows.append((name, buffer, len(recs), None))
            continue
        curves = {"acc": np.mean([r["acc_curve"] for r in ok], axis=0).tolist(),
                  "cert": np.mean([r["cert_curve"] for r in ok], axis=0).tolist()}
        rows.append((name, buffer, len(ok), {"curves": curves, "score": score(curves, buffer),
                                             "wall": float(np.mean([r["wall_seconds"] for r in ok])),
                                             "failed": len(recs) - len(ok),
                                             "seeds": sorted(r["seed"] for r in ok)}))
    print("| Configuration | Buffer | Runs | Accuracy after tasks 1 to 5 | Certificate after tasks 1 to 5 | Largest difference from the paper | Wall s per run |")
    print("|---|---|---|---|---|---|---|")
    for buffer in sorted(PAPER):
        p = PAPER[buffer]
        print(f"| the paper | {buffer} | | {' '.join(f'{v:.3f}' for v in p['acc'])} | {' '.join(f'{v:.3f}' for v in p['cert'])} | | |")
    for name, buffer, n, s in rows:
        if s is None:
            print(f"| {name} | {buffer} | 0 of {n} | all runs failed | | | |")
            continue
        c = s["curves"]
        print(f"| {name} | {buffer} | {n} | {' '.join(f'{v:.3f}' for v in c['acc'])} | {' '.join(f'{v:.3f}' for v in c['cert'])} | "
              f"{s['score']:.3f} | {s['wall']:.0f} |")
    return rows


def verdict(folder: str):
    """The confirmation tables and the verdict of DECLARATION_ADDENDUM_1.md, section D.4:
    an algorithm is reproduced if all 10 of its means are within TOLERANCE of the paper's."""
    groups = {}
    for f in sorted(glob.glob(os.path.join(folder, "*", "b*", "s*.json"))):
        r = json.load(open(f))
        groups.setdefault(r["buffer"], {}).setdefault(r["name"], []).append(r)
    out = {}
    for buffer, label in ((0, "Algorithm 1 (no buffer)"), (1000, "Algorithm 2 (buffer of 1000 samples)")):
        names = groups.get(buffer, {})
        if len(names) != 1:
            print(f"\n{label}: expected the runs of exactly one configuration, found {len(names)}.")
            out[buffer] = None
            continue
        (name, recs), = names.items()
        ok = [r for r in recs if "error" not in r]
        print(f"\n{label}: `{name}`, {len(ok)} runs, seeds {min(r['seed'] for r in ok)} to {max(r['seed'] for r in ok)}"
              f"{'' if len(ok) == len(recs) else f', {len(recs) - len(ok)} failed'}. "
              f"Mean wall time {np.mean([r['wall_seconds'] for r in ok]):.0f} s per run.\n")
        print("| After task | Quantity | Ours (mean) | Paper | Difference | Within 0.05 | Ours, standard deviation over runs |")
        print("|---|---|---|---|---|---|---|")
        worst, all_in = 0.0, True
        for key, word in (("acc", "accuracy"), ("cert", "certificate")):
            arr = np.array([r[f"{key}_curve"] for r in ok])
            for t in range(arr.shape[1]):
                ours, paper = float(arr[:, t].mean()), PAPER[buffer][key][t]
                d = ours - paper
                inside = abs(d) <= TOLERANCE
                worst, all_in = max(worst, abs(d)), all_in and inside
                print(f"| {t + 1} | {word} | {ours:.3f} | {paper:.3f} | {d:+.3f} | {'yes' if inside else 'no'} | {arr[:, t].std(ddof=1):.3f} |")
        out[buffer] = all_in
        print(f"\nLargest absolute difference: {worst:.3f}. {label}: {'reproduced' if all_in else 'NOT reproduced'}.")
    if None not in out.values():
        print(f"\nBaseline (b): {'reproduced' if all(out.values()) else 'NOT reproduced'} (it needs both).")
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--summarize", default=None, help="print the table of a result folder and exit")
    ap.add_argument("--verdict", default=None, help="print the confirmation tables and the verdict for a result folder and exit")
    ap.add_argument("--out", default=os.path.join(HERE, "results", "round4", "lid_reproduction", "search"))
    ap.add_argument("--layout", choices=sorted(lid_paper.LAYOUTS), default="pool")
    ap.add_argument("--min-acc", type=float, default=0.65)
    ap.add_argument("--iter-rule", choices=["literal", "until_active"], default="literal")
    ap.add_argument("--select", choices=["largest_valid", "last"], default="largest_valid")
    ap.add_argument("--opt", choices=["adam", "sgd"], default="adam")
    ap.add_argument("--head", choices=["all", "seen"], default="all", help="outputs that take part: all 10, or classes seen so far")
    ap.add_argument("--size-scale", type=float, default=1.0, help="size objective = this times the mean width (1: lid.py)")
    ap.add_argument("--on-miss", choices=["skip", "search"], default="skip",
                    help="a task the weights already miss: no box (lid.py), or search anyway")
    ap.add_argument("--cert-report", choices=["current", "own"], default="current",
                    help="count a task's certificate over the current box, or over the task's own box")
    ap.add_argument("--debias", type=float, default=0.01)
    ap.add_argument("--l2", type=float, default=0.01)
    ap.add_argument("--buffer", type=int, choices=[0, 1000], default=0)
    ap.add_argument("--seeds", nargs="+", type=int, required=False, default=[])
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--threads", type=int, default=1)
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()

    if args.summarize:
        summarize(args.summarize)
        return
    if args.verdict:
        verdict(args.verdict)
        return
    if not args.seeds or any(s < 0 or s > MAX_SEED for s in args.seeds):
        sys.exit("run_lid_paper.py runs reproduction seeds 0 to 99 only.")

    c = dict(layout=args.layout, min_acc=args.min_acc, iter_rule=args.iter_rule, select=args.select, opt=args.opt,
             debias=args.debias, l2=args.l2, buffer=args.buffer, head=args.head, size_scale=args.size_scale,
             on_miss=args.on_miss, cert_report=args.cert_report)
    name = config_name(c)
    out_dir = os.path.join(args.out, name, f"b{args.buffer}")
    os.makedirs(out_dir, exist_ok=True)
    torch.set_num_threads(args.threads)
    mnist = data.load_mnist(args.data_root)
    sha = code_sha256()

    for seed in args.seeds:
        path = os.path.join(out_dir, f"s{seed}.json")
        if args.skip_existing and os.path.exists(path):
            continue
        try:
            res = lid_paper.run_setting(mnist, to_cfg(c), seed)
        except Exception:  # keep going; nothing is hidden
            res = {"error": scrub(traceback.format_exc())}
        rec = {"name": name, "buffer": args.buffer, "seed": seed, "config": c, "code_sha256": sha, "torch": torch.__version__,
               "python": platform.python_version(), "machine": platform.machine(), **res}
        with open(path, "w") as f:
            json.dump(rec, f, indent=1)
        if "error" in res:
            print(f"{name:44s} b={args.buffer:<5d} seed={seed}  ERROR", flush=True)
        else:
            print(f"{name:44s} b={args.buffer:<5d} seed={seed}  acc={' '.join(f'{v:.3f}' for v in res['acc_curve'])}  "
                  f"cert={' '.join(f'{v:.3f}' for v in res['cert_curve'])}  wall={res['wall_seconds']:.0f}s", flush=True)


if __name__ == "__main__":
    main()
