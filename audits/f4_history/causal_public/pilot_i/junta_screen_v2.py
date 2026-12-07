#!/usr/bin/env python3
"""Pilot I v2 interface/accounting correction: PUBLIC_REJECTION_SCREEN_NOT_QUALIFIED.

Exploratory scratch source; no historical artifact is changed.  A 64-coordinate
Boolean mechanism has three uniformly selected parents and an independently
uniform 8-bit truth table.  Candidate conflict-hypergraph enumeration is compared
with an efficient conventional exact support scan.  Both use the same prior and
immediate confidence acquisition.  The candidate is standard hitting-set search,
not an assertion of a new general inference algorithm.

Counted operations are documented logical/arithmetic word-operation estimates,
not cycle-perfect accounting or a claim of total-compute qualification.  Actual
preprocessing, inference, prediction wall time and counted operations are logged.
"""
from __future__ import annotations
import argparse
import hashlib
import itertools
import json
import math
import random
import time
from dataclasses import dataclass, field
from pathlib import Path

RUN_TAG = 'PUBLIC_REJECTION_SCREEN_NOT_QUALIFIED'
DIMENSION = 64
PARENTS = 3
HORIZON = 16
PRICE = 2
BUDGET = 8
ATTEMPTS_PER_TICK = 2
ROWS_PER_PROBE = 12
FIT_CAP = 2_000_000
MODES = ['clean', 'duplicate', 'erasure', 'stale']
FAMILIES = ['persistent', 'transfer', 'switch']


class BudgetExceeded(Exception):
    pass


@dataclass
class Counter:
    cap: int
    value: int = 0
    def add(self, n=1):
        self.value += n
        if self.value > self.cap:
            raise BudgetExceeded


def unique_rows(rows):
    """Wrappers sharing a source are one observation; erasures add no label."""
    seen = {}
    wrappers = {}
    for r in rows:
        key = str(r['source_id'])
        wrapper = (int(r['timestamp']), int(r['x']), r['label'])
        if key in wrappers and wrappers[key] != wrapper:
            raise ValueError('conflicting duplicate source ID')
        wrappers[key] = wrapper
        if r['label'] is None:
            continue
        q = (int(r['timestamp']), int(r['x']), int(r['label']))
        if key in seen and seen[key] != q:
            raise ValueError('conflicting duplicate source ID')
        seen[key] = q
    return [(key, *value) for key, value in sorted(seen.items())]


@dataclass
class Fit:
    d: int
    models: list
    evidence: float
    complete: bool
    ops: int
    seconds: float
    support_count: int
    full_model_mass: float
    prediction_ops: int = 0
    prediction_seconds: float = 0.0
    prediction_cache: dict = field(default_factory=dict)

    def prob(self, x):
        x = int(x)
        if x in self.prediction_cache:
            return self.prediction_cache[x]
        begin = time.perf_counter()
        if not self.models or not self.complete:
            result = .5
            self.prediction_ops += 1
        else:
            numerator = 0.0
            denominator = 0.0
            for a, b, c, known, positive, weight in self.models:
                cell = ((x >> a) & 1) | (((x >> b) & 1) << 1) | (((x >> c) & 1) << 2)
                flag = 1 << cell
                numerator += weight * (bool(positive & flag) if known & flag else .5)
                denominator += weight
                self.prediction_ops += 16
            result = numerator / denominator
        self.prediction_seconds += time.perf_counter() - begin
        self.prediction_cache[x] = result
        return result


def fit(rows, d=DIMENSION, method='exact', cap=FIT_CAP):
    """Exact uniform-(support,table) posterior if complete; otherwise censored.

    A consistent support S with m observed truth-table cells has evidence 2^-m.
    This integrates over all256 tables, including repeated representations of
    mechanisms whose effective parent set is smaller than three.
    """
    begin = time.perf_counter()
    ctr = Counter(cap)
    models = []
    complete = True
    try:
        data = unique_rows(rows)
        ctr.add(4 * len(rows) + 1)
        n = len(data)
        if n == 0:
            count = math.comb(d, 3)
            return Fit(d, [], 1.0, True, ctr.value,
                       time.perf_counter()-begin, count, count*256)
        all_bits = (1 << n) - 1
        positives = sum(1 << i for i, r in enumerate(data) if r[3])
        negatives = all_bits ^ positives
        columns = [0] * d
        for i, r in enumerate(data):
            x = r[2]
            for j in range(d):
                columns[j] |= ((x >> j) & 1) << i
                ctr.add(4)

        def assess(support):
            a, b, c = sorted(support)
            first = (all_bits ^ columns[a], columns[a])
            second = (all_bits ^ columns[b], columns[b])
            third = (all_bits ^ columns[c], columns[c])
            ctr.add(3)
            known = positive = 0
            m = 0
            for av in (0, 1):
                for bv in (0, 1):
                    pair = first[av] & second[bv]
                    ctr.add(1)
                    for cv in (0, 1):
                        cell_rows = pair & third[cv]
                        pos = cell_rows & positives
                        neg = cell_rows & negatives
                        ctr.add(5)
                        if pos and neg:
                            return
                        if cell_rows:
                            flag = 1 << (av | (bv << 1) | (cv << 2))
                            known |= flag
                            positive |= flag if pos else 0
                            m += 1
                            ctr.add(7)
            models.append((a, b, c, known, positive, 2.0 ** -m))
            ctr.add(2)

        if method == 'exact':
            for support in itertools.combinations(range(d), 3):
                ctr.add(1)
                assess(support)
        elif method == 'candidate':
            # Each opposite-label pair must differ on at least one parent.
            # Hyperedges are coordinate-difference masks.  No rule information
            # beyond the disclosed shared junta grammar enters this search.
            edge_set = set()
            for i in range(n):
                for j in range(i):
                    ctr.add(1)
                    if data[i][3] != data[j][3]:
                        edge_set.add(data[i][2] ^ data[j][2])
                        ctr.add(2)
            edges = sorted(edge_set, key=lambda e: (e.bit_count(), e))
            ctr.add(len(edges) * 2)

            def search(chosen, allowed, unresolved):
                ctr.add(1)
                left = 3 - len(chosen)
                if not unresolved:
                    available = [v for v in range(d) if (allowed >> v) & 1]
                    ctr.add(2 * d)
                    for extra in itertools.combinations(available, left):
                        ctr.add(1)
                        assess((*chosen, *extra))
                    return
                if left == 0:
                    return
                if left == 1:
                    possible = allowed
                    for edge in unresolved:
                        possible &= edge
                        ctr.add(2)
                        if not possible:
                            return
                    while possible:
                        bit = possible & -possible
                        possible ^= bit
                        ctr.add(4)
                        assess((*chosen, bit.bit_length() - 1))
                    return
                smallest = min((edge & allowed for edge in unresolved), key=int.bit_count)
                ctr.add(2 * len(unresolved))
                remaining = allowed
                while smallest:
                    bit = smallest & -smallest
                    smallest ^= bit
                    remaining ^= bit
                    ctr.add(5)
                    rest = []
                    for edge in unresolved:
                        ctr.add(1)
                        if not (edge & bit):
                            rest.append(edge)
                    search((*chosen, bit.bit_length() - 1), remaining, rest)
            search((), (1 << d) - 1, edges)
        else:
            raise ValueError(method)
    except BudgetExceeded:
        complete = False
    models.sort(key=lambda model: model[:3])
    total_weight = sum(model[5] for model in models)
    evidence = total_weight / math.comb(d, 3) if complete else float('nan')
    return Fit(d, models, evidence, complete, ctr.value,
               time.perf_counter() - begin, len(models), total_weight * 256)


def law(rng, d=DIMENSION):
    return (tuple(sorted(rng.sample(range(d), 3))), rng.randrange(256))


def output(mechanism, x):
    support, table = mechanism
    cell = sum(((x >> j) & 1) << k for k, j in enumerate(support))
    return (table >> cell) & 1


def make_world(family, seed, mode, d=DIMENSION):
    # Arms receive common exogenous tables; their own choice of whether/when to
    # query selects their own path.  RNGs never depend on another arm's actions.
    rng = random.Random(891_001 + 10_007 * seed)
    laws = [law(rng, d), law(rng, d)]
    switch = rng.randrange(6, 11) if family == 'switch' else None
    targets = [rng.getrandbits(d) for _ in range(HORIZON)]
    calibration = [rng.getrandbits(d) for _ in range(32)]
    permutation = list(range(d))
    rng.shuffle(permutation)
    banks = []
    for t in range(HORIZON):
        tick = []
        for attempt in range(ATTEMPTS_PER_TICK):
            rows = []
            for r in range(ROWS_PER_PROBE):
                x = rng.getrandbits(d)
                missing_u = rng.random()
                rows.append((x, missing_u))
            tick.append({'rows': rows, 'stale_u': rng.random()})
        banks.append(tick)
    return dict(family=family, seed=seed, mode=mode, d=d, laws=laws,
                switch=switch, targets=targets, calibration=calibration,
                permutation=permutation, banks=banks)


def visible_layout(x, world, t):
    # Observable channel labels reveal the coordinate permutation.  No latent
    # mechanism information is encoded in IDs; semantic feature labels persist.
    if world['family'] == 'transfer' and t >= 8:
        mapping = world['permutation']
        values = [int((x >> j) & 1) for j in mapping]
    else:
        mapping = list(range(world['d']))
        values = [int((x >> j) & 1) for j in mapping]
    decoded = sum(value << identity for identity, value in zip(mapping, values))
    assert decoded == x
    return {'channel_ids': mapping, 'values': values}


def paid_reply(world, t, attempt, prior_packets):
    bank = world['banks'][t][attempt]
    if world['mode'] == 'stale' and prior_packets and bank['stale_u'] < .25:
        return {'attempt_time': t, 'replayed': True,
                'rows': [dict(r) for r in prior_packets[-1]['rows']]}
    rows = []
    mechanism = world['laws'][int(world['switch'] is not None and t >= world['switch'])]
    for i, (x, missing_u) in enumerate(bank['rows']):
        y = output(mechanism, x)
        if world['mode'] == 'erasure' and missing_u < .35:
            y = None
        row = dict(source_id=f'{t}:{attempt}:{i}', timestamp=t, x=x, label=y)
        rows.append(row)
        if world['mode'] == 'duplicate':
            rows.extend([dict(row), dict(row)])
    return {'attempt_time': t, 'replayed': False, 'rows': rows}


class Posterior:
    def __init__(self, public_config, method, masked=False):
        if set(public_config) != {'family', 'd'}:
            raise ValueError('policy configuration must contain only public family/d')
        self.public_config = dict(public_config)
        self.method = method
        self.masked = masked
        self.history = []
        self.cache = {}
        self.invalid_full_prefix_seen = False
        self.last_distribution_complete = True

    def get_fit(self, rows):
        canonical = unique_rows(rows)
        key = tuple(canonical)
        if key not in self.cache:
            self.cache[key] = fit(rows, self.public_config['d'], self.method)
        return self.cache[key]

    def distribution(self, t):
        self.last_distribution_complete = True
        if self.masked:
            return [(1.0, None)]
        if self.public_config['family'] != 'switch':
            result = self.get_fit(self.history)
            self.last_distribution_complete = result.complete
            if result.complete and result.evidence == 0:
                self.invalid_full_prefix_seen = True
                self.last_distribution_complete = False
            return [(1.0, result)]
        # Disclosed prior: exactly one independently redrawn law, switch time
        # uniform over6..10.  There is no announcement or true-boundary reset.
        components = []
        for change_time in range(6, 11):
            before = [r for r in self.history if r['timestamp'] < change_time]
            after = [r for r in self.history if r['timestamp'] >= change_time]
            left = self.get_fit(before)
            right = self.get_fit(after) if t >= change_time else None
            if not left.complete or (right is not None and not right.complete):
                self.last_distribution_complete = False
                return [(1.0, None)]
            likelihood = left.evidence * (right.evidence if right is not None else 1.0)
            current = right if t >= change_time else left
            components.append((likelihood / 5.0, current))
        total = sum(weight for weight, _ in components)
        if total == 0:
            self.invalid_full_prefix_seen = True
            self.last_distribution_complete = False
            return [(1.0, None)]
        return [(weight / total, item) for weight, item in components if weight]

    def prob(self, x, distribution):
        return sum(weight * (.5 if item is None else item.prob(x)) for weight, item in distribution)

    def stats(self):
        fits = list(self.cache.values())
        return dict(fits=len(fits), complete_fits=sum(f.complete for f in fits),
                    fit_ops=sum(f.ops for f in fits),
                    prediction_ops=sum(f.prediction_ops for f in fits),
                    fit_seconds=sum(f.seconds for f in fits),
                    prediction_seconds=sum(f.prediction_seconds for f in fits),
                    incomplete_fits=sum(not f.complete for f in fits))


def run_episode(world, method, out, charge_schedule=None):
    arm = method
    masked = method in ('candidate_masked', 'no_probe')
    posterior = Posterior({'family': world['family'], 'd': world['d']},
                          'candidate' if masked else method, masked)
    begin = time.perf_counter()
    spend = 0
    packets = []
    records = []
    actual_schedule = []
    for t in range(HORIZON):
        x = world['targets'][t]
        observed_layout = visible_layout(x, world, t)
        new_packets = []
        for attempt in range(ATTEMPTS_PER_TICK):
            if spend + PRICE > BUDGET:
                break
            distribution = posterior.distribution(t)
            risks = [min(posterior.prob(q, distribution), 1 - posterior.prob(q, distribution))
                     for q in world['calibration']]
            risk = sum(risks) / len(risks)
            buy = 10 * (HORIZON - t) * risk > PRICE
            if method == 'no_probe':
                buy = False
            if charge_schedule is not None:
                buy = (t, attempt) in charge_schedule
            if not buy:
                break
            spend += PRICE
            packet = paid_reply(world, t, attempt, packets)
            packets.append(packet)
            new_packets.append(packet)
            actual_schedule.append((t, attempt))
            if not masked:
                posterior.history.extend(packet['rows'])
        distribution = posterior.distribution(t)
        probability = posterior.prob(x, distribution)
        action = int(probability >= .5) if posterior.last_distribution_complete else -1
        mechanism = world['laws'][int(world['switch'] is not None and t >= world['switch'])]
        truth = output(mechanism, x)
        decision_loss = 5 if action == -1 else (0 if action == truth else 10)
        probe_cost = PRICE * len(new_packets)
        record = dict(run_tag=RUN_TAG, family=world['family'], mode=world['mode'],
                      seed=world['seed'], arm=arm, tick=t, input_x=hex(x),
                      layout_observation=observed_layout, probability=probability,
                      action=action, truth=truth, quality=int(action == truth),
                      coverage=int(action != -1), decision_loss=decision_loss, probe_cost=probe_cost,
                      total_cost=decision_loss + probe_cost, cumulative_spend=spend,
                      normalized_contribution=(decision_loss + probe_cost) / (10 * HORIZON),
                      attempts=new_packets, posterior_complete=posterior.last_distribution_complete,
                      full_prefix_violation=posterior.invalid_full_prefix_seen,
                      compute=posterior.stats())
        records.append(record)
        out.write(json.dumps(record, separators=(',', ':')) + '\n')
    summary = dict(family=world['family'], mode=world['mode'], seed=world['seed'], arm=arm,
                   cost=sum(r['total_cost'] for r in records) / (10 * HORIZON),
                   quality=sum(r['quality'] for r in records) / HORIZON,
                   coverage=sum(r['coverage'] for r in records) / HORIZON,
                   attempts=len(packets), spent=spend, wall_seconds=time.perf_counter()-begin,
                   compute=posterior.stats())
    return summary, actual_schedule


def fixture_check(path):
    fixtures = json.loads(Path(path).read_text())
    failures = []
    maximum_probability_error = 0.0
    for case in fixtures['cases']:
        for method in ['exact', 'candidate']:
            result = fit(case['rows'], fixtures['dimension'], method)
            expected = case['expected']
            deviations = [abs(result.prob(x) - p) for x, p in zip(case['targets'], expected['probabilities'])]
            error = max(deviations, default=0.0)
            maximum_probability_error = max(maximum_probability_error, error)
            if (not result.complete or result.support_count != expected['support_count']
                or abs(result.evidence - expected['evidence']) > 1e-12
                or abs(result.full_model_mass - expected['model_count']) > 1e-9 or error > 1e-12):
                failures.append(dict(case_id=case['case_id'], method=method,
                                     complete=result.complete, support_count=result.support_count,
                                     evidence=result.evidence, full_model_mass=result.full_model_mass,
                                     max_probability_error=error))
    report = dict(cases=len(fixtures['cases']), methods=2, failures=failures,
                  max_probability_error=maximum_probability_error)
    print(json.dumps(report, indent=2))
    return int(bool(failures))


def screen(args):
    destination = Path(args.out)
    if destination.exists() and any(destination.iterdir()):
        raise ValueError('refusing a nonempty output directory')
    destination.mkdir(parents=True, exist_ok=True)
    manifest = dict(run_tag=RUN_TAG, source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                    source_version='v2 interface/accounting correction; v1 evidence preserved',
                    dimensions=DIMENSION, parents=PARENTS, truth_tables=256,
                    horizon=HORIZON, probe_price=PRICE, budget=BUDGET,
                    attempts_per_tick=ATTEMPTS_PER_TICK, rows_per_probe=ROWS_PER_PROBE,
                    fits_operation_cap=FIT_CAP, seeds=list(range(args.seeds)),
                    families=args.families, modes=args.modes, arms=args.arms,
                    prior='Uniform support and independently uniform truth table; switch uniform6..10.',
                    acquisition='Buy if10*remaining_ticks*mean predictive Bayes risk on32 public unlabeled calibration inputs >2.',
                    qualification_blockers=['Cheap public rejection screen only; original five controls not ported.',
                       'Estimated word operations and wall time are logged; total compute fairness not established.',
                       'Noise/conflicting-source likelihood and hidden source identity not covered.',
                       'Known-label coordinate permutation tests layout transfer, not unknown symbol alignment.',
                       'Actions affect own evidence and budget; no physical motion/bank transition is modeled.',
                       'Fixed disclosed finite grammar; structure identification is not out-of-class rule invention.',
                       'No held-out data, Lean root, D1 or D2 claims.'])
    (destination / 'manifest.json').write_text(json.dumps(manifest, indent=2))
    summaries = []
    with (destination / 'decisions.jsonl').open('w') as out:
        for family in args.families:
            for mode in args.modes:
                for seed in range(args.seeds):
                    world = make_world(family, seed, mode)
                    candidate_schedule = None
                    for arm in args.arms:
                        if arm == 'candidate_masked' and candidate_schedule is None:
                            raise ValueError('masked diagnostic must follow candidate')
                        result, schedule = run_episode(world, arm, out,
                              candidate_schedule if arm == 'candidate_masked' else None)
                        summaries.append(result)
                        if arm == 'candidate':
                            candidate_schedule = schedule
                    out.flush()
                    print(json.dumps({'completed':dict(family=family, mode=mode, seed=seed),
                                      'summaries':summaries[-len(args.arms):]}), flush=True)
    aggregates = []
    for family in args.families:
        for arm in args.arms:
            group = [s for s in summaries if s['family']==family and s['arm']==arm]
            aggregates.append(dict(family=family, arm=arm, episodes=len(group),
               cost=sum(s['cost'] for s in group)/len(group),
               quality=sum(s['quality'] for s in group)/len(group),
               coverage=sum(s['coverage'] for s in group)/len(group),
               incomplete_fits=sum(s['compute']['incomplete_fits'] for s in group),
               wall_seconds=sum(s['wall_seconds'] for s in group)))
    (destination / 'summary.json').write_text(json.dumps(dict(manifest=manifest,
                      episodes=summaries, aggregate=aggregates), indent=2))
    print(json.dumps({'aggregate':aggregates}, indent=2))


def main():
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest='command', required=True)
    fixture = sub.add_parser('fixture')
    fixture.add_argument('path')
    scr = sub.add_parser('screen')
    scr.add_argument('--out', required=True)
    scr.add_argument('--seeds', type=int, default=8)
    scr.add_argument('--families', nargs='+', choices=FAMILIES, default=FAMILIES)
    scr.add_argument('--modes', nargs='+', choices=MODES, default=MODES)
    scr.add_argument('--arms', nargs='+', choices=['exact','candidate','candidate_masked','no_probe'],
                     default=['exact','candidate','candidate_masked','no_probe'])
    args = parser.parse_args()
    if args.command == 'fixture':
        raise SystemExit(fixture_check(args.path))
    screen(args)


if __name__ == '__main__':
    main()
