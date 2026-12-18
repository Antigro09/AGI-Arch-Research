"""Phase 4 arms C0 / C1 (DINO) and C0p / C1p (Places365 control), cached features only (patch P2).

This is ../phase3/run_cop2l.py's cached path on Split Tiny ImageNet in 40 tasks of 5 classes,
with these changes and nothing else:
  1. Data: Phase 4's feature caches (encoders4.cache_path), Phase 2's roles (seed 20261214) on
     Phase 2 labels, and the learner sees Avalanche's labels (common4.to-avalanche map), so task t
     is Avalanche classes 5t..5t+4 exactly as in the authors' run with patch P0-T.
  2. Bytes: a raw Tiny image is 12,288 + 1 B; C0 declares 2,000 of them (24,578,000 B); C1's
     plan is common4.c1_plan at the encoder's dimension.
  3. `--encoder places365`: the control encoder (512-d); SimpleMLP's input size follows.
  4. Floors: 40 tasks, so floors.score uses 0.05/820.
The CoP2L learner, hyperparameters, criterion weights, buffer policy and main loop are the
authors' (CoP2L_dino from the patched code), as in Phase 3. The uncached C0 is the authors'
own script (run_uncached_spot.sh).

  python continual/phase4/run_cop2l4.py --arm C1 --encoder dino --code .local-cop2l-tiny/code --seed 60 --role dev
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
import common4  # noqa: E402
import encoders4  # noqa: E402
import floors  # noqa: E402
from representations import Quantizer  # noqa: E402
from run_cop2l import FeatureSet, git_rev  # noqa: E402  (Phase 3, on the path through common4)


def out_dir(out: str, arm: str, encoder: str, role: str) -> str:
    tag = "c" if encoder == "dino" else "p"
    return os.path.join(out, f"{arm}{tag}_{role}")


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--arm", required=True, choices=["C0", "C1"])
    ap.add_argument("--encoder", default="dino", choices=sorted(common4.ENCODERS))
    ap.add_argument("--code", required=True, help="patched CoP2L code directory (patch_tiny.py --out)")
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="dev", choices=["dev", "confirmatory"])
    ap.add_argument("--device", default="cpu")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase4"))
    ap.add_argument("--wnids", default=None, help="tests only: wnids in file order, comma-separated")
    a = ap.parse_args(argv)
    common4.check_seed(a.seed, a.role)
    code = os.path.abspath(a.code)
    if not os.path.exists(os.path.join(code, "PHASE4_PATCHED")):
        raise SystemExit(f"{code} is not patched code from patch_tiny.py")
    sys.path.insert(0, code)
    from torch.nn import CrossEntropyLoss
    from torch.optim import SGD
    from avalanche.benchmarks import nc_benchmark
    from avalanche.evaluation.metrics import accuracy_metrics, forgetting_metrics, loss_metrics
    from avalanche.logging import InteractiveLogger
    from avalanche.models import SimpleMLP
    from avalanche.training.plugins import EvaluationPlugin
    from avalanche.training.storage_policy import ClassBalancedBuffer
    from avalanche_benchmark_utils.utils import set_seed
    from algorithms.CoP2L_algorithm import CoP2L_dino, ReplayCoP2LPlugin

    T, CPT, NC = common4.T, common4.CPT, common4.NC
    dim = common4.ENCODERS[a.encoder]
    t0 = time.time()
    dev = torch.device(a.device if a.device != "mps" or torch.backends.mps.is_available() else "cpu")

    with np.load(encoders4.cache_path(a.data_root, a.encoder)) as z:
        Ftr, Fte, y2tr, y2te = z["train"], z["test"], z["y_train"], z["y_test"]
    if Ftr.shape[1] != dim:
        raise SystemExit(f"{a.encoder} cache has dimension {Ftr.shape[1]}, expected {dim}")
    wn = a.wnids.split(",") if a.wnids else common4.wnids_file_order(a.data_root)
    amap = common4.avalanche_map(wn)
    ytr, yte = amap[y2tr], amap[y2te]  # what the learner sees
    tr, te = FeatureSet(Ftr, ytr), FeatureSet(Fte, yte)

    if a.arm == "C1":
        tr_idx, ho_idx = common4.roles(y2tr, a.role)  # roles on Phase 2 labels
        ho_task = [ho_idx[ytr[ho_idx] // CPT == t] for t in range(T)]
        n_ho = min(len(i) for i in ho_task)
        plan = common4.c1_plan(common4.BUDGET_C, n_ho, dim)
        n_audit = plan["audit_per_task"]
        if n_audit != n_ho and a.role == "confirmatory":
            raise SystemExit("confirmatory audit must use the whole pool")
    else:  # as published: the whole training file, 2,000 raw images
        tr_idx, ho_task, n_ho, n_audit = np.arange(len(ytr)), [], 0, 0
        plan = {"mem_size": common4.COP2L_MEM, "charged_bytes_declared": common4.BUDGET_C}

    set_seed(a.seed)
    # The authors' cop2l_dino_run, Tiny values (patch P0-T), buffer from the byte plan.
    model = SimpleMLP(num_classes=NC, input_size=dim)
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
    base = torch.nn.Identity()

    q, codes, ho_y = None, [], []
    if a.arm == "C1":
        from run_cop2l import QuantDino

        first = tr_idx[ytr[tr_idx] < CPT]
        q = Quantizer("int4", dim)
        q.fit(tr.data[first])
        codes = [q.encode(tr.data[i]) for i in ho_task]
        ho_y = [torch.as_tensor(ytr[i], dtype=torch.long) for i in ho_task]
        strat.dino = QuantDino(base, q).to(dev)
    else:
        strat.dino = base.to(dev)

    trs = copy.copy(tr)
    trs.data = tr.data[tr_idx]
    trs.targets = [int(ytr[i]) for i in tr_idx]
    scenario = nc_benchmark(
        train_dataset=trs, test_dataset=te, n_experiences=T, task_labels=False, seed=a.seed,
        fixed_class_order=list(range(NC)), shuffle=True, class_ids_from_zero_in_each_exp=False,
        train_transform=None, eval_transform=None,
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
        print(f"task {t} done {time.time() - start:.0f}s", flush=True)

    res = {
        "phase": 4, "arm": a.arm, "encoder": a.encoder, "cached_features": True, "seed": a.seed, "role": a.role,
        "budget_bytes": common4.BUDGET_C, "plan": plan, "device": str(dev), "torch": torch.__version__,
        "git_rev": git_rev(), "wall_seconds": time.time() - t0, "task_seconds": task_time,
        "train_per_class": int(len(tr_idx) // NC), "heldout_per_task": n_ho,
        "acc_heldout": acc_ho.tolist(), "acc_test": acc_te.tolist() if not np.isnan(acc_te[T - 1]).all() else None,
        "faa_heldout": float(100 * np.mean(acc_ho[T - 1])) if a.arm == "C1" else None,
        "faa_test": float(100 * np.mean(acc_te[T - 1])) if not np.isnan(acc_te[T - 1]).all() else None,
        "floors": floors.score(correct, a.seed, n_audit, T) if a.arm == "C1" else None,
        "cop2l_log": json.loads(json.dumps(strat.log_results, default=float)),
    }
    sub = out_dir(a.out, a.arm, a.encoder, a.role)
    os.makedirs(sub, exist_ok=True)
    with open(os.path.join(sub, f"{a.arm.lower()}_s{a.seed}.json"), "w") as f:
        json.dump(res, f, indent=1)
    msg = f"F1 {res['floors']['F1']:.2f}  " if res["floors"] else ""
    print(f"{a.arm}/{a.encoder} seed {a.seed}: {msg}FAA(test) {res['faa_test']}  mem {plan['mem_size']}  a {n_audit}"
          f"  {res['wall_seconds'] / 60:.0f} min", flush=True)


if __name__ == "__main__":
    main()
