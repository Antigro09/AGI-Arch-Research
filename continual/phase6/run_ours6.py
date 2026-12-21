"""Phase 6 audit arms: replay of 4-bit codes plus the write-only audit.

  U, Ubox   the claimed arms. Phase 1's track-B learner with its locked settings: ER-ACE linear
            head, SGD lr 0.01, batch 32 + 32 replayed, 50 epochs, steps at 35 and 45. One change,
            made against us: no flip augmentation, because PSMU's arms get none.
  V, Vbox   reported only. The same codes and audit on PSMU's own CIFAR recipe (their linear head
            and seeded initialisation, a fresh Adam per task at lr 0.02, batch 128 + 128 replayed,
            5 epochs, their L2 0.01 and de-bias 0.01), to separate the learner from the memory.

U and V hold 6,146,000 bytes; Ubox and Vbox hold the bytes of one PSMU box, 410,400. Every
feature vector is reduced to its 4-bit code before the head sees it (training, replay, audit,
evaluation). When a task ends, `a` held-out codes of it are stored and only ever counted. Floors
are Clopper-Pearson at 0.05/55. Nothing here is tuned in Phase 6.

    python run_ours6.py --repo <PSMU clone> --arm U --seed 80 --out <dir>
"""
from __future__ import annotations

import argparse
import os
import sys
import time

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common6 as C  # noqa: E402

ACE = {"lr": 0.01, "n_epochs": 50, "batch_size": 32, "minibatch_size": 32, "lr_milestones": [35, 45], "lr_gamma": 0.1}
RECIPE = {"lr": 0.02, "epochs": 5, "batch": 128, "lmbd": 0.01}


class CodeRep:
    """Phase 1's representation without the flip: inputs are already-decoded codes."""

    stream = store = replay = staticmethod(lambda z: z)


class AceArm:
    def __init__(self, seed, cap, q, torch):
        from methods import Learner, ReservoirBuffer

        torch.manual_seed(seed)
        self.torch, self.model = torch, torch.nn.Linear(C.DIM, C.NC)
        self.buf = ReservoirBuffer(cap, seed, torch.device("cpu"))
        self.learner = Learner("er_ace", self.model, CodeRep(), ACE, self.buf, C.NC)
        self.rng = np.random.default_rng([seed, 3])

    def task(self, t, z, y):
        self.learner.begin_task(t)
        opt = self.torch.optim.SGD(self.model.parameters(), lr=ACE["lr"])
        sched = self.torch.optim.lr_scheduler.MultiStepLR(opt, ACE["lr_milestones"], ACE["lr_gamma"])
        for _ in range(ACE["n_epochs"]):
            perm = self.torch.as_tensor(self.rng.permutation(len(y)))
            for s in range(0, len(y), ACE["batch_size"]):
                b = perm[s:s + ACE["batch_size"]]
                self.learner.observe(opt, z[b], y[b])
            sched.step()

    def held(self):
        return len(self.buf)


class RecipeArm:
    def __init__(self, seed, cap, q, torch):
        from src.models import get_fully_connected_model
        from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser

        self.torch, self.seed, self.cap = torch, seed, cap
        self.model = get_fully_connected_model(input_dim=C.DIM, seed=seed, device="cpu", output_dim=C.NC)
        # de-bias box: the quantiser's range (task 1 only), so nothing of later tasks is used early
        self.reg = MultiRegulariser([
            UnbiasRegulariser(lmbd=RECIPE["lmbd"], unbias_domain=[q.lo, q.lo + q.scale * 15]),
            L2Regulariser(lmbd=RECIPE["lmbd"])])
        self.rng = np.random.default_rng([C.PARTITION_KEY, seed, 99])
        self.x, self.y = torch.zeros((cap, C.DIM)), torch.zeros(cap, dtype=torch.long)
        self.filled = self.seen = 0

    def task(self, t, z, y):
        torch = self.torch
        opt = torch.optim.Adam(self.model.parameters(), lr=RECIPE["lr"])
        g = torch.Generator().manual_seed(self.seed)
        for _ in range(RECIPE["epochs"]):
            perm = torch.randperm(len(y), generator=g)
            for s in range(0, len(y), RECIPE["batch"]):
                b = perm[s:s + RECIPE["batch"]]
                X, Y = z[b], y[b]
                if self.filled:
                    r = self.rng.integers(0, self.filled, size=RECIPE["batch"])
                    X, Y = torch.cat([X, self.x[r]]), torch.cat([Y, self.y[r]])
                opt.zero_grad()
                loss = torch.nn.functional.cross_entropy(self.model(X), Y) + self.reg(model=self.model, inputs=X, targets=Y)
                loss.backward()
                opt.step()
                for i in b:  # reservoir over the new examples only
                    if self.filled < self.cap:
                        slot, self.filled = self.filled, self.filled + 1
                    else:
                        slot = int(self.rng.integers(0, self.seen + 1))
                    self.seen += 1
                    if slot < self.cap:
                        self.x[slot], self.y[slot] = z[i], y[i]

    def held(self):
        return self.filled


ARMS = {"U": (AceArm, C.BIG_BUDGET), "Ubox": (AceArm, C.BOX_BYTES),
        "V": (RecipeArm, C.BIG_BUDGET), "Vbox": (RecipeArm, C.BOX_BYTES)}


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", required=True)
    ap.add_argument("--arm", required=True, choices=list(ARMS))
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--data-root", default=os.path.join(C.HERE, "..", "data"))
    ap.add_argument("--out", required=True)
    ap.add_argument("--threads", type=int, default=2)
    a = ap.parse_args()
    path = os.path.join(a.out, f"{a.arm}_s{a.seed}.json")
    if os.path.exists(path):
        print("exists", path)
        return
    import torch

    C.C5.set_threads(a.threads)
    C.C5.add_repo(a.repo)
    t0 = time.time()
    d = C.load(a.data_root, a.seed)
    ids, y = d["ids"], torch.from_numpy(d["y"])
    cls, budget = ARMS[a.arm]
    lay = C.layout(budget, min(len(h) for h in ids["heldout"]))
    A = lay["audit_per_task"]
    q, dq = C.codec(d)
    arm = cls(a.seed, lay["slots"], q, torch)
    assert C.C5.n_params(arm.model) == C.N_PARAMS
    ref = [(torch.from_numpy(dq(x)), yy) for x, yy in C.reference(d)[1]]
    audits, counts, acc = {}, [], []

    def correct(x, yy):
        with torch.no_grad():
            return arm.model(x).argmax(1).numpy() == yy

    for t in range(C.T):
        it = ids["train"][t]  # disjoint from every held-out and decide image (common6.split_ids)
        arm.task(t, torch.from_numpy(dq(d["X"][it])), y[torch.from_numpy(it)])
        aid = C.audit_ids(ids, a.seed, t, A)
        audits[t] = (q.encode(torch.from_numpy(d["X"][aid])), d["y"][aid])
        for j, (ax, ay) in audits.items():
            counts.append({"after_task": t, "task": j, "correct": int(correct(q.decode(ax), ay).sum())})
        acc.append([float(correct(x, yy).mean()) for x, yy in ref])

    if arm.held() > lay["slots"]:
        raise RuntimeError("more replay held than charged")
    fl = [C.cp_lower(r["correct"], A, C.DELTA_OURS) for r in counts if r["after_task"] == C.T - 1][:-1]
    res = {"arm": a.arm, "layout": lay, "audit_per_task": A, "delta_each": C.DELTA_OURS, "counts": counts,
           "replay_held": arm.held()}
    C.write_json(path, C.finish(res, d, fl, acc, a.repo, t0))
    print(a.arm, a.seed, f"F1 {res['F1']:.2f} old acc {res['final_old_acc']:.2f}", round(res["wall_seconds"]), "s")


if __name__ == "__main__":
    main()
