"""Independent warm and grouped-cold controls. Input and stdout carry only legal data."""

from collections import Counter
import json
import sys


def main():
    arm, a, k, c, budget = sys.argv[1:]
    a, k, c, budget = map(int, (a, k, c, budget))
    group_by_fingerprint = {}
    groups = []
    old = 0
    target_queries = 0
    counts = Counter()

    for action in range(a):
        if arm.startswith("cold"):
            # Equivalence-class identifiers granted to this comparator only.
            fingerprint = int(input())
        else:
            old_bit, fingerprint = map(int, input().split())
            old |= old_bit << action
            assert old_bit in (0, 1) and 0 <= fingerprint < 2**c
        counts["class_lookups"] += 1
        if fingerprint not in group_by_fingerprint:
            group_by_fingerprint[fingerprint] = len(groups)
            groups.append([])
        groups[group_by_fingerprint[fingerprint]].append(action)
    assert len(groups) == k
    representatives = [members[0] for members in groups]
    blocks = [sum(1 << x for x in members) for members in groups]

    def probe(mask):
        nonlocal target_queries
        assert target_queries < budget and 0 <= mask < 2**a
        target_queries += 1
        print(f"PROBE {mask}", flush=True)
        response = int(input())
        assert response in (0, 1)
        return response

    def parity(word, mask):
        counts["parity_evaluations"] += 1
        return bin(word & mask).count("1") % 2

    def action_mask(subset):
        return sum(1 << x for i, x in enumerate(representatives) if subset & (1 << i))

    if arm.startswith("cold"):
        prediction = 0
        for i in range(budget):
            if probe(1 << representatives[i]):
                prediction |= blocks[i]
    elif arm == "source_only":
        prediction = old
    elif arm == "syndrome":
        delta = 0
        for bit in range(budget):
            mask = sum(1 << x for i, x in enumerate(representatives, 1) if i & (1 << bit))
            delta |= (probe(mask) ^ parity(old, mask)) << bit
        prediction = old ^ blocks[delta - 1] if 1 <= delta <= k else old
    elif arm == "belief":
        feasible = [old] + [old ^ block for block in blocks]
        counts["peak_hypotheses"] = len(feasible)
        while len(feasible) > 1 and target_queries < budget:
            best = None
            for subset in range(2**k):
                mask = action_mask(subset)
                counts["candidate_masks_evaluated"] += 1
                bits = [parity(word, mask) for word in feasible]
                worst = max(bits.count(0), bits.count(1))
                if best is None or worst < best[0]:
                    best = (worst, mask, bits)
            response = probe(best[1])
            feasible = [word for word, bit in zip(feasible, best[2]) if bit == response]
        counts["terminal_hypotheses"] = len(feasible)
        prediction = feasible[0] if feasible else old
    else:
        raise ValueError("unknown arm")
    print(f"COMMIT {prediction}", flush=True)
    print(json.dumps(dict(counts), sort_keys=True), file=sys.stderr)


if __name__ == "__main__":
    main()
