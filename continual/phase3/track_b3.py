"""Phase 3 arms E0 and E1: Phase 1/2 track B (ER-ACE linear head, int4 codes, matched inference,
write-only audit) on frozen DINO ViT-S/8 features of Split CIFAR-100.

This is ../phase2/track_b2.py's run loop with three changes and nothing else:
  1. The feature cache is encoders3.cache_path (DINO ViT-S/8, the CoP2L authors' input path).
  2. The lock, seeds and roles are Phase 3's (common3): dev seeds 40-44 on the dev val split;
     the audit pool and seeds 500-519 only after PREREG_PHASE3.md is LOCKED.
  3. Results go to ../results/phase3/trackB_<role>/.
The byte plan (track_b2.plan_bytes), quantiser, learner, buffer, floors and ledger are imported.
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
sys.path.insert(0, os.path.join(HERE, "..", "phase2"))
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))
import common3  # noqa: E402
import encoders3  # noqa: E402
import floors  # noqa: E402
from budget import LABEL_BYTES, Ledger  # noqa: E402
from methods import Learner, ReservoirBuffer  # noqa: E402
from representations import Quantizer  # noqa: E402
from track_b import IndexRep  # noqa: E402
from track_b2 import DEFAULT, git_rev, plan_bytes  # noqa: E402


def result_name(a) -> str:
    return (f"c100_dino_vits8_{a.method}_{a.quant}_B{a.budget_bytes}_sh{int(round(100 * a.audit_share))}"
            f"_code_s{a.seed}.json")


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--method", default="er_ace", choices=["er_ace"])
    ap.add_argument("--quant", default="int4", choices=["int4"])
    ap.add_argument("--budget-bytes", type=int, required=True,
                    choices=[common3.BUDGET_SMALL, common3.BUDGET_LARGE])
    ap.add_argument("--audit-share", type=float, required=True, choices=[0.0, common3.AUDIT_SHARE])
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="dev", choices=["dev", "confirmatory"])
    ap.add_argument("--device", default="cpu")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase3"))
    a = ap.parse_args(argv)
    common3.check_seed(a.seed, a.role)
    T, CPT, NC = common3.T, common3.CPT, common3.NC
    cfg = dict(DEFAULT)
    dev = torch.device(a.device)
    t0 = time.time()

    with np.load(encoders3.cache_path(a.data_root)) as z:
        Ztr, Zfl, Zte = z["train"], z["train_flip"], z["test"]
        ytr, yte = z["y_train"], z["y_test"]
        enc_params = int(z["encoder_params"])
    tr_idx, ho_idx = common3.roles(ytr, a.role)
    d = Ztr.shape[1]

    q = Quantizer(a.quant, d)
    first = tr_idx[ytr[tr_idx] < CPT]
    q.fit(torch.as_tensor(Ztr[first]))
    dq = lambda arr: q.decode(q.encode(torch.as_tensor(arr))).float()  # noqa: E731

    n_ho = int(np.min([np.sum(ytr[ho_idx] // CPT == t) for t in range(T)]))
    n_audit, cap, audit_item, item, fixed = plan_bytes(a.method, q, a.budget_bytes, a.audit_share, "code",
                                                       n_ho, T, NC)

    torch.manual_seed(a.seed)
    head = nn.Linear(d, NC).to(dev)
    rep = IndexRep(a.seed)
    buf = ReservoirBuffer(cap, a.seed, dev)
    learner = Learner(a.method, head, rep, cfg, buf, NC)
    rng = np.random.default_rng([a.seed, 3])

    ho_task = [ho_idx[ytr[ho_idx] // CPT == t] for t in range(T)]
    ho_x = [dq(Ztr[i]).to(dev) for i in ho_task]
    ho_y = [torch.as_tensor(ytr[i], dtype=torch.long, device=dev) for i in ho_task]
    te_task = [np.flatnonzero(yte // CPT == t) for t in range(T)]
    te_x = [dq(Zte[i]).to(dev) for i in te_task]
    te_y = [torch.as_tensor(yte[i], dtype=torch.long, device=dev) for i in te_task]

    @torch.no_grad()
    def predict(x, n_seen):
        return head(x)[:, :n_seen].argmax(1)

    correct = {}
    acc_ho = np.full((T, T), np.nan)
    acc_te = np.full((T, T), np.nan)
    for t in range(T):
        it = tr_idx[ytr[tr_idx] // CPT == t]
        xo, xf = dq(Ztr[it]).to(dev), dq(Zfl[it]).to(dev)
        y = torch.as_tensor(ytr[it], dtype=torch.long, device=dev)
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
    led.add_items("buffer_codes", cap, q.bytes_per_item())
    led.add_items("buffer_labels", cap, LABEL_BYTES)
    if n_audit:
        led.add_items("audit_items", T * n_audit, audit_item - LABEL_BYTES)
        led.add_items("audit_labels", T * n_audit, LABEL_BYTES)
    led.add_fixed("quantiser_tables", q.fixed_bytes())
    led.add_fixed("counter_int64", 8)
    led.report("shared_frozen_encoder_fp32", enc_params * 4)
    led.report("trainable_head_fp32", (d * NC + NC) * 4)
    assert led.charged() <= a.budget_bytes, (led.charged(), a.budget_bytes)

    res = {
        "phase": 3, "arm": "E1" if n_audit else "E0", "dataset": "c100", "encoder": common3.DINO_NAME,
        "method": a.method, "quant": a.quant, "budget_bytes": a.budget_bytes, "audit_share": a.audit_share,
        "audit_per_task": n_audit, "buffer_items": cap, "heldout_per_task": n_ho, "seed": a.seed,
        "role": a.role, "cfg": cfg, "device": str(dev), "torch": torch.__version__, "git_rev": git_rev(),
        "wall_seconds": time.time() - t0, "T": T, "classes_per_task": CPT, "n_classes": NC,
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
          + (f"  F1 {fl['F1']:.2f}" if fl else "") + f"  {res['wall_seconds']:.0f}s", flush=True)
    return res


if __name__ == "__main__":
    main()
