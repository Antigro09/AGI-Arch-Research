"""Phase 2 track B: frozen-encoder continual learning with a byte-charged audit, on Split
Tiny ImageNet or Split CIFAR-100, with any Phase 2 encoder.

This is ../phase1/track_b.py (locked, not edited) with three changes and nothing else:
  1. `--dataset tiny|c100`: the number of classes (head width, class means, DER++ logit
     bytes = 4 x classes), tasks and classes per task come from the dataset.
  2. Roles and the lock come from Phase 2: the audit pool is read only when
     PREREG_PHASE2.md says STATUS: LOCKED, and seeds above 99 are refused before that.
     On c100 the audit pool is Phase 1's (data_c100.role_indices); on tiny it is
     data_tiny.role_indices.
  3. The feature cache is read into memory once (track_b.py re-read the npz per task).
Everything else (quantiser fitted on task-1 training features only, matched inference,
audit drawn by floors.audit_index, byte plan, ER-ACE / ER / DER++ from methods.py, flip
augmentation on cached features, ledger) is the Phase 1 code, imported, not copied.

One run = (dataset, encoder, method, quantiser, byte budget, audit share, audit storage,
seed) -> one JSON under ../results/phase2/trackB_<role>/.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
import time

import numpy as np
import torch
import torch.nn as nn

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))
import data_tiny  # noqa: E402
import encoders  # noqa: E402
import floors  # noqa: E402
from budget import LABEL_BYTES, Ledger  # noqa: E402
from methods import Learner, ReservoirBuffer  # noqa: E402
from representations import Quantizer  # noqa: E402
from track_b import IndexRep  # noqa: E402

DEV_SEED_MAX = 99
# Inherited unchanged from the locked Phase 1 track B (PREREG_PHASE1.md, claim B): ER-ACE,
# lr 0.01, 50 epochs, batch 32, replay batch 32, steps at 35 and 45, momentum 0, wd 0.
DEFAULT = {"lr": 0.01, "optim_mom": 0.0, "optim_wd": 0.0, "alpha": 0.1, "beta": 0.5,
           "n_epochs": 50, "batch_size": 32, "minibatch_size": 32, "lr_milestones": [35, 45], "lr_gamma": 0.1}


def git_rev() -> str:
    import subprocess

    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=HERE, text=True).strip()
    except Exception:
        return "unknown"


def split_roles(dataset: str, ytr: np.ndarray, role: str):
    """(train indices, held-out indices for audit and reference) per role."""
    if role == "confirmatory" and not data_tiny.prereg_locked():
        raise PermissionError("the audit pool is only read after PREREG_PHASE2.md is LOCKED")
    if role == "confirmatory" and dataset == "tiny" and data_tiny.ARCHIVE_SHA256 is None:
        raise PermissionError("pin data_tiny.ARCHIVE_SHA256 before any confirmatory run")
    r = encoders.dataset_info(dataset)["roles"](ytr)
    if role == "dev":
        return r["train"], r["val"]
    if role == "confirmatory":
        return np.sort(np.concatenate([r["train"], r["val"]])), r["audit"]
    raise ValueError(role)


def plan_bytes(method: str, q: Quantizer, budget: int, share: float, audit_store: str, n_heldout_per_task: int,
               T: int, n_classes: int):
    """Same rule as track_b.plan_bytes, with T and the class count from the dataset."""
    d = q.dim
    code = q.bytes_per_item()
    audit_item = (4 * d if audit_store == "fp32" else code) + LABEL_BYTES
    a = int(share * budget / T / audit_item) if share > 0 else 0
    a = min(a, n_heldout_per_task)
    fixed = q.fixed_bytes() + 8
    if method == "ncm":
        fixed += n_classes * 4 * d
    left = budget - fixed - T * a * audit_item
    item = code + LABEL_BYTES + (4 * n_classes if method == "derpp" else 0)
    if left < 0:
        raise ValueError(f"budget {budget} cannot hold the fixed costs ({fixed}) and the audit")
    cap = 0 if method == "ncm" else max(0, int(left // item))
    return a, cap, audit_item, item, fixed


def result_name(a) -> str:
    return (f"{a.dataset}_{a.encoder}_{a.method}_{a.quant}_B{a.budget_bytes}_sh{int(round(100 * a.audit_share))}"
            f"_{a.audit_store}_s{a.seed}{('_' + a.tag) if a.tag else ''}.json")


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--dataset", required=True, choices=["tiny", "c100"])
    ap.add_argument("--encoder", required=True, choices=["places365", "imagenet", "task1"])
    ap.add_argument("--enc-seed", type=int, default=0)
    ap.add_argument("--method", required=True, choices=["ncm", "er", "er_ace", "derpp"])
    ap.add_argument("--quant", default="int4", choices=list(Quantizer.BITS))
    ap.add_argument("--budget-bytes", type=int, required=True)
    ap.add_argument("--audit-share", type=float, default=0.0)
    ap.add_argument("--audit-store", default="code", choices=["code", "fp32"])
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="dev", choices=["dev", "confirmatory"])
    ap.add_argument("--device", default="cpu")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase2"))
    ap.add_argument("--n-epochs", type=int, default=DEFAULT["n_epochs"])
    ap.add_argument("--lr", type=float, default=DEFAULT["lr"])
    ap.add_argument("--tag", default="")
    a = ap.parse_args(argv)
    if a.seed > DEV_SEED_MAX and not data_tiny.prereg_locked():
        raise SystemExit(f"seed {a.seed} is held out; PREREG_PHASE2.md is not LOCKED")
    info = encoders.dataset_info(a.dataset)
    T, CPT, NC = info["T"], info["CPT"], info["n_classes"]
    cfg = dict(DEFAULT, n_epochs=a.n_epochs, lr=a.lr)
    dev = torch.device(a.device)
    t0 = time.time()

    with np.load(encoders.cache_path(a.data_root, a.dataset, a.encoder, a.enc_seed)) as z:
        Ztr, Zfl, Zte = z["train"], z["train_flip"], z["test"]
        ytr, yte = z["y_train"], z["y_test"]
        enc_params, weights_sha = int(z["encoder_params"]), str(z["weights_sha256"])
    tr_idx, ho_idx = split_roles(a.dataset, ytr, a.role)
    d = Ztr.shape[1]

    q = Quantizer(a.quant, d)
    if not q.fitted:
        first = tr_idx[ytr[tr_idx] < CPT]
        q.fit(torch.as_tensor(Ztr[first]))
    dq = lambda arr: q.decode(q.encode(torch.as_tensor(arr))).float()  # noqa: E731

    n_ho = int(np.min([np.sum(ytr[ho_idx] // CPT == t) for t in range(T)]))
    n_audit, cap, audit_item, item, fixed = plan_bytes(a.method, q, a.budget_bytes, a.audit_share, a.audit_store,
                                                       n_ho, T, NC)

    torch.manual_seed(a.seed)
    head = nn.Linear(d, NC).to(dev)
    rep = IndexRep(a.seed)
    buf = ReservoirBuffer(cap, a.seed, dev) if a.method != "ncm" and cap > 0 else None
    if a.method != "ncm" and buf is None:
        raise SystemExit("no bytes left for a replay buffer")
    learner = Learner(a.method, head, rep, cfg, buf, NC) if a.method != "ncm" else None
    sums = torch.zeros(NC, d)
    counts = torch.zeros(NC)
    rng = np.random.default_rng([a.seed, 3])

    ho_task = [ho_idx[ytr[ho_idx] // CPT == t] for t in range(T)]
    ho_x = [dq(Ztr[i]).to(dev) for i in ho_task]
    ho_y = [torch.as_tensor(ytr[i], dtype=torch.long, device=dev) for i in ho_task]
    te_task = [np.flatnonzero(yte // CPT == t) for t in range(T)]
    te_x = [dq(Zte[i]).to(dev) for i in te_task]
    te_y = [torch.as_tensor(yte[i], dtype=torch.long, device=dev) for i in te_task]

    @torch.no_grad()
    def predict(x, n_seen):
        if a.method == "ncm":
            mu = (sums[:n_seen] / counts[:n_seen, None].clamp(min=1)).to(x.device)
            return torch.cdist(x, mu).argmin(1)
        return head(x)[:, :n_seen].argmax(1)

    correct = {}
    acc_ho = np.full((T, T), np.nan)
    acc_te = np.full((T, T), np.nan)
    for t in range(T):
        it = tr_idx[ytr[tr_idx] // CPT == t]
        xo, xf = dq(Ztr[it]).to(dev), dq(Zfl[it]).to(dev)
        y = torch.as_tensor(ytr[it], dtype=torch.long, device=dev)
        if a.method == "ncm":
            for c in range(t * CPT, (t + 1) * CPT):
                m = (y == c).cpu()
                sums[c] = xo.cpu()[m].sum(0) + xf.cpu()[m].sum(0)
                counts[c] = 2 * int(m.sum())
        else:
            rep.set_task(xo, xf)
            learner.begin_task(t)
            opt = torch.optim.SGD(head.parameters(), lr=cfg["lr"], momentum=cfg["optim_mom"], weight_decay=cfg["optim_wd"])
            sched = torch.optim.lr_scheduler.MultiStepLR(opt, cfg["lr_milestones"], cfg["lr_gamma"])
            for _ in range(cfg["n_epochs"]):
                perm = torch.as_tensor(rng.permutation(len(y)), device=dev)
                for s in range(0, len(y), cfg["batch_size"]):
                    b = perm[s:s + cfg["batch_size"]]
                    learner.observe(opt, b, y[b])
                sched.step()
        n_seen = (t + 1) * CPT
        for j in range(t + 1):
            hit = (predict(ho_x[j], n_seen) == ho_y[j]).cpu().numpy()
            correct[f"after{t}_task{j}"] = hit
            acc_ho[t, j] = hit.mean()
            if a.role != "dev":  # the test file is not scored in dev
                acc_te[t, j] = float((predict(te_x[j], n_seen) == te_y[j]).float().mean())

    led = Ledger()
    if buf is not None:
        led.add_items("buffer_codes", cap, q.bytes_per_item())
        led.add_items("buffer_labels", cap, LABEL_BYTES)
        if a.method == "derpp":
            led.add_items("buffer_logits_fp32", cap, 4 * NC)
    if a.method == "ncm":
        led.add_fixed("class_means_fp32", NC * 4 * d)
    if n_audit:
        led.add_items("audit_items", T * n_audit, audit_item - LABEL_BYTES)
        led.add_items("audit_labels", T * n_audit, LABEL_BYTES)
    led.add_fixed("quantiser_tables", q.fixed_bytes())
    led.add_fixed("counter_int64", 8)
    led.report("shared_frozen_encoder_fp32", enc_params * 4)
    led.report("trainable_head_fp32", (d * NC + NC) * 4)
    assert led.charged() <= a.budget_bytes, (led.charged(), a.budget_bytes)

    res = {
        "phase": 2, "track": "B", "dataset": a.dataset, "encoder": a.encoder, "enc_seed": a.enc_seed,
        "encoder_weights_sha256": weights_sha, "method": a.method,
        "quant": a.quant, "budget_bytes": a.budget_bytes, "audit_share": a.audit_share,
        "audit_store": a.audit_store, "audit_per_task": n_audit, "buffer_items": cap,
        "heldout_per_task": n_ho, "seed": a.seed, "role": a.role, "cfg": cfg, "device": str(dev),
        "torch": torch.__version__, "git_rev": git_rev(), "wall_seconds": time.time() - t0,
        "T": T, "classes_per_task": CPT, "n_classes": NC,
        "acc_heldout": acc_ho.tolist(), "acc_test": None if a.role == "dev" else acc_te.tolist(),
        "faa_heldout": float(100 * np.mean(acc_ho[T - 1])),
        "faa_test": None if a.role == "dev" else float(100 * np.mean(acc_te[T - 1])),
        "old_task_acc_heldout": float(100 * np.mean(acc_ho[T - 1, : T - 1])),
        "ledger": led.to_dict(),
        "floors": floors.score(correct, a.seed, n_audit, T) if n_audit else None,
    }
    sub = os.path.join(a.out, f"trackB_{a.role}")
    os.makedirs(sub, exist_ok=True)
    name = result_name(a)
    with open(os.path.join(sub, name), "w") as f:
        json.dump(res, f, indent=1)
    fl = res["floors"]
    print(f"{name}: FAA(heldout) {res['faa_heldout']:.2f}  a={n_audit} cap={cap}"
          + (f"  F1 {fl['F1']:.2f} min {fl['min_final_floor']:.2f} viol {fl['final_violations_vs_reference']}" if fl else "")
          + f"  {res['wall_seconds']:.0f}s", flush=True)
    return res


if __name__ == "__main__":
    main()
