"""The Split-MNIST setting of "Provably Safe Model Updates" (arXiv 2512.01899), built to
check the `lid` reimplementation against the paper's own reported numbers
(results/round4/DECLARATION_ADDENDUM_1.md, section D).

This file does not change lid.py. It reuses lid.py's worst-case logits and repeats its box
search step for step (`compute_box`; a test shows the two give the same box on an MLP). What
is new here is what the paper's setting needs and the harness does not have:

  * the paper's network: 2 convolutional layers (8 channels, 5x5 kernels) and a dense layer;
  * interval bounds through convolutions whose weights are intervals (`net_bounds`);
  * the paper's training settings: batch 64, 5 epochs, L2 0.01, de-bias regulariser 0.01;
  * its task construction: five tasks of one even and one odd digit, allocated at random;
  * its metric: after each task, accuracy and certificate averaged over the tasks seen.

The paper's text leaves several choices open (results/round4/lid_reproduction/NOTES.md).
They are arguments of `run_setting`, so a search over them changes no code.
"""
from __future__ import annotations

import time

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F

from lid import worst_case_logits

# The paper gives channels and kernel size only. Stride, padding and pooling are not stated.
LAYOUTS = {
    # two 5x5 convolutions with 8 channels, then one dense layer
    "nopool": {"layers": [("conv", 1, 1), ("conv", 1, 1), ("fc",)], "shapes": [(8, 1, 5, 5), (8, 8, 5, 5), (10, 8 * 20 * 20)]},
    "pool": {"layers": [("conv", 1, 2), ("conv", 1, 2), ("fc",)], "shapes": [(8, 1, 5, 5), (8, 8, 5, 5), (10, 8 * 4 * 4)]},
    "stride": {"layers": [("conv", 2, 1), ("conv", 2, 1), ("fc",)], "shapes": [(8, 1, 5, 5), (8, 8, 5, 5), (10, 8 * 4 * 4)]},
}


def mlp_layout(sizes) -> dict:
    """A dense network, for the tests that compare this file with lid.py."""
    return {"layers": [("fc",)] * (len(sizes) - 1), "shapes": [(o, i) for i, o in zip(sizes[:-1], sizes[1:])]}


def layout_of(name_or_dict) -> dict:
    return LAYOUTS[name_or_dict] if isinstance(name_or_dict, str) else name_or_dict


def prep_input(layout, x_uint8) -> torch.Tensor:
    """uint8 rows of 784 pixels -> the network's input, scaled to [0, 1]."""
    x = torch.from_numpy(np.asarray(x_uint8)).float() / 255.0
    return x.view(-1, 1, 28, 28) if layout_of(layout)["layers"][0][0] == "conv" else x


class PaperNet(nn.Module):
    """Parameters in the order [W1, b1, W2, b2, W3, b3], like the harness's MLP."""

    def __init__(self, layout):
        super().__init__()
        self.layout = layout_of(layout)
        mods = []
        for (kind, *rest), shape in zip(self.layout["layers"], self.layout["shapes"]):
            if kind == "conv":
                mods.append(nn.Conv2d(shape[1], shape[0], shape[2], stride=rest[0]))
            else:
                mods.append(nn.Linear(shape[1], shape[0]))
        self.mods = nn.ModuleList(mods)

    def forward(self, x):
        h = x
        last = len(self.mods) - 1
        for k, ((kind, *rest), m) in enumerate(zip(self.layout["layers"], self.mods)):
            if kind == "fc" and h.dim() > 2:
                h = h.flatten(1)
            h = m(h)
            if k < last:
                h = torch.relu(h)
                if kind == "conv" and rest[1] > 1:
                    h = F.max_pool2d(h, rest[1])
        return h


def net_bounds(layout, lo, hi, x):
    """Bounds on the logits that hold for every parameter vector in the box [lo, hi].

    The same centre/radius rule as lid.ibp_logits (the paper's appendix B), applied to
    convolutions as well: a convolution is linear in its input and in its kernel, so
    |conv(h, W) - conv(h_mu, W_mu)| <= conv(|h_mu|, W_r) + conv(h_r, |W_mu| + W_r).
    ReLU and max-pooling are monotone, so they map bounds to bounds."""
    layout = layout_of(layout)
    h_mu, h_r = x, None
    last = len(layout["layers"]) - 1
    for k, (kind, *rest) in enumerate(layout["layers"]):
        w_mu, w_r = (hi[2 * k] + lo[2 * k]) / 2, (hi[2 * k] - lo[2 * k]) / 2
        b_mu, b_r = (hi[2 * k + 1] + lo[2 * k + 1]) / 2, (hi[2 * k + 1] - lo[2 * k + 1]) / 2
        if kind == "conv":
            stride = rest[0]

            def lin(a, w, stride=stride):
                return F.conv2d(a, w, stride=stride)

            b_mu, b_r = b_mu.view(1, -1, 1, 1), b_r.view(1, -1, 1, 1)
        else:
            if h_mu.dim() > 2:
                h_mu = h_mu.flatten(1)
                h_r = None if h_r is None else h_r.flatten(1)

            def lin(a, w):
                return a @ w.T

        z_mu = lin(h_mu, w_mu) + b_mu
        z_r = lin(h_mu.abs(), w_r) + b_r
        if h_r is not None:
            z_r = z_r + lin(h_r, w_mu.abs() + w_r)
        z_lo, z_hi = z_mu - z_r, z_mu + z_r
        if k < last:
            a_lo, a_hi = torch.relu(z_lo), torch.relu(z_hi)
            if kind == "conv" and rest[1] > 1:
                a_lo, a_hi = F.max_pool2d(a_lo, rest[1]), F.max_pool2d(a_hi, rest[1])
            h_mu, h_r = (a_hi + a_lo) / 2, (a_hi - a_lo) / 2
    return z_lo, z_hi


def restrict(z_lo, z_hi, y, classes):
    """Keep only the outputs listed in `classes` and renumber the labels to match. With
    classes=None every output takes part, as in lid.py."""
    if classes is None:
        return z_lo, z_hi, y
    idx = torch.as_tensor(list(classes), dtype=torch.long)
    pos = torch.full((z_lo.shape[1],), -1, dtype=torch.long)
    pos[idx] = torch.arange(len(idx))
    y2 = pos[y]
    if (y2 < 0).any():
        raise ValueError("a label is not among the active classes")
    return z_lo[:, idx], z_hi[:, idx], y2


def soft_accuracy(layout, lo, hi, x, y, classes=None) -> torch.Tensor:
    """Mean softmax probability of the true class under worst-case logits (the constraint)."""
    z_lo, z_hi, y = restrict(*net_bounds(layout, lo, hi, x), y, classes)
    zw = worst_case_logits(z_lo, z_hi, y)
    return torch.softmax(zw, dim=1).gather(1, y[:, None]).mean()


def certified(layout, lo, hi, x, y, classes=None) -> torch.Tensor:
    """Per example: True if every model in the box classifies it correctly."""
    z_lo, z_hi, y = restrict(*net_bounds(layout, lo, hi, x), y, classes)
    onehot = F.one_hot(y, z_lo.shape[1]).bool()
    true_lo = z_lo.gather(1, y[:, None]).squeeze(1)
    other_hi = z_hi.masked_fill(onehot, float("-inf")).max(dim=1).values
    return true_lo > other_hi


def mean_width(lo, hi) -> float:
    return float(sum((h - l).sum() for l, h in zip(lo, hi)) / sum(l.numel() for l in lo))


def compute_box(layout, theta, constraints, min_acc, rng, iters=200, period=20, eta_p=0.33, eta_d=0.01, batch=400,
                max_iters=5000, select="largest_valid", classes=None, size_scale=1.0, on_miss="skip"):
    """lid.compute_lid, step for step, for any layout of this file.

    constraints: list of (x, y) tensors already prepared for the network.
    select: which saved box is returned.
      "largest_valid": the largest box, among those checked every `period` iterations, that
                       keeps every constraint on the fixed evaluation batch (lid.py's choice).
      "last":          the last box that was saved, whatever its soft accuracy. Its
                       certificate is then whatever the hard count gives.
    classes: the outputs that take part in the constraint (None: all, as in lid.py).
    on_miss: what to do with a constraint that the current weights already miss.
      "skip":   it is left out, and if none is left no box is returned (lid.py's choice 6).
      "search": the search runs with every constraint anyway. The multiplier of a missed
                constraint grows from the first iteration, so the box stays thin wherever
                that constraint is sensitive. Only useful with select="last".
    size_scale: the size objective is size_scale times the mean width. 1 is lid.py. The paper
                does not say how its size metric is scaled; with plain gradient steps the
                scale sets how fast a bound that the constraint does not hold back can grow
                (eta_p * size_scale / p per iteration).
    """
    layout = layout_of(layout)
    p = sum(t.numel() for t in theta)
    xs = [x for x, _ in constraints]
    ys = [y for _, y in constraints]
    ev = [rng.choice(len(y), size=min(batch, len(y)), replace=False) for y in ys]
    with torch.no_grad():
        nominal = [float(soft_accuracy(layout, theta, theta, xs[j][ev[j]], ys[j][ev[j]], classes)) for j in range(len(ys))]
    if on_miss not in ("skip", "search"):
        raise ValueError(f"unknown on_miss {on_miss!r}")
    active = [j for j in range(len(ys)) if nominal[j] >= min_acc or on_miss == "search"]
    info = {"nominal_soft_acc": nominal, "active_constraints": active, "min_acc": min_acc, "checks": []}
    if not active:
        info["reason"] = "no constraint is met by the current weights"
        return None, None, info

    lo = [t.clone().requires_grad_(True) for t in theta]
    hi = [t.clone().requires_grad_(True) for t in theta]
    lam = {j: 0.0 for j in active}
    best, best_size, first_active, it, last_saved = None, -1.0, None, 0, None
    while it < max_iters and (first_active is None or it < first_active + iters):
        it += 1
        softs = {}
        for j in active:
            idx = rng.integers(0, len(ys[j]), size=min(batch, len(ys[j])))
            softs[j] = soft_accuracy(layout, lo, hi, xs[j][idx], ys[j][idx], classes)
        for j in active:  # dual step first
            lam[j] = max(0.0, lam[j] + eta_d * (min_acc - softs[j].item()))
        if first_active is None and any(v > 0 for v in lam.values()):
            first_active = it
        lagr = sum(lam[j] * softs[j] for j in active)
        grads = torch.autograd.grad(lagr, lo + hi)
        with torch.no_grad():  # primal step with the new multipliers
            for i, t in enumerate(theta):
                lo[i] += eta_p * (-size_scale / p + grads[i])
                hi[i] += eta_p * (size_scale / p + grads[len(theta) + i])
                torch.minimum(lo[i], t, out=lo[i])  # the nominal weights stay inside the box
                torch.maximum(hi[i], t, out=hi[i])
            if it % period == 0:
                worst = min(soft_accuracy(layout, lo, hi, xs[j][ev[j]], ys[j][ev[j]], classes).item() for j in active)
                size = mean_width(lo, hi)
                if len(info["checks"]) < 400:
                    info["checks"].append([it, round(worst, 4), size])
                snap = ([l.detach().clone() for l in lo], [h.detach().clone() for h in hi])
                last_saved = (snap, size, worst)
                if worst >= min_acc and size > best_size:
                    best, best_size = snap, size
    info.update(iterations=it, first_active_iteration=first_active, final_lam=[lam[j] for j in active])
    if select == "last" and last_saved is not None:
        best, best_size = last_saved[0], last_saved[1]
        info["last_saved_worst_soft_acc"] = last_saved[2]
    info["mean_width"] = best_size if best else None
    if best is None:
        info["reason"] = "no saved box satisfies the constraints"
        return None, None, info
    info["mean_radius_per_layer"] = [float((h - l).mean() / 2) for l, h in zip(*best)]
    return best[0], best[1], info


# --- the paper's Split-MNIST stream -------------------------------------------------------------
def make_pairs(rng) -> list[tuple[int, int]]:
    """Five tasks, each one even and one odd digit, allocated at random (the paper, appendix D)."""
    evens = rng.permutation([0, 2, 4, 6, 8])
    odds = rng.permutation([1, 3, 5, 7, 9])
    return [(int(a), int(b)) for a, b in zip(evens, odds)]


def debias_term(model, x_lo, x_hi, m) -> torch.Tensor:
    """The paper's de-bias regulariser (appendix C): pass uniform noise through the model and
    penalise the distance of its softmax output from the uniform output."""
    noise = x_lo + (x_hi - x_lo) * torch.rand((m,) + tuple(x_lo.shape))
    s = torch.softmax(model(noise), dim=1)
    return (s - s.mean(dim=1, keepdim=True)).norm(dim=1).mean()


DEFAULTS = dict(
    layout="pool",
    head="all",  # which outputs take part: "all" 10 (as the harness), or only those of classes "seen" so far
    opt="adam", lr=0.001, batch=64, epochs=5, l2=0.01, debias=0.01,  # the paper's Table II; the optimiser is not named
    min_acc=0.65, iters=200, period=20, eta_p=0.33, eta_d=0.01, lid_batch=400, max_iters=200, select="largest_valid",
    size_scale=1.0, on_miss="skip",
    # which box a task's certificate is counted over: "current" (the box the weights are
    # projected onto now, counted again after every task) or "own" (the latest box that was
    # computed with that task as a constraint, before it is intersected with other boxes)
    cert_report="current",
    buffer=0, k=200, target_acc=0.65, max_calls=7,  # the paper's Table IV, class-incremental
    n_tasks=5, cert_chunk=1000,
)


def run_setting(mnist, cfg: dict, seed: int) -> dict:
    """One run of the paper's setting. mnist = (x_train, y_train, x_test, y_test) as uint8 rows
    and labels. Returns curves: after each task, accuracy and certificate averaged over the
    tasks seen so far, both on test data."""
    cfg = dict(DEFAULTS, **cfg)
    layout = layout_of(cfg["layout"])
    torch.manual_seed(seed)
    rng = np.random.default_rng(seed)
    xtr, ytr, xte, yte = mnist
    pairs = make_pairs(rng)[: cfg["n_tasks"]]
    t0 = time.time()

    model = PaperNet(layout)
    params = list(model.parameters())
    if cfg["opt"] == "adam":
        opt = torch.optim.Adam(params, lr=cfg["lr"], weight_decay=cfg["l2"])
    elif cfg["opt"] == "sgd":
        opt = torch.optim.SGD(params, lr=cfg["lr"], weight_decay=cfg["l2"])
    else:
        raise ValueError(f"unknown optimiser {cfg['opt']!r}")

    box = None  # (lo, hi): what the weights are projected onto
    own = {}  # task -> the latest box computed with that task as a constraint, if it still contains `box`
    if cfg["cert_report"] not in ("current", "own"):
        raise ValueError(f"unknown cert_report {cfg['cert_report']!r}")
    buf = {}  # task -> (x, y) tensors, buffer variant only
    per_task = cfg["buffer"] // cfg["n_tasks"]
    k_fit = min(cfg["k"], per_task)
    lid_kw = dict(iters=cfg["iters"], period=cfg["period"], eta_p=cfg["eta_p"], eta_d=cfg["eta_d"], batch=cfg["lid_batch"],
                  max_iters=cfg["max_iters"], select=cfg["select"], size_scale=cfg["size_scale"], on_miss=cfg["on_miss"])
    log, calls_per_task = [], []

    def project():
        if box is None:
            return
        with torch.no_grad():
            for prm, l, h in zip(params, *box):
                prm.copy_(torch.minimum(torch.maximum(prm, l), h))

    def active(t):
        """Outputs that take part after t + 1 tasks. None means all 10. With head "seen" it
        is the classes seen so far, for the loss, for prediction and for the certificate, as
        in the class-incremental protocol the paper cites (van de Ven and Tolias)."""
        if cfg["head"] == "all":
            return None
        if cfg["head"] == "seen":
            return sorted(d for pair in pairs[: t + 1] for d in pair)
        raise ValueError(f"unknown head {cfg['head']!r}")

    def train(x, y, x_lo, x_hi, classes):
        n = len(y)
        for _ in range(cfg["epochs"]):
            order = rng.permutation(n)
            for s in range(0, n, cfg["batch"]):
                idx = order[s : s + cfg["batch"]]
                opt.zero_grad()
                z, yy = model(x[idx]), y[idx]
                if classes is not None:
                    z, _, yy = restrict(z, z, yy, classes)
                loss = F.cross_entropy(z, yy)
                if cfg["debias"] > 0:
                    loss = loss + cfg["debias"] * debias_term(model, x_lo, x_hi, len(idx))
                loss.backward()
                opt.step()
                project()

    def box_for(constraints, why, classes):
        theta = [prm.detach().clone() for prm in params]
        lo, hi, info = compute_box(layout, theta, constraints, cfg["min_acc"], rng, classes=classes, **lid_kw)
        info["why"] = why
        info["checks"] = info["checks"][:60]
        log.append(info)
        return lo, hi, info["active_constraints"]

    def predict(xx, classes):
        with torch.no_grad():
            z = model(xx)
        if classes is None:
            return z.argmax(1)
        idx = torch.as_tensor(classes, dtype=torch.long)
        return idx[z[:, idx].argmax(1)]

    def test_acc(i, classes) -> float:
        return float((predict(test[i][0], classes) == test[i][1]).float().mean())

    def test_cert(i, classes) -> float:
        """Share of task i's test examples that every model in a box gets right. The box is
        the current one, or with cert_report "own" the task's own box when there is one.
        A task's own box always contains the current box, so its count is a valid floor too."""
        if box is None:
            return 0.0
        b = own.get(i) if cfg["cert_report"] == "own" else None
        b = box if b is None else b
        ok = 0
        with torch.no_grad():
            for s in range(0, len(test[i][1]), cfg["cert_chunk"]):
                ok += int(certified(layout, b[0], b[1], test[i][0][s : s + cfg["cert_chunk"]],
                                    test[i][1][s : s + cfg["cert_chunk"]], classes).sum())
        return ok / len(test[i][1])

    test, R, C = [], [], []
    for t, (a, b) in enumerate(pairs):
        m_tr, m_te = (ytr == a) | (ytr == b), (yte == a) | (yte == b)
        x = prep_input(layout, xtr[m_tr])
        y = torch.from_numpy(ytr[m_tr]).long()
        test.append((prep_input(layout, xte[m_te]), torch.from_numpy(yte[m_te]).long()))
        x_lo, x_hi = x.min(dim=0).values, x.max(dim=0).values  # range of the noise for the de-bias term

        cls = active(t)
        train(x, y, x_lo, x_hi, cls)

        calls = 0
        if per_task and t > 0:  # the paper's Algorithm 2: recompute the box from the buffer and train again
            def curr_acc():
                idx = rng.choice(len(y), size=min(400, len(y)), replace=False)
                return float((predict(x[idx], cls) == y[idx]).float().mean())

            while calls < cfg["max_calls"] and curr_acc() < cfg["target_acc"]:
                calls += 1
                fit = []
                for i in range(t):
                    rows = rng.choice(per_task, size=k_fit, replace=False)
                    fit.append((buf[i][0][rows], buf[i][1][rows]))
                lo, hi, covered = box_for(fit, f"buffer call {calls} in task {t}", cls)
                if lo is None:
                    break
                box = (lo, hi)  # the recomputed box replaces the old one
                own = {i: box for i in covered}  # older boxes need not contain the new one
                train(x, y, x_lo, x_hi, cls)
        calls_per_task.append(calls)

        # Algorithm 1, lines 7 and 8: box for the task just learned, intersected with the old one.
        lo, hi, _ = box_for([(x, y)], f"end of task {t}", cls)
        if lo is not None:
            own[t] = (lo, hi)
            if box is None:
                box = (lo, hi)
            else:
                box = ([torch.maximum(p, q) for p, q in zip(box[0], lo)], [torch.minimum(p, q) for p, q in zip(box[1], hi)])
            project()

        if per_task:
            rows = rng.choice(len(y), size=per_task, replace=False)
            buf[t] = (x[rows], y[rows])

        R.append([test_acc(i, cls) for i in range(t + 1)])
        C.append([test_cert(i, cls) for i in range(t + 1)])

    return {
        "pairs": pairs,
        "acc_curve": [float(np.mean(r)) for r in R],
        "cert_curve": [float(np.mean(c)) for c in C],
        "R": R,
        "C": C,
        "buffer_calls_per_task": calls_per_task,
        "n_params": int(sum(prm.numel() for prm in params)),
        "box_mean_radius_per_layer": [float((h - l).mean() / 2) for l, h in zip(*box)] if box else None,
        "lid_log": log,
        "wall_seconds": time.time() - t0,
    }
