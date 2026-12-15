"""POST-HOC (written after the Phase 2 result was seen; decides nothing).

Some B3 runs had a final old-task floor above accuracy on the never-audited rest of the pool.
Is that more than chance? Given a run's pool outcomes for a task (K correct of n), the audit
set is a uniformly random subset of size a, so the audit count is hypergeometric(n, K, a).
Redraw the split many times with the pool outcomes held fixed and count how often a run would
show a floor above its remainder accuracy."""
import glob, json, os, sys
from functools import lru_cache
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, ".."))
from gate import clopper_pearson_lb  # noqa: E402
cp = lru_cache(None)(lambda k, n: clopper_pearson_lb(k, n, .05 / 55))
rng = np.random.default_rng(0)
for d, e, b in (("tiny", "places365", 6146000), ("tiny", "task1", 6146000), ("tiny", "imagenet", 6146000), ("tiny", "places365", 1536500), ("tiny", "task1", 1536500), ("c100", "places365", 1536500)):
    obs, tot, per = 0, [], []
    for p in sorted(glob.glob(os.path.join(HERE, "..", "results", "phase2", "trackB_confirmatory", f"{d}_{e}_er_ace_int4_B{b}_sh25_code_s*.json"))):
        r = json.load(open(p)); f = r["floors"]; a, n = r["audit_per_task"], r["heldout_per_task"]; m = n - a
        aud, ref = np.array(f["audit_acc"][9][:9]), np.array(f["reference_acc"][9][:9])
        K = np.rint(aud * a + ref * m).astype(int)
        obs += bool(np.any(np.array(f["floors"][9][:9]) > ref))
        x = np.stack([rng.hypergeometric(k, n - k, a, size=4000) for k in K], 1)
        fl = np.vectorize(cp)(x, a)
        per.append(np.mean(np.any(fl > (K - x) / m, axis=1)))
    print(f"{d}/{e} B={b}: observed {obs}/20 runs, expected by chance {np.sum(per):.1f}")
