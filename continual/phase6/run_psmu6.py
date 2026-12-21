"""Phase 6 PSMU arms, driving the authors' own trainers (commit 1aa3f5a, not copied here).

P1  Their IntervalTrainer without a buffer, on raw float features. The certificate is made a
    population bound at no storage cost exactly as in Phase 5 (../phase5/run_psmu5.py): each box
    is fit on 400 training images; right after the search every saved box is scored on the task's
    held-out images and only counts are kept; the box their projection ends on during the next
    task, which never looks at those images, picks the count. Clopper-Pearson at 0.05/9. A task
    whose certifying box does not contain the final weights gets floor 0.
P2  Their BufferTrainer in the class-incremental loop of notebooks/cifar_buffer.ipynb, at our
    byte budget, with inputs reduced to 4-bit codes and our write-only audit (same images as U,
    0.05/55). Decisions their script takes on test accuracy are taken on the decide split.
    `policy` says how the buffer is spent. Their loop hands out k fresh images per old task per
    call and stops for good once any task's share is used up, which on 10 tasks can happen at
    task 2. So the tuning grid also holds two policies meant to help PSMU:
      released  k = S // 7, up to 7 calls per task
      spread    k = S // 9, one call per task, so the buffer lasts to the last task
      reuse     every call gets the whole buffer again, up to 3 calls per task. Our audit, not
                the box, certifies P2, so fitting a box twice on one image costs no validity.

Settings: their CIFAR configs, with checkpoint 2 for P1 too (their notebook and the paper's
Table II; configs/IntervalTrainer.py inherits 20 from MNIST), and with the few values in the grid of tune6.py overridable. Untuned
runs use RELEASED; dev and confirmatory runs read psmu_config.json.

    python run_psmu6.py --repo <PSMU clone> --arm P1 --seed 80 --out <dir>
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import time

import numpy as np

os.environ.setdefault("TQDM_DISABLE", "1")  # their progress bars would fill the logs
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common6 as C  # noqa: E402
from run_psmu5 import box_copy, outside, quiet, worst_case_correct  # noqa: E402

RELEASED = {"P1": {"inc": 0.2, "lr": 0.02, "epochs": 5},
            "P2": {"inc": 0.2, "lr": 0.02, "epochs": 5, "target": 0.65, "carve": 1, "policy": "released"}}


def dataset(x, y):
    import torch

    return torch.utils.data.TensorDataset(torch.from_numpy(x), torch.from_numpy(y))


def regulariser(cfg, X):
    """Theirs, with the de-bias box over the training features of all tasks, as in their notebook."""
    import torch
    from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser

    dom = [torch.from_numpy(X.min(0)), torch.from_numpy(X.max(0))]
    return MultiRegulariser([UnbiasRegulariser(lmbd=cfg["unbias_lambda"], unbias_domain=dom),
                             L2Regulariser(lmbd=cfg["l2_lambda"])])


def trainer_args(cfg):
    return {k: cfg[k] for k in ("projection_strategy", "n_certificate_samples", "n_iters", "primal_learning_rate",
                                "dual_learning_rate", "penalty_coefficient", "checkpoint")}


def run_p1(d, hp, model, torch):
    from configs import CIFAR_IT_CONFIG as cfg
    from src.trainer import IntervalTrainer

    cfg = {**cfg, "checkpoint": 2}
    ids, X, y = d["ids"], d["X"], d["y"]
    reg = regulariser(cfg, X[np.concatenate(ids["train"])])
    tr = IntervalTrainer(model=model, domain_map_fn=None, seed=d["seed"], paradigm="CIL",
                         min_acc_limit=cfg["min_acc_limit"], min_acc_increment=hp["inc"], **trainer_args(cfg))
    ref = [dataset(*r) for r in C.reference(d)[1]]
    pending, cert, acc = None, {}, []
    for t in range(C.T):
        it, de = ids["train"][t], ids["decide"][t]
        quiet(tr.train, dataset(X[it], y[it]), dataset(X[de], y[de]), epochs=hp["epochs"],
              batch_size=cfg["batch_size"], lr=hp["lr"], weight_decay=cfg["weight_decay"], regulariser=reg,
              context_id=None)
        if pending is not None:
            counts, boxes, n, insample = pending
            sel = int(tr._last_projection)
            cert[t - 1] = {"selected_box": sel, "n_boxes": len(counts), "correct": counts[sel], "n": n,
                           "insample_cert": float(insample[sel]), "box": boxes[sel]}
        acc.append([float(r[1]) for r in quiet(tr.test, ref, context_list=[None] * C.T)])
        if t < C.T - 1:
            f, h = ids["fit"][t], ids["heldout"][t]
            quiet(tr.compute_rashomon_set, dataset(X[f], y[f]), context_id=None)
            xh, yh = torch.from_numpy(X[h]), torch.from_numpy(y[h])
            pending = ([int(worst_case_correct(bm, xh, yh).sum()) for bm in tr.bounds],
                       [box_copy(bm) for bm in tr.bounds], len(h), list(tr.certificates))
    fl = []
    for j in range(C.T - 1):
        c = cert[j]
        c["max_param_outside_box"] = outside(tr.model, c.pop("box"))
        c["floor"] = C.cp_lower(c["correct"], c["n"], C.DELTA_PSMU) if c["max_param_outside_box"] <= 1e-6 else 0.0
        fl.append(c["floor"])
    return fl, acc, {"certificates": cert, "delta_each": C.DELTA_PSMU,
                     "bytes": {"box": C.BOX_BYTES, "stored_images": 0},
                     "released_style_cert_mean_old": 100 * float(np.mean([c["insample_cert"] for c in cert.values()]))}


def run_p2(d, hp, model, torch):
    from configs import CIFAR_BUFFER_CONFIG as cfg
    from src.buffer import MultiTaskBuffer
    from src.buffer.SingleTaskBuffer import SingleTaskBuffer
    from src.trainer.BufferTrainer import BufferTrainer

    ids, y = d["ids"], d["y"]
    lay = C.layout(C.BIG_BUDGET, min(len(h) for h in ids["heldout"]), extra_bytes=C.BOX_BYTES)
    A, S = lay["audit_per_task"], lay["slots"] // (C.T - 1)
    k, max_calls = {"released": (S // 7, 7), "spread": (S // (C.T - 1), 1), "reuse": (S, 3)}[hp["policy"]]
    _, dq = C.codec(d)
    X = dq(d["X"])
    buf = [ids["train_order"][t][C.FIT_SIZE:C.FIT_SIZE + S] for t in range(C.T - 1)]
    train = [np.setdiff1d(ids["train"][t], buf[t]) if hp["carve"] and t < C.T - 1 else ids["train"][t]
             for t in range(C.T)]
    reg = regulariser(cfg, X[np.concatenate(ids["train"])])
    bt = BufferTrainer(model, min_acc_limit=cfg["min_acc_limit"], min_acc_increment=0, paradigm="CIL", seed=d["seed"],
                       buffer=MultiTaskBuffer([]), domain_map_fn=None,
                       task_labels=[list(range(t * C.CPT, (t + 1) * C.CPT)) for t in range(C.T)], **trainer_args(cfg))
    ref = [dataset(dq(x), yy) for x, yy in C.reference(d)[1]]
    dec = [dataset(X[i], y[i]) for i in ids["decide"]]
    fit = dict(batch_size=cfg["batch_size"], epochs=hp["epochs"], lr=hp["lr"], weight_decay=cfg["weight_decay"],
               regulariser=reg, context_id=None)
    lower, calls, counts, acc, decide_acc, audits = [], [], [], [], [], {}

    def decide(i):
        return [float(r[1]) for r in quiet(bt.test, dec[: i + 1], context_list=[None] * (i + 1))]

    for i in range(C.T):
        ds = dataset(X[train[i]], y[train[i]])
        quiet(bt.train, ds, dec[i], **fit)
        ev, n_calls, j, prev = decide(i), 0, 0, None
        while j < max_calls and ev[i] < hp["target"] and i > 0:
            if hp["policy"] == "reuse":
                bt.buffer = MultiTaskBuffer([SingleTaskBuffer(dataset(X[buf[m]], y[buf[m]]), S, task_id=m)
                                             for m in range(i)])
            if bt.buffer.is_empty():
                break
            n_calls += 1
            bt.recall_dataset, (bX, bY) = bt.buffer.consume_merge()
            quiet(bt.compute_rashomon_set, torch.utils.data.TensorDataset(bX, bY), use_outer_bbox=False,
                  batch_size=len(bX), context_id=None)
            quiet(bt.train, ds, dec[i], early_stopping=True, val_freq=25, patience=5, **fit)
            ev = decide(i)
            diffs = [ev[m] - lower[m] for m in range(len(lower))]
            if ev[i] > hp["target"]:
                break
            if prev is not None and ev[i] - prev < cfg["loosening_thresh"]:
                m = diffs.index(min(diffs))
                lower[m] = max(lower[m] - cfg["loosening_step"], 0.001)
                bt.min_acc_limit = lower
            prev = ev[i]
            j += 1
        calls.append(n_calls)
        decide_acc.append(ev)
        lower.append(max(ev[i] - hp["inc"], 0.001))
        bt.min_acc_limit = lower
        audits[i] = C.audit_ids(ids, d["seed"], i, A)
        for m, aid in audits.items():
            bt.model.eval()
            with torch.no_grad():
                ok = bt.model(torch.from_numpy(X[aid])).argmax(1).numpy() == y[aid]
            counts.append({"after_task": i, "task": m, "correct": int(ok.sum())})
        acc.append([float(r[1]) for r in quiet(bt.test, ref, context_list=[None] * C.T)])
        if i < C.T - 1:
            f = ids["fit"][i]
            quiet(bt.compute_rashomon_set, dataset(X[f], y[f]), context_id=None)
            bt.add_to_buffer(dataset(X[buf[i]], y[buf[i]]), task_id=i, k=k)
    fl = [C.cp_lower(r["correct"], A, C.DELTA_OURS) for r in counts if r["after_task"] == C.T - 1][:-1]
    return fl, acc, {"layout": lay, "audit_per_task": A, "buffer_per_task": S, "buffer_k": k, "buffer_calls": calls,
                     "counts": counts, "decide_acc": decide_acc, "delta_each": C.DELTA_OURS}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", required=True)
    ap.add_argument("--arm", choices=["P1", "P2"], required=True)
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--hp", help="json settings; tuning seeds only")
    ap.add_argument("--data-root", default=os.path.join(C.HERE, "..", "data"))
    ap.add_argument("--out", required=True)
    ap.add_argument("--threads", type=int, default=2)
    a = ap.parse_args()
    if (a.hp is not None) != (a.seed in C.TUNE_SEEDS):
        raise SystemExit("--hp goes with tuning seeds, and only with them")
    hp = {**RELEASED[a.arm], **(json.loads(a.hp) if a.hp else json.load(open(C.PSMU_CONFIG))[a.arm])}
    name = f"{a.arm}_s{a.seed}" + ("_" + "_".join(f"{k}{hp[k]}" for k in sorted(hp)) if a.hp else "")
    path = os.path.join(a.out, name + ".json")
    if os.path.exists(path):
        print("exists", path)
        return
    import torch

    C.C5.set_threads(a.threads)
    C.C5.add_repo(a.repo)
    from src.models import get_fully_connected_model
    from src.utils.general import set_seed

    t0 = time.time()
    d = C.load(a.data_root, a.seed)
    set_seed(a.seed)
    model = get_fully_connected_model(input_dim=C.DIM, seed=a.seed, device="cpu", output_dim=C.NC)
    fl, acc, res = (run_p1 if a.arm == "P1" else run_p2)(d, hp, model, torch)
    res.update({"arm": a.arm, "hp": hp})
    C.write_json(path, C.finish(res, d, fl, acc, a.repo, t0))
    print(name, f"F1 {res['F1']:.2f} old acc {res['final_old_acc']:.2f}", round(res["wall_seconds"]), "s", flush=True)


if __name__ == "__main__":
    main()
