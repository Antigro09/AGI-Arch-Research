"""Run one Phase 1 baseline: one (method, buffer, seed) on Split CIFAR-100.

Gate G0 (README.md): reproduce DER++ and ER-ACE under the X-DER / Mammoth protocol:

    python continual/phase1/run.py --method derpp --buffer 500 --seed 0 --role protocol
    python continual/phase1/run.py --method er_ace --buffer 2000 --seed 0 --role protocol

Hyperparameters default to the X-DER paper's chosen values for Split CIFAR-100 (appendix
E-B, the bold entries; identical to Mammoth's utils/best_args.py), and every run writes
them into its JSON. Seeds 0 to 99 are dev seeds; higher seeds are refused unless
PREREG_PHASE1.md is LOCKED.
"""
from __future__ import annotations

import argparse
import json
import os
import platform
import subprocess
import sys
import time

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import data_c100  # noqa: E402
import floors  # noqa: E402
from budget import IMAGE_BYTES, LABEL_BYTES, Ledger, param_bytes  # noqa: E402
from methods import Learner, ReservoirBuffer, evaluate  # noqa: E402
from model import n_params, resnet18_cifar  # noqa: E402
from representations import ImageRep  # noqa: E402

# X-DER appendix E-B, Split CIFAR-100, chosen (bold) values; Mammoth best_args agrees.
BEST = {
    "sgd": {"lr": 0.03, "optim_mom": 0.0, "optim_wd": 0.0},
    "joint": {"lr": 0.03, "optim_mom": 0.0, "optim_wd": 0.0},
    "er": {"lr": 0.1, "optim_mom": 0.0, "optim_wd": 0.0},
    "derpp": {"lr": 0.03, "optim_mom": 0.0, "optim_wd": 0.0, "alpha": 0.1, "beta": 0.5},
    "er_ace": {"lr": 0.03, "optim_mom": 0.0, "optim_wd": 0.0},
}
# Published targets: X-DER (Boschini et al., TPAMI 2022, arXiv 2201.00766) Table I,
# Split CIFAR-100, 10 tasks, ResNet-18, 50 epochs, class-IL final average accuracy (%).
PUBLISHED = {
    ("sgd", 0): 9.43,
    ("joint", 0): 70.44,
    ("er", 500): 22.10, ("er", 2000): 38.58,
    ("derpp", 500): 38.25, ("derpp", 2000): 53.63,
    ("er_ace", 500): 38.75, ("er_ace", 2000): 49.72,
}
PROTOCOL = {"n_epochs": 50, "batch_size": 32, "minibatch_size": 32, "lr_milestones": [35, 45], "lr_gamma": 0.1}
DEV_SEED_MAX = 99


def git_rev() -> str:
    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=HERE, text=True).strip()
    except Exception:
        return "unknown"


def pick_device(name: str):
    if name == "mps" and not torch.backends.mps.is_available():
        raise RuntimeError("MPS requested but not available")
    return torch.device(name)


def synthetic_tasks(n_per_class: int, n_eval_per_class: int, seed: int, with_audit: bool = False):
    """Random-pixel stand-in with the real shapes, for smoke tests only."""
    rng = np.random.default_rng(seed)
    tasks = []
    for t in range(data_c100.N_TASKS):
        cls = data_c100.task_classes(t)
        y = np.repeat(np.array(cls), n_per_class)
        ye = np.repeat(np.array(cls), n_eval_per_class)
        x = rng.integers(0, 256, (len(y), 3072), dtype=np.uint8)
        xe = rng.integers(0, 256, (len(ye), 3072), dtype=np.uint8)
        task = data_c100.C100Task(t, cls, x, y, np.arange(len(y)), xe, ye)
        if with_audit:
            task.y_audit = np.repeat(np.array(cls), n_eval_per_class)
            task.x_audit = rng.integers(0, 256, (len(task.y_audit), 3072), dtype=np.uint8)
        tasks.append(task)
    return tasks


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--method", required=True, choices=sorted(BEST))
    ap.add_argument("--buffer", type=int, default=0, help="examples (Mammoth convention)")
    ap.add_argument("--seed", type=int, required=True)
    ap.add_argument("--role", default="protocol", choices=["protocol", "dev", "dev_test", "confirmatory"])
    ap.add_argument("--device", default="mps")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "..", "results", "phase1"))
    ap.add_argument("--n-epochs", type=int, default=PROTOCOL["n_epochs"])
    ap.add_argument("--cosine-head", action="store_true", help="ER-ACE head of the original code")
    ap.add_argument("--synthetic", action="store_true", help="smoke test on random pixels")
    ap.add_argument("--max-steps-per-task", type=int, default=0, help="smoke tests only")
    ap.add_argument("--tag", default="")
    ap.add_argument("--budget-bytes", type=int, default=0,
                    help="byte budget for buffer plus audit; sets --buffer from the ledger's item sizes")
    ap.add_argument("--audit-per-task", type=int, default=0,
                    help="raw audit images per task, reserved for all tasks from the start, never trained on")
    ap.add_argument("--save-correct", action="store_true",
                    help="save per-example outcomes on the eval sets after every task (.npz)")
    for k in ("lr", "optim_mom", "optim_wd", "alpha", "beta"):
        ap.add_argument(f"--{k}", type=float, default=None)
    a = ap.parse_args(argv)

    if a.seed > DEV_SEED_MAX and not data_c100.prereg_locked():
        raise SystemExit(f"seed {a.seed} is held out; PREREG_PHASE1.md is not LOCKED")
    audit_bytes = data_c100.N_TASKS * a.audit_per_task * (IMAGE_BYTES + LABEL_BYTES)
    if a.budget_bytes:
        if a.buffer:
            raise SystemExit("give --buffer or --budget-bytes, not both")
        per_item = IMAGE_BYTES + LABEL_BYTES + (400 if a.method == "derpp" else 0)
        a.buffer = max(0, (a.budget_bytes - audit_bytes - 8) // per_item)
    elif a.audit_per_task:
        raise SystemExit("--audit-per-task needs --budget-bytes")
    if a.method in ("er", "derpp", "er_ace") and a.buffer <= 0:
        raise SystemExit("replay methods need --buffer > 0")
    cfg = dict(BEST[a.method])
    for k in ("lr", "optim_mom", "optim_wd", "alpha", "beta"):
        if getattr(a, k) is not None:
            cfg[k] = getattr(a, k)
    cfg.update(PROTOCOL)
    cfg["n_epochs"] = a.n_epochs
    smoke = a.synthetic or a.max_steps_per_task > 0

    torch.manual_seed(a.seed)
    np.random.seed(a.seed)
    dev = pick_device(a.device)
    conf = a.role == "confirmatory"
    if conf and a.save_correct:
        raise SystemExit("--save-correct is for dev; the confirmatory role saves audit outcomes itself")
    tasks = synthetic_tasks(20, 5, a.seed, with_audit=conf) if a.synthetic else data_c100.load(a.data_root, a.role)
    to_dev = lambda arr, dt=None: torch.as_tensor(arr, device=dev) if dt is None else torch.as_tensor(arr, dtype=dt, device=dev)  # noqa: E731
    tr = [(to_dev(t.x_train), to_dev(t.y_train, torch.long)) for t in tasks]
    ev = [(to_dev(t.x_eval), to_dev(t.y_eval, torch.long)) for t in tasks]
    # confirmatory, audited arm only: the audit pool, never trained on, read for outcomes only
    aud = [(to_dev(t.x_audit), to_dev(t.y_audit, torch.long)) for t in tasks] if conf and a.audit_per_task else None

    net = resnet18_cifar(100, cosine_head=a.cosine_head).to(dev)
    rep = ImageRep(a.seed, dev)
    buf = ReservoirBuffer(a.buffer, a.seed, dev) if a.method in ("er", "derpp", "er_ace") else None
    learner = Learner(a.method, net, rep, cfg, buf, 100)
    batch_rng = np.random.default_rng([a.seed, 3])

    T = data_c100.N_TASKS
    acc = np.full((T, T), np.nan)
    acc_full = np.full((T, T), np.nan)
    acc_til = np.full((T, T), np.nan)
    t0 = time.time()
    task_times = []
    correct = {}
    phases = [list(range(T))] if a.method == "joint" else [[t] for t in range(T)]
    steps = 0
    for ph in phases:
        ts = time.time()
        learner.begin_task(ph[0])
        x = torch.cat([tr[t][0] for t in ph])
        y = torch.cat([tr[t][1] for t in ph])
        opt = torch.optim.SGD(net.parameters(), lr=cfg["lr"], momentum=cfg["optim_mom"], weight_decay=cfg["optim_wd"])
        sched = torch.optim.lr_scheduler.MultiStepLR(opt, cfg["lr_milestones"], cfg["lr_gamma"])
        net.train()
        for ep in range(cfg["n_epochs"]):
            perm = torch.as_tensor(batch_rng.permutation(len(y)), device=dev)
            for s in range(0, len(y), cfg["batch_size"]):
                idx = perm[s:s + cfg["batch_size"]]
                learner.observe(opt, x[idx], y[idx])
                steps += 1
                if a.max_steps_per_task and (s // cfg["batch_size"] + 1) >= a.max_steps_per_task:
                    break
            sched.step()
            if a.max_steps_per_task:
                break
        k = ph[-1] + 1
        co = {} if a.save_correct else None
        cil, full, til = evaluate(net, rep, ev, k, data_c100.CLASSES_PER_TASK, correct_out=co)
        if co is not None:
            for j, parts in co.items():
                correct[f"after{ph[-1]}_task{j}"] = np.concatenate(parts)
        if aud is not None:
            ca = {}
            evaluate(net, rep, aud, k, data_c100.CLASSES_PER_TASK, correct_out=ca)
            for j, parts in ca.items():
                correct[f"after{ph[-1]}_task{j}"] = np.concatenate(parts)
        row = ph[-1]
        acc[row, :k], acc_full[row, :k], acc_til[row, :k] = cil, full, til
        task_times.append(time.time() - ts)
        print(f"[{a.method} M={a.buffer} s={a.seed}] after task {row}: CIL {100*np.mean(cil):.2f}  "
              f"({task_times[-1]:.0f}s)", flush=True)
    if dev.type == "mps":
        torch.mps.synchronize()
    wall = time.time() - t0

    final = acc[T - 1]
    faa = float(100 * np.mean(final))
    forgetting = float(100 * np.mean([np.nanmax(acc[:T - 1, j]) - final[j] for j in range(T - 1)])) if a.method != "joint" else None

    led = Ledger()
    if buf is not None:
        led.add_items("buffer_images", buf.capacity, rep.bytes_per_item())
        led.add_items("buffer_labels", buf.capacity, LABEL_BYTES)
        if a.method == "derpp":
            led.add_items("buffer_logits_fp32", buf.capacity, 4 * 100)
        led.add_fixed("reservoir_counter_int64", 8)
    if a.audit_per_task:
        led.add_items("audit_images", data_c100.N_TASKS * a.audit_per_task, IMAGE_BYTES)
        led.add_items("audit_labels", data_c100.N_TASKS * a.audit_per_task, LABEL_BYTES)
    led.report("trainable_model_fp32", param_bytes(net))
    if a.budget_bytes and led.charged() > a.budget_bytes:
        raise RuntimeError(f"ledger {led.charged()} exceeds the budget {a.budget_bytes}")

    key = (a.method, a.buffer if a.method in ("er", "derpp", "er_ace") else 0)
    res = {
        "phase": 1,
        "gate": "G0" if a.role == "protocol" else None,
        "smoke": smoke,
        "synthetic": a.synthetic,
        "method": a.method,
        "buffer_examples": a.buffer,
        "budget_bytes": a.budget_bytes,
        "audit_per_task": a.audit_per_task,
        "seed": a.seed,
        "role": a.role,
        "cosine_head": a.cosine_head,
        "cfg": cfg,
        "device": str(dev),
        "torch": torch.__version__,
        "python": platform.python_version(),
        "machine": platform.machine(),
        "git_rev": git_rev(),
        "n_params": n_params(net),
        "steps": steps,
        "wall_seconds": wall,
        "task_seconds": task_times,
        "acc_cil": acc.tolist(),
        "acc_cil_full_head": acc_full.tolist(),
        "acc_til": acc_til.tolist(),
        "faa_cil": faa,
        "faa_cil_full_head": float(100 * np.mean(acc_full[T - 1])),
        "faa_til": float(100 * np.mean(acc_til[T - 1])),
        "forgetting_cil": forgetting,
        "published_faa": PUBLISHED.get(key),
        "ledger": led.to_dict(),
        "floors": floors.score(correct, a.seed, a.audit_per_task, T) if aud is not None else None,
    }
    sub = "smoke" if smoke else a.role
    os.makedirs(os.path.join(a.out, sub), exist_ok=True)
    name = f"{a.method}{'_cos' if a.cosine_head else ''}_m{a.buffer}{f'_B{a.budget_bytes}_a{a.audit_per_task}' if a.budget_bytes else ''}_s{a.seed}{('_' + a.tag) if a.tag else ''}.json"
    path = os.path.join(a.out, sub, name)
    if a.save_correct or aud is not None:
        np.savez_compressed(path[:-5] + "_correct.npz", **correct)
    with open(path, "w") as f:
        json.dump(res, f, indent=1)
    print(f"FAA {faa:.2f} (published {res['published_faa']})  wall {wall/60:.1f} min  -> {path}")
    return res


if __name__ == "__main__":
    main()
