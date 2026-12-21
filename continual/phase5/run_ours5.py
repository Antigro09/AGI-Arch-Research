"""Phase 5 arm U: our write-only audit with 1-bit replay, run on PSMU's own protocol.

The learner is PSMU's: their CNN with their seed-fixed initialisation, Adam at lr 0.001 (a fresh
optimiser per task, as their BaseTrainer), batch 64, 5 epochs per task, cross-entropy plus their
L2 (0.01) and de-bias (0.01) regularisers. What is ours:
  - every input is reduced to 1 bit per pixel (>= 128) before the model sees it, at training,
    replay, audit and test time (round 4's codec), so a floor on stored 1-bit audit examples is
    a floor for the tested system;
  - a reservoir replay buffer of 1-bit examples: each step adds a replay batch of 64 to the 64
    new examples (the batch shape of PSMU's own BufferTrainer when it replays);
  - at the end of each task, a = audit_per_task(budget) val images of the task are drawn (common5
    partition), stored in 1 bit, never trained on, and every stored audit set is counted on the
    current model. Nothing reads the counts during the run. Floors are Clopper-Pearson at 0.05/15.
Bytes are charged as in round 4's charged variant (labels, ids, outcome log and counts paid),
and the run fails if more is held than charged.

    cd <dir with ./data/MNIST>
    python run_ours5.py --repo <PSMU clone> --seed 70 --budget 1570000 --out <dir>
    python run_ours5.py --repo <PSMU clone> --seed 70 --budget box --out <dir>   # PSMU's bytes
"""
from __future__ import annotations

import argparse
import os
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common5 as C  # noqa: E402


class LeakError(RuntimeError):
    pass


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", required=True)
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--budget", required=True, help="bytes, or 'box' for the bytes of PSMU's box")
    ap.add_argument("--out", required=True)
    ap.add_argument("--threads", type=int, default=2)
    ap.add_argument("--smoke", type=float, default=0.0, help="fraction of an epoch (smoke runs only)")
    a = ap.parse_args()

    import torch
    import torch.nn.functional as F

    C.set_threads(a.threads)
    C.add_repo(a.repo)
    from src.models import get_mnist_model
    from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser

    t0 = time.time()
    d = C.load_tasks(a.repo, a.seed)
    model = get_mnist_model(seed=a.seed, device="cpu")
    nP = C.n_params(model)
    budget = C.box_bytes(nP) if a.budget == "box" else int(a.budget)
    lay = C.ours_layout(budget)
    A, cap = lay["audit_per_task"], lay["slots"]
    tag = "Ubox" if a.budget == "box" else "U"
    path = os.path.join(a.out, f"{tag}_s{a.seed}.json")
    if os.path.exists(path):
        print("exists", path)
        return

    reg = MultiRegulariser([
        UnbiasRegulariser(lmbd=0.01, unbias_domain=[torch.zeros(1, 1, 28, 28), torch.ones(1, 1, 28, 28)]),
        L2Regulariser(lmbd=0.01),
    ])
    rng = np.random.default_rng([C.PARTITION_KEY, a.seed, 99])
    # replay buffer as held: packed 1-bit pixels (98 B), label (1 B), id (4 B)
    bx = np.zeros((cap, 98), dtype=np.uint8)
    by = np.zeros(cap, dtype=np.uint8)
    bid = np.zeros(cap, dtype=np.uint32)
    filled = seen = 0
    trained = np.zeros(len(d["X"]), dtype=bool)
    audits = {}  # t -> (packed pixels, labels uint8, ids uint32)
    is_audit = np.zeros(len(d["X"]), dtype=bool)
    log = np.zeros((C.N_FLOORS, (A + 7) // 8), dtype=np.uint8)
    counts = np.zeros(C.N_FLOORS, dtype=np.uint16)
    k_floor = 0
    acc, ver, parts = [], [], {}

    def predict(x_uint8_b1):
        model.eval()
        with torch.no_grad():
            out = []
            for i in range(0, len(x_uint8_b1), 2048):
                out.append(model(C.to_float(x_uint8_b1[i:i + 2048])).argmax(1).numpy())
        return np.concatenate(out) if out else np.zeros(0, dtype=np.int64)

    for t in range(T := C.T):
        parts[t] = C.partition(d, t, A)
        ids = d["train"][t]
        opt = torch.optim.Adam(model.parameters(), lr=0.001, weight_decay=0)
        g = torch.Generator().manual_seed(a.seed)
        n_steps_epoch = int(np.ceil(len(ids) / 64))
        limit = max(1, int(a.smoke * n_steps_epoch)) if a.smoke else None
        for ep in range(1 if a.smoke else 5):
            order = ids[torch.randperm(len(ids), generator=g).numpy()]
            for s_i, i in enumerate(range(0, len(order), 64)):
                if limit is not None and s_i >= limit:
                    break
                nid = order[i:i + 64]
                if is_audit[nid].any():
                    raise LeakError("an audit image reached training")
                xb = C.b1(d["X"][nid])
                yb = d["Y"][nid]
                if filled > 0:
                    r = rng.integers(0, filled, size=64)
                    rx = np.unpackbits(bx[r], axis=1)[:, :784].reshape(-1, 28, 28) * 255
                    if is_audit[bid[r]].any():
                        raise LeakError("an audit image is in the replay buffer")
                    trained[bid[r]] = True
                    xb = np.concatenate([xb, rx.astype(np.uint8)])
                    yb = np.concatenate([yb, by[r].astype(np.int64)])
                trained[nid] = True
                model.train()
                X = C.to_float(xb)
                y = torch.from_numpy(yb)
                opt.zero_grad()
                loss = F.cross_entropy(model(X), y) + reg(model=model, inputs=X, targets=y)
                loss.backward()
                opt.step()
                for j in nid:  # reservoir over the new examples only
                    if filled < cap:
                        slot = filled
                        filled += 1
                    else:
                        r_ = rng.integers(0, seen + 1)
                        slot = r_ if r_ < cap else None
                    seen += 1
                    if slot is not None:
                        bx[slot] = np.packbits(C.b1(d["X"][j]).reshape(-1) >= 128)
                        by[slot] = d["Y"][j]
                        bid[slot] = j
        # --- audit: draw once, store in 1 bit, count every stored audit set ---------------
        aid = parts[t]["audit"]
        if trained[aid].any():
            raise LeakError("a drawn audit image was trained on")
        if is_audit[aid].any():
            raise LeakError("an image was drawn into two audit sets")
        is_audit[aid] = True
        audits[t] = (np.packbits(C.b1(d["X"][aid]).reshape(len(aid), -1) >= 128, axis=1),
                     d["Y"][aid].astype(np.uint8), aid.astype(np.uint32))
        for j in sorted(audits):
            px, ya, _ = audits[j]
            xa = (np.unpackbits(px, axis=1)[:, :784].reshape(-1, 28, 28) * 255).astype(np.uint8)
            ok = predict(xa) == ya
            log[k_floor] = np.packbits(ok)
            counts[k_floor] = int(ok.sum())
            k_floor += 1
        acc.append([float((predict(C.b1(d["Xt"][d["test"][j]])) == d["Yt"][d["test"][j]]).mean())
                    for j in range(T)])
        ver.append([float((predict(C.b1(d["X"][parts[j]["verif"]])) == d["Y"][parts[j]["verif"]]).mean())
                    if j <= t else None for j in range(T)])

    # --- bytes: held never above charged ---------------------------------------------------
    held = {"replay": int(bx.nbytes + by.nbytes + bid.nbytes),
            "audit": int(sum(x.nbytes + y.nbytes + i.nbytes for x, y, i in audits.values())),
            "log": int(log.nbytes), "counts": int(counts.nbytes)}
    charged = {"replay": lay["slot_bytes_total"], "audit": lay["audit_bytes"], "log": lay["log_bytes"],
               "counts": lay["count_bytes"]}
    for k_, h in held.items():
        if h > charged[k_]:
            raise RuntimeError(f"{k_}: {h} bytes held, {charged[k_]} charged")
    if sum(charged.values()) > budget:
        raise RuntimeError("over budget")
    if trained[np.concatenate([parts[j]["verif"] for j in range(T)])].any():
        raise LeakError("a verification image was trained on")

    order = [(t, j) for t in range(T) for j in range(t + 1)]
    count_rec = [{"after_task": t, "task": j, "correct": int(counts[k])} for k, (t, j) in enumerate(order)]
    final = {j: int(counts[order.index((T - 1, j))]) for j in range(T)}
    floors = [C.cp_lower(final[j], A, C.DELTA_OURS) for j in range(T)]
    res = {
        "arm": tag, "seed": a.seed, "smoke": bool(a.smoke), "budget": budget, "layout": lay,
        "bytes_held": held, "bytes_charged": charged, "n_params": nP, "audit_per_task": A,
        "delta_each": C.DELTA_OURS, "counts": count_rec, "final_floors": floors,
        "F1": 100 * float(np.mean(floors[:-1])),
        "acc_matrix_test": acc, "verif_matrix": ver,
        "final_old_acc_test": 100 * float(np.mean(acc[-1][:-1])),
        "final_mean_acc_test": 100 * float(np.mean(acc[-1])),
        "validity_test_violations": int(sum(floors[j] > acc[-1][j] for j in range(T - 1))),
        "validity_verif_violations": int(sum(floors[j] > ver[-1][j] for j in range(T - 1))),
        "task_labels": d["labels"], "replay_filled": int(filled),
        "code_sha256": C.code_hash(), "psmu_commit": C.repo_commit(a.repo),
        "torch": torch.__version__, "wall_seconds": time.time() - t0,
    }
    C.write_json(path, res)
    print(tag, a.seed, "done", round(res["wall_seconds"]), "s", flush=True)


if __name__ == "__main__":
    main()
