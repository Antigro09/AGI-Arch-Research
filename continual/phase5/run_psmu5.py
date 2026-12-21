"""Phase 5 PSMU arms, driving the authors' own trainers (commit 1aa3f5a, not copied here).

P1  PSMU without a buffer, its certificate made a population bound at no storage cost.
    Their IntervalTrainer with their MNIST settings, unchanged, on their tasks and raw inputs.
    Two changes to what the released runner feeds it, both forced by validity:
      - the box of task t is fit on 400 TRAINING images of task t (their runner passes the test
        set, so its certificate is a worst case on the very images the box was fit on);
      - right after the box search, while task t's data is still at hand, every saved box is
        evaluated on all of task t's val images (never trained on, never used for the box): an
        image counts if every model in the box gets it right. Only the counts are kept.
    The box their projection settles on during the next task fixes which count is task t's
    certificate; that choice never looks at the val images. Later boxes are searched inside it
    and the model is projected into them, so the count bounds every later model's accuracy.
    Floor = Clopper-Pearson at 0.05/4 on that count. At the end the run checks that the final
    weights lie in every certifying box; a task whose check fails gets floor 0.
    Memory: one box, 2 x 4 bytes x 6,179 parameters = 49,432 bytes. No image is stored.
    Also recorded: their own in-sample certificate (worst case on the 400 fit images).

P2  PSMU's buffer variant at our byte budget, with our write-only audit.
    Their BufferTrainer with their MNIST buffer settings, in their class-incremental loop
    (scripts/mnist_buffer_run.py, CIL branch), with: inputs reduced to 1 bit (same codec as U),
    the buffer charged at 103 bytes per 1-bit image, per-task buffer S = slots // 4 carved from
    the task's training images (as their script carves it), k = S // 7 images per buffer call,
    at most 7 calls (their large-buffer setting). Every decision their script takes on TEST
    accuracy (retrain or not, the per-task lower bounds, early stopping) is taken here on the
    task's val images outside the audit. The box is fit on 400 training images, not on test.
    Certificate: the same write-only audit as U, on the same images, counted on the current
    model after every task, Clopper-Pearson at 0.05/15. The final box's worst case on those
    audit images is recorded too.

    cd <dir with ./data/MNIST>
    python run_psmu5.py --repo <PSMU clone> --arm P1 --seed 70 --out <dir>
"""
from __future__ import annotations

import argparse
import contextlib
import copy
import io
import os
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common5 as C  # noqa: E402


def tensors(d, ids, test=False, codec=False):
    import torch

    X = (d["Xt"] if test else d["X"])[ids]
    Y = (d["Yt"] if test else d["Y"])[ids]
    if codec:
        X = C.b1(X)
    return torch.utils.data.TensorDataset(C.to_float(X), torch.from_numpy(Y))


def worst_case_correct(bm, X, y):
    """Per image: does every model in box `bm` classify it correctly? (their bound_accuracy,
    verification/verify.py, without the mean)."""
    import torch

    from src.IntervalTensor import IntervalTensor  # noqa: F401  (their package layout)

    out = []
    with torch.no_grad():
        for i in range(0, len(X), 1024):
            xb, yb = X[i:i + 1024], y[i:i + 1024]
            lo, hi = bm.bound_forward(xb, xb)
            oh = torch.nn.functional.one_hot(yb, num_classes=lo.shape[1]).float()
            wc = oh * lo + (1 - oh) * hi
            out.append((wc.argmax(1) == yb).numpy())
    return np.concatenate(out)


def box_copy(bm):
    return ([p.detach().clone() for p in bm.param_l], [p.detach().clone() for p in bm.param_u])


def outside(model, box) -> float:
    worst = 0.0
    for p, lo, hi in zip(model.parameters(), box[0], box[1]):
        worst = max(worst, float((lo - p.detach()).clamp(min=0).max()), float((p.detach() - hi).clamp(min=0).max()))
    return worst


def quiet(fn, *args, **kw):
    with contextlib.redirect_stdout(io.StringIO()):
        return fn(*args, **kw)


def run_p1(a, d, torch):
    from configs import MNIST_IT_CONFIG as cfg
    from src.models import get_mnist_model
    from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser
    from src.trainer import IntervalTrainer
    from src.utils.general import set_seed

    T = C.T
    set_seed(a.seed)
    model = get_mnist_model(seed=a.seed, device="cpu")
    set_seed(a.seed)
    reg = MultiRegulariser([
        UnbiasRegulariser(lmbd=cfg["unbias_lambda"], unbias_domain=[torch.zeros(1, 1, 28, 28), torch.ones(1, 1, 28, 28)]),
        L2Regulariser(lmbd=cfg["l2_lambda"]),
    ])
    tr = IntervalTrainer(model=model, domain_map_fn=None, seed=a.seed, paradigm="CIL",
                         projection_strategy=cfg["projection_strategy"], n_certificate_samples=cfg["n_certificate_samples"],
                         min_acc_limit=cfg["min_acc_limit"], min_acc_increment=cfg["min_acc_increment"],
                         n_iters=cfg["n_iters"], primal_learning_rate=cfg["primal_learning_rate"],
                         dual_learning_rate=cfg["dual_learning_rate"], penalty_coefficient=cfg["penalty_coefficient"],
                         checkpoint=cfg["checkpoint"])
    test_sets = [tensors(d, d["test"][j], test=True) for j in range(T)]
    pending = None  # (task, per-box counts, per-box copies, n, in-sample certs)
    cert = {}
    acc = []
    status = "ok"
    for t in range(T):
        p = C.partition(d, t, 0 + 1)
        train_ds = tensors(d, d["train"][t])
        val_ds = tensors(d, d["val"][t])  # their runner's val split: logged by their trainer only
        if a.smoke:
            sub = p["train_order"][: max(64, int(a.smoke * len(d["train"][t])))]
            train_ds = tensors(d, sub)
        quiet(tr.train, train_ds, val_ds, epochs=1 if a.smoke else cfg["epochs"], batch_size=cfg["batch_size"],
              lr=cfg["lr"], weight_decay=cfg["weight_decay"], regulariser=reg, context_id=None)
        if pending is not None:
            j, counts, boxes, n, insample = pending
            sel = int(tr._last_projection)
            cert[j] = {"selected_box": sel, "n_boxes": len(counts), "correct": int(counts[sel]), "n": n,
                       "insample_cert": float(insample[sel]) if insample[sel] is not None else None,
                       "box": boxes[sel]}
            pending = None
        acc.append([float(r[1]) for r in quiet(tr.test, test_sets, context_list=[None] * T)])
        if t == 0 and acc[0][0] < 0.7:
            status = "initial accuracy below 0.7 (the authors' wrapper would discard this run; kept here)"
        if t < T - 1:
            fit = tensors(d, p["fit"])
            quiet(tr.compute_rashomon_set, fit, context_id=None)
            Xc = C.to_float(d["X"][p["cert"]])
            yc = torch.from_numpy(d["Y"][p["cert"]])
            counts = [int(worst_case_correct(bm, Xc, yc).sum()) for bm in tr.bounds]
            boxes = [box_copy(bm) for bm in tr.bounds]
            insample = list(tr.certificates)
            pending = (t, counts, boxes, len(p["cert"]), insample)
            del Xc, yc  # task t's val images are not kept past this point
    floors, contain = [], []
    for j in range(T - 1):
        c = cert[j]
        viol = outside(tr.model, c.pop("box"))
        contain.append(viol)
        c["max_param_outside_box"] = viol
        c["floor"] = C.cp_lower(c["correct"], c["n"], C.DELTA_PSMU) if viol <= 1e-6 else 0.0
        floors.append(c["floor"])
    return {"certificates": cert, "final_floors": floors + [None], "acc_matrix_test": acc, "status": status,
            "bytes": {"box": C.box_bytes(C.n_params(tr.model)), "stored_images": 0},
            "delta_each": C.DELTA_PSMU, "released_style_cert_mean_old": 100 * float(np.mean(
                [cert[j]["insample_cert"] for j in range(T - 1) if cert[j]["insample_cert"] is not None] or [0]))}


def run_p2(a, d, torch):
    from configs import MNIST_BUFFER_CONFIG as cfg
    from src.buffer import MultiTaskBuffer
    from src.models import get_mnist_model
    from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser
    from src.trainer.BufferTrainer import BufferTrainer

    T = C.T
    model = get_mnist_model(seed=a.seed, device="cpu")
    nP = C.n_params(model)
    lay = C.ours_layout(C.BIG_BUDGET, extra_bytes=C.box_bytes(nP))
    A = lay["audit_per_task"]
    S = lay["slots"] // (T - 1)
    K = max(1, S // 7)
    max_calls, target = 7, 0.65
    reg = MultiRegulariser([
        L2Regulariser(lmbd=cfg["l2_lambda"]),
        UnbiasRegulariser(lmbd=cfg["unbias_lambda"], unbias_domain=[torch.zeros(1, 1, 28, 28), torch.ones(1, 1, 28, 28)]),
    ])
    parts = [C.partition(d, t, A) for t in range(T)]
    train_ids, buf_ids = [], []
    for t in range(T):
        to = parts[t]["train_order"]
        if t < T - 1:
            buf_ids.append(to[C.FIT_SIZE:C.FIT_SIZE + S])
            train_ids.append(np.setdiff1d(d["train"][t], buf_ids[-1]))
        else:
            buf_ids.append(to[:0])
            train_ids.append(d["train"][t])
    if a.smoke:
        train_ids = [ids[: max(64, int(a.smoke * len(ids)))] for ids in train_ids]
    tl = [d["labels"][t] for t in range(T)]
    buffer = MultiTaskBuffer([])
    bt = BufferTrainer(model, checkpoint=cfg["checkpoint"], n_iters=cfg["n_iters"], min_acc_limit=cfg["initial_target_acc"],
                       min_acc_increment=0, primal_learning_rate=cfg["primal_learning_rate"],
                       dual_learning_rate=cfg["dual_learning_rate"], projection_strategy=cfg["projection_strategy"],
                       n_certificate_samples=cfg["n_certificate_samples"], penalty_coefficient=cfg["penalty_coefficient"],
                       paradigm="CIL", seed=a.seed, buffer=buffer, domain_map_fn=None, task_labels=tl)
    test_sets = [tensors(d, d["test"][j], test=True, codec=True) for j in range(T)]
    es_sets = [tensors(d, parts[j]["verif"], codec=True) for j in range(T)]  # decisions use val outside the audit
    audits = {}
    count_rec, lower_bounds, calls, acc, es_acc = [], [], [], [], []
    epochs = 1 if a.smoke else cfg["epochs"]
    for i in range(T):
        tr_ds = tensors(d, train_ids[i], codec=True)
        quiet(bt.train, tr_ds, es_sets[i], batch_size=cfg["batch_size"], epochs=epochs, lr=cfg["lr"],
              weight_decay=cfg["weight_decay"], regulariser=reg, context_id=None,
              val_freq=max(1, len(tr_ds) // cfg["batch_size"] - 1))
        ev = [float(r[1]) for r in quiet(bt.test, es_sets[: i + 1], context_list=[None] * (i + 1))]
        j_calls, n_calls, prev = 0, 0, None
        while j_calls < max_calls and ev[i] < target and i > 0 and not bt.buffer.is_empty():
            n_calls += 1
            bt.recall_dataset, (bX, bY) = bt.buffer.consume_merge()
            quiet(bt.compute_rashomon_set, torch.utils.data.TensorDataset(bX, bY), use_outer_bbox=False,
                  batch_size=len(bX), context_id=None)
            quiet(bt.train, tr_ds, es_sets[i], batch_size=cfg["batch_size"], epochs=epochs, lr=cfg["lr"],
                  weight_decay=cfg["weight_decay"], regulariser=reg, early_stopping=True, val_freq=50,
                  patience=10, context_id=None)
            ev = [float(r[1]) for r in quiet(bt.test, es_sets[: i + 1], context_list=[None] * (i + 1))]
            diffs = [ev[k] - lower_bounds[k] for k in range(len(lower_bounds))]
            mi = diffs.index(min(diffs))
            if ev[i] > target:
                break
            elif prev is not None and ev[i] - prev < cfg["loosening_thresh"]:
                lower_bounds[mi] = max(lower_bounds[mi] - cfg["loosening_step"], 0.001)
                bt.min_acc_limit = lower_bounds
            prev = ev[i]
            j_calls += 1
        calls.append(n_calls)
        es_acc.append(ev)
        lower_bounds.append(max(ev[i] - cfg["min_acc_increment"], 0.001))
        bt.min_acc_limit = lower_bounds
        # write-only audit, identical to U's
        aid = parts[i]["audit"]
        audits[i] = (C.b1(d["X"][aid]), d["Y"][aid])
        for j in sorted(audits):
            xa, ya = audits[j]
            bt.model.eval()
            with torch.no_grad():
                ok = bt.model(C.to_float(xa)).argmax(1).numpy() == ya
            count_rec.append({"after_task": i, "task": j, "correct": int(ok.sum())})
        acc.append([float(r[1]) for r in quiet(bt.test, test_sets, context_list=[None] * T)])
        if i < T - 1:
            quiet(bt.compute_rashomon_set, tensors(d, parts[i]["fit"], codec=True), context_id=None)
            if S > 0:
                bt.add_to_buffer(tensors(d, buf_ids[i], codec=True), task_id=i, k=K)
    final = {r["task"]: r["correct"] for r in count_rec if r["after_task"] == T - 1}
    floors = [C.cp_lower(final[j], A, C.DELTA_OURS) for j in range(T)]
    box_wc = None
    bb = bt.get_current_bbox()
    if bb is not None:
        box_wc = [float(worst_case_correct(bb, C.to_float(audits[j][0]), torch.from_numpy(audits[j][1])).mean())
                  for j in range(T)]
    return {"layout": lay, "audit_per_task": A, "buffer_per_task": S, "buffer_k": K, "buffer_calls": calls,
            "counts": count_rec, "final_floors": floors, "acc_matrix_test": acc, "es_acc": es_acc,
            "final_box_worst_case_on_audit": box_wc, "delta_each": C.DELTA_OURS,
            "validity_verif_violations": None, "bytes": {**lay, "buffer_held_as": "float tensors in their buffer; charged as 1-bit"}}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", required=True)
    ap.add_argument("--arm", choices=["P1", "P2"], required=True)
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--threads", type=int, default=2)
    ap.add_argument("--smoke", type=float, default=0.0)
    a = ap.parse_args()
    import torch

    C.set_threads(a.threads)
    C.add_repo(a.repo)
    path = os.path.join(a.out, f"{a.arm}_s{a.seed}.json")
    if os.path.exists(path):
        print("exists", path)
        return
    t0 = time.time()
    d = C.load_tasks(a.repo, a.seed)
    res = run_p1(a, d, torch) if a.arm == "P1" else run_p2(a, d, torch)
    T = C.T
    fl = res["final_floors"]
    acc = res["acc_matrix_test"]
    res.update({
        "arm": a.arm, "seed": a.seed, "smoke": bool(a.smoke), "task_labels": d["labels"],
        "F1": 100 * float(np.mean(fl[: T - 1])),
        "final_old_acc_test": 100 * float(np.mean(acc[-1][: T - 1])),
        "final_mean_acc_test": 100 * float(np.mean(acc[-1])),
        "validity_test_violations": int(sum(fl[j] > acc[-1][j] for j in range(T - 1))),
        "code_sha256": C.code_hash(), "psmu_commit": C.repo_commit(a.repo),
        "torch": torch.__version__, "wall_seconds": time.time() - t0,
    })
    C.write_json(path, res)
    print(a.arm, a.seed, "done", round(res["wall_seconds"]), "s", flush=True)


if __name__ == "__main__":
    main()
