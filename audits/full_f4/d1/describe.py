"""Descriptive reductions of the frozen D1 receipt, ancillary to preregistered gates."""
import gzip
import json
from collections import Counter, defaultdict
from pathlib import Path

here = Path(__file__).resolve().parent
strata = defaultdict(Counter)
examples = {}
with gzip.open(here / "official/raw.jsonl.gz", "rt") as f:
    for line in f:
        panel, idx, size, initial, rows, native, flags = json.loads(line)
        for t, (row, reasons) in enumerate(zip(rows, flags)):
            values = native[4+16*t:4+16*(t+1)]
            budget, mask, passive_action, passive_risk, adm, choice, cert, payload, attempts, paid, action, regret = values[:12]
            truth, goal = row[12], row[2]
            passive_loss = 12 * (passive_action != (truth + 2*goal) % 4)
            label = "flagged" if reasons else "in_contract"
            s = strata[label]
            s["opportunities"] += 1
            s["cost_plus_oracle_excess"] += regret + paid
            s["passive_oracle_excess"] += passive_loss
            s["wrong_actions"] += int(regret > 0)
            s["passive_wrong_actions"] += int(passive_loss > 0)
            s["excess_only"] += regret
            s["price"] += paid
            s["chosen"] += bool(choice)
            s["attempts"] += attempts
            s["strict_net_wins"] += int(regret + paid < passive_loss)
            s["strict_net_losses"] += int(regret + paid > passive_loss)
            s["net_ties"] += int(regret + paid == passive_loss)
            if "selected_stale_failure" not in examples and choice and payload and "payload_violation" in reasons:
                local = (0, truth % 2, (truth//2) % 2, truth % 4)[choice-1]
                if payload - 1 != local and regret > 0:
                    examples["selected_stale_failure"] = dict(case=[panel,idx,t], truth=truth,
                        declared_reply=local, delivered=payload-1, query=choice-1, attempts=attempts,
                        spend=paid, action=action, regret=regret, certificate=cert, reasons=reasons)
            if "last_retry" not in examples and not reasons and row[4] == 2 and attempts == 3 and payload:
                examples["last_retry"] = dict(case=[panel,idx,t], query=choice-1, attempts=attempts,
                    spend=paid, action=action, regret=regret, certificate=cert)
        if panel == "episodes" and "flagged_finite_bound" not in examples and all([
                any(flags), any(not f for f in flags), native[0] > native[3], native[1] > 0]):
            upper = initial + sum(12 if reasons else native[4+16*i+3] for i,reasons in enumerate(flags))
            examples["flagged_finite_bound"] = dict(case=[panel,idx], initial_budget=initial,
                flags=flags, total_cost_plus_excess=native[0], actual_spend=native[1],
                native_certificate=native[3], flagged_bound=upper)
print(json.dumps(dict(by_round_contract=strata, examples=examples), indent=2, sort_keys=True))
