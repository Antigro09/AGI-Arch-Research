"""Phase 3 arms C0 and C1 through one runner.

C0 = the CoP2L authors' run (their CoP2L_dino class, hyperparameters and main loop, patches P0
and P1), here so that patch P2 (cached features) can be applied to it. C0 without --cached is
the authors' own script and is run by run_gate.sh, not by this file.

C1: the CoP2L authors' learner (their CoP2L_dino class and hyperparameters,
patched code from patch_cop2l.py) with its certificate replaced by our write-only audit, paid
inside the same byte budget (PREREG_PHASE3_DRAFT.md, section 4, patch P3).

What differs from the authors' run (C0), and nothing else:
  1. The stream is CIFAR-100 train minus the held-out images of the role (Phase 1 split, seed
     20261211): dev trains on 405 per class and audits on the 45-per-class val split;
     confirmatory trains on 450 per class and audits on the 50-per-class audit pool.
  2. Matched inference: every DINO output the learner sees (training, buffer, its own bound,
     test) passes through an int4 quantiser fitted once on task 1's training features, so the
     audit codes give the deployed system's own answers.
  3. The raw-image replay buffer holds what is left of the budget after the audit codes and
     the quantiser tables (common3.c1_plan): 1,684 images (confirmatory) or 1,716 (dev),
     instead of 2,000.
  4. After each task, the held-out images of every task seen so far are scored from their
     stored codes. Nothing in training reads these outcomes. Floors: floors.score (one-sided
     Clopper-Pearson at 0.05/55, audit = first `a` of a seeded permutation).
The main loop mirrors the authors' benchmark script: criterion weight 25 on previously seen
classes from task 2 on, train, then (confirmatory only) evaluate on the test stream so far.
In the dev role the test file is not read.

Patch P2 (--cached): the DINO ViT-S/8 features of every image are read from encoders3's cache
(the authors' input path, computed once) and the learner's encoder is the identity (C0) or
the int4 encode-decode (C1). The encoder is frozen and their transform has no augmentation,
so this changes nothing but run time, up to float rounding. Used only after the equivalence
check of section 3 (cached C0 seed 40 vs the gate's uncached seed 40) passes.

Run with the CoP2L environment (.venv-cop2l), from anywhere:
  python continual/phase3/run_cop2l.py --arm C1 --cached --code .local-cop2l/code --seed 40 --role dev
"""
from __future__ import annotations

import argparse
import copy
import json
import os
import sys
import time

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))
import common3  # noqa: E402
import floors  # noqa: E402
from representations import Quantizer  # noqa: E402


class FeatureSet(torch.utils.data.Dataset):
    """Cached features in place of images (patch P2); `targets` as torchvision keeps them."""

    def __init__(self, feats: np.ndarray, targets):
        self.data = torch.as_tensor(np.ascontiguousarray(feats), dtype=torch.float32)
        self.targets = [int(t) for t in targets]

    def __len__(self):
        return len(self.targets)

    def __getitem__(self, i):
        return self.data[i], self.targets[i]


class QuantDino(torch.nn.Module):
    """DINO followed by int4 encode-decode: what the deployed system computes."""

    def __init__(self, base, q):
        super().__init__()
        self.base, self.q = base, q

    def forward(self, x):
        return self.q.decode(self.q.encode(self.base(x).float())).float()


def git_rev() -> str:
    import subprocess

    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=HERE, text=True).strip()
    except Exception:
        return "unknown"


@torch.no_grad()
def features(net, data_hwc: np.ndarray, dev, batch: int = 500) -> torch.Tensor:
    from PIL import Image

    tf = common3.dino_transform()
    out = []
    for s in range(0, len(data_hwc), batch):
        xb = torch.stack([tf(Image.fromarray(im)) for im in data_hwc[s:s + batch]]).to(dev)
        out.append(net(xb).float().cpu())
    return torch.cat(out)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--arm", required=True, choices=["C0", "C1"])
    ap.add_argument("--cached", action="store_true", help="patch P2: cached DINO features")
    ap.add_argument("--code", required=True, help="patched CoP2L code directory (patch_cop2l.py --out)")
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="dev", choices=["dev", "confirmatory"])
    ap.add_argument("--budget-bytes", type=int, default=common3.BUDGET_LARGE, choices=[common3.BUDGET_LARGE])
    ap.add_argument("--device", default="mps")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase3"))
    a = ap.parse_args(argv)
    common3.check_seed(a.seed, a.role)
    if a.arm == "C0" and not a.cached:
        raise SystemExit("uncached C0 is the authors' script (run_gate.sh)")
    code = os.path.abspath(a.code)
    if not os.path.exists(os.path.join(code, "PHASE3_PATCHED")):
        raise SystemExit(f"{code} is not patched code from patch_cop2l.py")
    sys.path.insert(0, code)
    from torch.nn import CrossEntropyLoss
    from torch.optim import SGD
    from avalanche.benchmarks import nc_benchmark
    from avalanche.benchmarks.datasets.external_datasets.cifar import get_cifar100_dataset
    from avalanche.evaluation.metrics import accuracy_metrics, forgetting_metrics, loss_metrics
    from avalanche.logging import InteractiveLogger
    from avalanche.models import SimpleMLP
    from avalanche.training.plugins import EvaluationPlugin
    from avalanche.training.storage_policy import ClassBalancedBuffer
    from avalanche_benchmark_utils.utils import set_seed
    from algorithms.CoP2L_algorithm import CoP2L_dino, ReplayCoP2LPlugin

    T, CPT, NC = common3.T, common3.CPT, common3.NC
    t0 = time.time()
    dev = torch.device(a.device if a.device != "mps" or torch.backends.mps.is_available() else "cpu")

    if a.cached:
        import encoders3

        with np.load(encoders3.cache_path(a.data_root)) as z:
            Ftr, Fte, ytr_c, yte_c = z["train"], z["test"], z["y_train"], z["y_test"]
        tr, te = FeatureSet(Ftr, ytr_c), FeatureSet(Fte, yte_c)
    else:
        tr, te = get_cifar100_dataset(None)
    ytr = np.asarray(tr.targets)
    label_check = "not checked (Phase 1 archive absent)"
    try:
        import data_c100

        _, y_ours, _, _ = data_c100.load_cifar100(a.data_root)
        if not np.array_equal(y_ours, ytr):
            raise SystemExit("torchvision CIFAR-100 train order differs from the Phase 1 archive; roles would differ")
        label_check = "torchvision train labels == Phase 1 archive labels"
    except FileNotFoundError:
        pass
    if a.arm == "C1":
        tr_idx, ho_idx = common3.roles(ytr, a.role)
        ho_task = [ho_idx[ytr[ho_idx] // CPT == t] for t in range(T)]
        n_ho = min(len(i) for i in ho_task)
        plan = common3.c1_plan(a.budget_bytes, n_ho)
        n_audit = plan["audit_per_task"]
        if n_audit != n_ho and a.role == "confirmatory":
            raise SystemExit("confirmatory audit must use the whole pool")
    else:  # as published: the whole training file, 2,000 raw images
        tr_idx, ho_task, n_ho, n_audit = np.arange(len(ytr)), [], 0, 0
        plan = {"mem_size": 2000, "charged_bytes_declared": 2000 * (common3.IMAGE_BYTES + common3.LABEL_BYTES)}

    set_seed(a.seed)
    # The authors' cop2l_dino_run, CIFAR-100 values (patch P0), buffer from the byte plan.
    model = SimpleMLP(num_classes=NC, input_size=common3.DINO_DIM)
    optimizer = SGD(model.parameters(), momentum=0.9, lr=0.001)
    evaluator = EvaluationPlugin(
        accuracy_metrics(epoch=True, stream=True, experience=True),
        loss_metrics(epoch=True, stream=True),
        forgetting_metrics(experience=True, stream=True),
        loggers=[InteractiveLogger()],
    )
    storage_policy = ClassBalancedBuffer(plan["mem_size"], adaptive_size=True)
    plugins = [ReplayCoP2LPlugin(plan["mem_size"], storage_policy=storage_policy)]
    strat = CoP2L_dino(
        model=model, optimizer=optimizer, criterion=CrossEntropyLoss(), train_mb_size=256, k_add=4,
        num_exp=T, dino_type="vit", task_incremental=False, train_epochs=2, eval_mb_size=64,
        evaluator=evaluator, plugins=plugins, device=dev,
    )
    base = torch.nn.Identity() if a.cached else strat.dino
    feat = (lambda idx: tr.data[idx]) if a.cached else (lambda idx: features(base, tr.data[idx], dev))

    q, codes, ho_y = None, [], []
    if a.arm == "C1":
        # Quantiser: fitted once on task 1's training features of this role, then frozen.
        first = tr_idx[ytr[tr_idx] < CPT]
        q = Quantizer("int4", common3.DINO_DIM)
        q.fit(feat(first))
        # Audit codes: written once per task, never read by training.
        codes = [q.encode(feat(i)) for i in ho_task]
        ho_y = [torch.as_tensor(ytr[i], dtype=torch.long) for i in ho_task]
        strat.dino = QuantDino(base, q).to(dev)
    else:
        strat.dino = base.to(dev)

    trs = copy.copy(tr)  # C1: the stream without the held-out images
    trs.data = tr.data[tr_idx]
    trs.targets = [int(ytr[i]) for i in tr_idx]
    tf = None if a.cached else common3.dino_transform()
    scenario = nc_benchmark(
        train_dataset=trs, test_dataset=te, n_experiences=T, task_labels=False, seed=a.seed,
        fixed_class_order=list(range(NC)), shuffle=True, class_ids_from_zero_in_each_exp=False,
        train_transform=tf, eval_transform=tf,
    )

    correct, task_time, acc_ho = {}, [], np.full((T, T), np.nan)
    acc_te = np.full((T, T), np.nan)
    for t, experience in enumerate(scenario.train_stream):
        start = time.time()
        weight_ = torch.ones(NC)
        if t > 0:
            weight_[strat.classes_seen] = 25.0
        strat.adjust_criterion_weights(weight_)
        strat.train(experience, eval_streams=[])
        task_time.append(time.time() - start)
        net = strat.model
        was_training = net.training
        net.eval()
        with torch.no_grad():
            for j in range(t + 1 if a.arm == "C1" else 0):
                pred = net(q.decode(codes[j]).float().to(dev)).argmax(1).cpu()
                hit = (pred == ho_y[j]).numpy()
                correct[f"after{t}_task{j}"] = hit
                acc_ho[t, j] = hit.mean()
        net.train(was_training)
        if a.role == "confirmatory" or a.arm == "C0":  # C0 as published scores the test file every task
            r = strat.eval(scenario.test_stream[: t + 1])
            strat.log_results[f"task_{t}"] = r
            for j in range(t + 1):
                acc_te[t, j] = r[f"Top1_Acc_Exp/eval_phase/test_stream/Task000/Exp{j:03d}"]

    res = {
        "phase": 3, "arm": a.arm, "cached_features": a.cached, "seed": a.seed, "role": a.role, "budget_bytes": a.budget_bytes,
        "plan": plan, "label_check": label_check, "device": str(dev), "torch": torch.__version__,
        "git_rev": git_rev(), "wall_seconds": time.time() - t0, "task_seconds": task_time,
        "train_per_class": int(len(tr_idx) // NC), "heldout_per_task": n_ho,
        "acc_heldout": acc_ho.tolist(), "acc_test": acc_te.tolist() if not np.isnan(acc_te[T - 1]).all() else None,
        "faa_heldout": float(100 * np.mean(acc_ho[T - 1])) if a.arm == "C1" else None,
        "faa_test": float(100 * np.mean(acc_te[T - 1])) if not np.isnan(acc_te[T - 1]).all() else None,
        "floors": floors.score(correct, a.seed, n_audit, T) if a.arm == "C1" else None,
        "cop2l_log": json.loads(json.dumps(strat.log_results, default=float)),
    }
    sub = os.path.join(a.out, f"{a.arm}{'c' if a.cached else ''}_{a.role}")
    os.makedirs(sub, exist_ok=True)
    with open(os.path.join(sub, f"{a.arm.lower()}_s{a.seed}.json"), "w") as f:
        json.dump(res, f, indent=1)
    msg = f"F1 {res['floors']['F1']:.2f}  " if res["floors"] else ""
    print(f"{a.arm} seed {a.seed}: {msg}FAA(test) {res['faa_test']}  mem {plan['mem_size']}  a {n_audit}"
          f"  {res['wall_seconds'] / 60:.0f} min", flush=True)


if __name__ == "__main__":
    main()
