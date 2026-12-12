"""Track B: continual learning on frozen-encoder features with a byte-charged audit.

One run = (encoder, method, quantiser, byte budget, audit share, audit storage, seed).

Deployed system: x -> E(x) -> Q -> D -> head. Every input the head ever sees, in training,
replay, audit and evaluation, is a decoded code D(Q(E(x))) (matched inference). So the
head's outcome on a stored code is the deployed system's outcome on that image.

Methods on the head:
  ncm     nearest class mean of the decoded features of the stream (no replay buffer).
          Stores one fp32 mean per class, charged at 4 * d bytes each.
  er, er_ace, derpp   as methods.py, on a linear head (d -> 100). The buffer holds codes.

Audit: `a` items per task, drawn in a seeded order from the held-out images of the role
(dev: the validation split; confirmatory: the audit pool, needs the lock), never trained
on, never read by any training decision. Stored as codes (`--audit-store code`, the
candidate) or as float32 features (`--audit-store fp32`, the control: the same audit at
more bytes per item, so fewer items). `a` = floor(share * budget / T / bytes per audit
item), capped at the held-out images available; bytes not used by the audit go to the
buffer.

The quantiser is fitted once on the unflipped training features of task 1 and frozen.
Stream augmentation: horizontal flip only (features of both orientations are cached).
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
import data_c100  # noqa: E402
import features  # noqa: E402
import floors  # noqa: E402
from budget import LABEL_BYTES, Ledger  # noqa: E402
from methods import Learner, ReservoirBuffer  # noqa: E402
from representations import Quantizer  # noqa: E402
from run import DEV_SEED_MAX, git_rev  # noqa: E402

T, CPT = data_c100.N_TASKS, data_c100.CLASSES_PER_TASK
DEFAULT = {"lr": 0.03, "optim_mom": 0.0, "optim_wd": 0.0, "alpha": 0.1, "beta": 0.5,
           "n_epochs": 50, "batch_size": 32, "minibatch_size": 32, "lr_milestones": [35, 45], "lr_gamma": 0.1}


class IndexRep:
    """x_raw is a tensor of row indices into the decoded feature tables of the current task."""

    def __init__(self, seed: int):
        self.g = torch.Generator().manual_seed(seed)
        self.orig = self.flip = None

    def set_task(self, orig: torch.Tensor, flip: torch.Tensor):
        self.orig, self.flip = orig, flip

    def stream(self, idx):
        f = (torch.rand(len(idx), generator=self.g) < 0.5).to(idx.device)
        return torch.where(f[:, None], self.flip[idx], self.orig[idx])

    def store(self, idx):
        return self.orig[idx]  # decode(encode(z)) of the unflipped image; charged at code size

    def replay(self, s):
        return s


def split_roles(ytr: np.ndarray, role: str):
    """(train indices, held-out indices used for audit and reference) per role."""
    if role == "confirmatory" and not data_c100.prereg_locked():
        raise PermissionError("the audit pool is only read after PREREG_PHASE1.md is LOCKED")
    r = data_c100.role_indices(ytr)
    if role == "dev":
        return r["train"], r["val"]
    if role == "confirmatory":
        return np.sort(np.concatenate([r["train"], r["val"]])), r["audit"]
    raise ValueError(role)


def plan_bytes(method: str, q: Quantizer, budget: int, share: float, audit_store: str, n_heldout_per_task: int):
    d = q.dim
    code = q.bytes_per_item()
    audit_item = (4 * d if audit_store == "fp32" else code) + LABEL_BYTES
    a = int(share * budget / T / audit_item) if share > 0 else 0
    a = min(a, n_heldout_per_task)
    fixed = q.fixed_bytes() + 8
    if method == "ncm":
        fixed += 100 * 4 * d
    left = budget - fixed - T * a * audit_item
    item = code + LABEL_BYTES + (400 if method == "derpp" else 0)
    cap = 0 if method == "ncm" else max(0, int(left // item))
    if left < 0:
        raise ValueError(f"budget {budget} cannot hold the fixed costs ({fixed}) and the audit")
    return a, cap, audit_item, item, fixed


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--encoder", required=True, choices=["imagenet", "task1"])
    ap.add_argument("--enc-seed", type=int, default=0)
    ap.add_argument("--method", required=True, choices=["ncm", "er", "er_ace", "derpp"])
    ap.add_argument("--quant", default="int8", choices=list(Quantizer.BITS))
    ap.add_argument("--budget-bytes", type=int, required=True)
    ap.add_argument("--audit-share", type=float, default=0.0)
    ap.add_argument("--audit-store", default="code", choices=["code", "fp32"])
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="dev", choices=["dev", "confirmatory"])
    ap.add_argument("--device", default="cpu")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase1"))
    ap.add_argument("--n-epochs", type=int, default=DEFAULT["n_epochs"])
    ap.add_argument("--lr", type=float, default=DEFAULT["lr"])
    ap.add_argument("--tag", default="")
    a = ap.parse_args(argv)
    if a.seed > DEV_SEED_MAX and not data_c100.prereg_locked():
        raise SystemExit(f"seed {a.seed} is held out; PREREG_PHASE1.md is not LOCKED")
    cfg = dict(DEFAULT, n_epochs=a.n_epochs, lr=a.lr)
    dev = torch.device(a.device)
    t0 = time.time()

    z = np.load(features.cache_path(a.data_root, a.encoder, a.enc_seed))
    ytr, yte = z["y_train"], z["y_test"]
    tr_idx, ho_idx = split_roles(ytr, a.role)
    d = z["train"].shape[1]

    q = Quantizer(a.quant, d)
    if not q.fitted:
        first = tr_idx[ytr[tr_idx] < CPT]
        q.fit(torch.as_tensor(z["train"][first]))
    dq = lambda arr: q.decode(q.encode(torch.as_tensor(arr))).float()  # noqa: E731

    n_ho = int(np.min([np.sum(ytr[ho_idx] // CPT == t) for t in range(T)]))
    n_audit, cap, audit_item, item, fixed = plan_bytes(a.method, q, a.budget_bytes, a.audit_share, a.audit_store, n_ho)

    torch.manual_seed(a.seed)
    head = nn.Linear(d, 100).to(dev)
    rep = IndexRep(a.seed)
    buf = ReservoirBuffer(cap, a.seed, dev) if a.method != "ncm" and cap > 0 else None
    if a.method != "ncm" and buf is None:
        raise SystemExit("no bytes left for a replay buffer")
    learner = Learner(a.method, head, rep, cfg, buf, 100) if a.method != "ncm" else None
    sums = torch.zeros(100, d)
    counts = torch.zeros(100)
    rng = np.random.default_rng([a.seed, 3])

    ho_task = [ho_idx[ytr[ho_idx] // CPT == t] for t in range(T)]
    ho_x = [dq(z["train"][i]).to(dev) for i in ho_task]
    ho_y = [torch.as_tensor(ytr[i], dtype=torch.long, device=dev) for i in ho_task]
    te_task = [np.flatnonzero(yte // CPT == t) for t in range(T)]
    te_x = [dq(z["test"][i]).to(dev) for i in te_task]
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
        xo, xf = dq(z["train"][it]).to(dev), dq(z["train_flip"][it]).to(dev)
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
            led.add_items("buffer_logits_fp32", cap, 400)
    if a.method == "ncm":
        led.add_fixed("class_means_fp32", 100 * 4 * d)
    if n_audit:
        led.add_items("audit_items", T * n_audit, audit_item - LABEL_BYTES)
        led.add_items("audit_labels", T * n_audit, LABEL_BYTES)
    led.add_fixed("quantiser_tables", q.fixed_bytes())
    led.add_fixed("counter_int64", 8)
    led.report("shared_frozen_encoder_fp32", 11_176_512 * 4 if a.encoder == "imagenet" else 11_173_962 * 4)
    led.report("trainable_head_fp32", (d * 100 + 100) * 4)
    assert led.charged() <= a.budget_bytes, (led.charged(), a.budget_bytes)

    res = {
        "phase": 1, "track": "B", "encoder": a.encoder, "enc_seed": a.enc_seed, "method": a.method,
        "quant": a.quant, "budget_bytes": a.budget_bytes, "audit_share": a.audit_share,
        "audit_store": a.audit_store, "audit_per_task": n_audit, "buffer_items": cap,
        "heldout_per_task": n_ho, "seed": a.seed, "role": a.role, "cfg": cfg, "device": str(dev),
        "torch": torch.__version__, "git_rev": git_rev(), "wall_seconds": time.time() - t0,
        "acc_heldout": acc_ho.tolist(), "acc_test": None if a.role == "dev" else acc_te.tolist(),
        "faa_heldout": float(100 * np.mean(acc_ho[T - 1])),
        "faa_test": None if a.role == "dev" else float(100 * np.mean(acc_te[T - 1])),
        "old_task_acc_heldout": float(100 * np.mean(acc_ho[T - 1, : T - 1])),
        "ledger": led.to_dict(),
        "floors": floors.score(correct, a.seed, n_audit, T) if n_audit else None,
    }
    sub = os.path.join(a.out, f"trackB_{a.role}")
    os.makedirs(sub, exist_ok=True)
    name = (f"{a.encoder}_{a.method}_{a.quant}_B{a.budget_bytes}_sh{int(round(100 * a.audit_share))}"
            f"_{a.audit_store}_s{a.seed}{('_' + a.tag) if a.tag else ''}.json")
    with open(os.path.join(sub, name), "w") as f:
        json.dump(res, f, indent=1)
    fl = res["floors"]
    print(f"{name}: FAA(heldout) {res['faa_heldout']:.2f}  a={n_audit} cap={cap}"
          + (f"  F1 {fl['F1']:.2f} min {fl['min_final_floor']:.2f} viol {fl['final_violations_vs_reference']}" if fl else "")
          + f"  {res['wall_seconds']:.0f}s", flush=True)
    return res


if __name__ == "__main__":
    main()
