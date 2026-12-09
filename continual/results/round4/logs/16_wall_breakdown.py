"""Where the wall seconds of a run go (addendum 1; LOG.md, note on the adversarial review).

The harness's wall clock covers three things: training, the audits at the end of each task,
and the harness's own measurement of test accuracy (every test set after every task). The
audited arms measure test accuracy with 12-bit integer inference, the control with the float
model. So the wall-time gap between the control and the variant is mostly the price of how
test accuracy is measured, not the price of certifying. This script measures the three parts.

It reruns dev seed 0 once per benchmark for the frozen variant, the control and baseline (a)
at its audit size for claim 1, with a timer around the arm's predict() and end_task(). It
writes no result file. Each rerun must give the accuracy of its committed dev run, or the
script stops. Run alone on the machine, from the repo root:

  python -I continual/results/round4/logs/16_wall_breakdown.py > continual/results/round4/logs/16_wall_breakdown.txt
"""
import json
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.dirname(HERE)
CONTINUAL = os.path.dirname(os.path.dirname(ROOT4))
sys.path.insert(0, CONTINUAL)

import torch  # noqa: E402

import run_round3  # noqa: E402
import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402

SEED = 0
CLOCK = {"predict": 0.0, "end_task": 0.0}


def timed(cls):
    class Timed(cls):
        def predict(self, x):
            t0 = time.perf_counter()
            out = super().predict(x)
            CLOCK["predict"] += time.perf_counter() - t0
            return out

        def end_task(self, t, task):
            t0 = time.perf_counter()
            out = super().end_task(t, task)
            CLOCK["end_task"] += time.perf_counter() - t0
            return out

    Timed.__name__ = cls.__name__
    return Timed


def committed(folder, b):
    return json.load(open(os.path.join(ROOT4, folder, b, f"s{SEED}.json")))


def main():
    assert SEED in S.SEEDS
    torch.set_num_threads(4)  # the runner's default
    run_round4.Round4Arm = timed(run_round4.Round4Arm)
    run_round4.ControlReplay = timed(run_round4.ControlReplay)
    run_round3.AuditedReplay = timed(run_round3.AuditedReplay)
    data_root = os.path.join(CONTINUAL, "data")
    print(f"Dev seed {SEED}, one run each, seconds. \"Test measurement\" is the harness measuring test accuracy on every")
    print("test set after every task. \"Audits\" is the arm's work at the end of each task. \"Training and the rest\" is")
    print("what is left of the run's wall clock.\n")
    print("| Benchmark | What | Wall s | Test measurement | Audits | Training and the rest | Same accuracy as the committed dev run |")
    print("|---|---|---|---|---|---|---|")
    for b in S.ALL_BENCHMARKS:
        tasks, indices, n_images = run_round4.load_tasks(b, data_root, with_indices=True)
        tagged = run_round3.tag_tasks(tasks, indices, n_images)
        twins = run_round3.pool_twins(tasks)
        dim = run_round4.INPUT_DIM[b]
        stored = run_round4.b1_bytes(dim)
        a1 = S.HELDOUT_A[1][b]
        jobs = [("frozen variant (attempt 6)", os.path.join("runs", S.VARIANT_RUN[b]),
                 lambda: run_round4.run_variant(tagged, n_images, "b1", 600, stored, SEED, twins, charged=True, input_dim=dim)),
                ("control: uncertified 1-bit replay", os.path.join("control", S.CONTROL_RUN[b]),
                 lambda: run_round4.run_control(tasks, SEED, input_dim=dim))]
        if b in S.BENCHMARKS:
            jobs.append((f"baseline (a), {a1} audit examples per task", os.path.join("timing_addendum", "baseline_r3", f"a{a1}"),
                         lambda: run_round3.run_cell(tagged, n_images, a1, run_round4.MEMORY, SEED, twins)))
        else:
            jobs.append((f"baseline (a) recipe, {a1} audit examples per task", os.path.join("runs", S.CIFAR_A_RUN.format(a=a1)),
                         lambda: run_round4.run_variant(tagged, n_images, "u8", a1, dim + 1, SEED, twins, input_dim=dim)))
        for label, folder, job in jobs:
            CLOCK.update(predict=0.0, end_task=0.0)
            _, out, _ = job()
            same = out["acc"] == committed(folder, b)["acc"] and out["R"] == committed(folder, b)["R"]
            wall = out["wall_seconds"]
            print(f"| {S.ALL_BENCHMARKS[b][0]} | {label} | {wall:.1f} | {CLOCK['predict']:.1f} | {CLOCK['end_task']:.1f} | "
                  f"{wall - CLOCK['predict'] - CLOCK['end_task']:.1f} | {'yes' if same else 'NO'} |", flush=True)
            if not same:
                sys.exit("a rerun differs from its committed dev run")


if __name__ == "__main__":
    main()
