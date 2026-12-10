"""Run the authors' code of "Provably Safe Model Updates" (arXiv 2512.01899) on its own
Split-MNIST class-incremental setting, without its online logging.

The authors' repository (github.com/leoelm/ProvablySafeModelUpdates, MIT, commit 1aa3f5a)
is not copied here. Clone it and pass its path. This driver repeats, step for step, the
`config["ours"]` branch of its `src/helpers/WandbWrapper.py` for `IntervalTrainer`, with the
configuration of its `scripts/run_mnist_cil.py` (configs/IntervalTrainer.py, MNIST), and
writes what that branch would have logged. Nothing of the method is changed. The only
differences: no wandb, and the device is a flag (the script hard-codes cuda).

    cd <dir with ./data holding torchvision MNIST>
    python run_psmu_mnist_cil.py --repo <clone> --seeds 0 1 2 3 4 --out <dir>

Paper target (its Fig. 3, class-IL, no buffer, "PGD w/ LID"; read from the figure's vector
file in round 4): mean accuracy over tasks seen after tasks 1..5 = 0.991, 0.674, 0.463,
0.346, 0.277; certificate = 0.878, 0.595, 0.410, 0.308, 0.248.
"""
import argparse
import json
import os
import sys
import time

ap = argparse.ArgumentParser()
ap.add_argument("--repo", required=True)
ap.add_argument("--seeds", type=int, nargs="+", default=[0, 1, 2, 3, 4])
ap.add_argument("--device", default="cpu")
ap.add_argument("--out", required=True)
a = ap.parse_args()
sys.path.insert(0, os.path.abspath(a.repo))

import numpy as np  # noqa: E402
import torch  # noqa: E402
from configs import MNIST_IT_CONFIG as C  # noqa: E402
from src.data_utils import get_mnist_tasks  # noqa: E402
from src.models import get_mnist_model  # noqa: E402
from src.regulariser import L2Regulariser, MultiRegulariser, UnbiasRegulariser  # noqa: E402
from src.trainer import IntervalTrainer  # noqa: E402
from src.utils.general import set_seed  # noqa: E402

os.makedirs(a.out, exist_ok=True)
for seed in a.seeds:
    path = os.path.join(a.out, f"psmu_mnist_cil_s{seed}.json")
    if os.path.exists(path):
        continue
    t0 = time.time()
    set_seed(seed)
    train_tasks, val_tasks, test_tasks = get_mnist_tasks(seed=seed)
    model = get_mnist_model(seed=seed, device=a.device)
    set_seed(seed)  # WandbTrainerWrapper.__init__
    unbias_domain = [torch.zeros(1, 1, 28, 28, device=a.device), torch.ones(1, 1, 28, 28, device=a.device)]
    reg = MultiRegulariser([
        UnbiasRegulariser(lmbd=C["unbias_lambda"], unbias_domain=unbias_domain),
        L2Regulariser(lmbd=C["l2_lambda"]),
    ])
    trainer = IntervalTrainer(
        model=model, domain_map_fn=None, seed=seed, paradigm="CIL",
        projection_strategy=C["projection_strategy"], n_certificate_samples=C["n_certificate_samples"],
        min_acc_limit=C["min_acc_limit"], min_acc_increment=C["min_acc_increment"],
        n_iters=C["n_iters"], primal_learning_rate=C["primal_learning_rate"],
        dual_learning_rate=C["dual_learning_rate"], penalty_coefficient=C["penalty_coefficient"],
        checkpoint=C["checkpoint"],
    )
    acc_matrix, certs_after, status = [], [], "ok"
    for i, (train, val, test) in enumerate(zip(train_tasks, val_tasks, test_tasks)):
        trainer.train(train, val, epochs=C["epochs"], batch_size=C["batch_size"], lr=C["lr"],
                      weight_decay=C["weight_decay"], regulariser=reg, context_id=None)
        results = trainer.test(test_tasks, context_list=[None] * len(test_tasks))
        accs = [float(r[1]) for r in results]
        acc_matrix.append(accs)
        certs_after.append([float(c) for c in trainer.final_certificates])
        if i == 0 and accs[0] < 0.7:
            status = "initial accuracy too low (the authors' wrapper discards such a run)"
            break
        if i < len(test_tasks) - 1:
            trainer.compute_rashomon_set(test, context_id=None)
    res = {"seed": seed, "status": status, "config": C, "device": a.device, "torch": torch.__version__,
           "accuracy_matrix": acc_matrix, "final_certificates_after_each_task": certs_after,
           "mean_acc_over_seen": [float(np.mean(r[: k + 1])) for k, r in enumerate(acc_matrix)],
           "wall_seconds": time.time() - t0}
    with open(path, "w") as f:
        json.dump(res, f, indent=1)
    print(seed, status, res["mean_acc_over_seen"], certs_after[-1] if certs_after else None, flush=True)
