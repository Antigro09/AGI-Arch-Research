#!/usr/bin/env python3
"""Independent public I regressions; no candidate/planner imports.

Reference prior: uniformly choose a 3-element support among 6 coordinates and
then an arbitrary 8-bit truth table.  These are 5,120 equally weighted latent
models, including multiple representations of lower-order functions.  This is
public development verification, not D1, D2, Lean, or an F4 pass.
"""
from __future__ import annotations

import argparse
import hashlib
import itertools
import json
from pathlib import Path
import random
from fractions import Fraction


D = 6
K = 3
SUPPORTS = tuple(itertools.combinations(range(D), K))
MODEL_COUNT = len(SUPPORTS) * (1 << (1 << K))
SEED = 20261207


def pattern(x: int, support: tuple[int, ...]) -> int:
    return sum(((x >> coordinate) & 1) << j
               for j, coordinate in enumerate(support))


def canonical_rows(rows: list[dict]) -> list[dict]:
    """Deduplicate source events, not equal-valued independent observations."""
    result, by_source = [], {}
    for row in rows:
        source = row['source_id']
        label = row['label']
        if label is not None and label not in (0, 1):
            raise ValueError('invalid label')
        if not isinstance(row['x'], int) or not 0 <= row['x'] < 1 << D:
            raise ValueError('invalid actuator vector')
        if not isinstance(row['timestamp'], int) or row['timestamp'] < 0:
            raise ValueError('invalid timestamp')
        content = (row['timestamp'], row['x'], label)
        if source in by_source:
            if by_source[source] != content:
                raise ValueError('one source_id has conflicting content')
            continue
        by_source[source] = content
        if label is not None:
            result.append(dict(row))
    return result


def enumerate_models() -> list[tuple[int, int, int]]:
    """Enumerate every complete truth table and its 64-bit output vector."""
    out = []
    for support_index, support in enumerate(SUPPORTS):
        projections = [pattern(x, support) for x in range(1 << D)]
        for table in range(1 << (1 << K)):
            output_vector = sum(((table >> p) & 1) << x
                                for x, p in enumerate(projections))
            out.append((support_index, table, output_vector))
    assert len(out) == 5120
    return out


def exact_reference(rows: list[dict], models: list[tuple[int, int, int]]) -> dict:
    """Filter complete models directly; no conflict graph or support search."""
    unique = canonical_rows(rows)
    observed, positive = 0, 0
    inconsistent = False
    for row in unique:
        bit = 1 << row['x']
        if observed & bit and bool(positive & bit) != bool(row['label']):
            inconsistent = True
        observed |= bit
        if row['label']:
            positive |= bit
    survivors = [] if inconsistent else [
        model for model in models if (model[2] ^ positive) & observed == 0
    ]
    total = len(survivors)
    counts = [sum((model[2] >> x) & 1 for model in survivors)
              for x in range(1 << D)]
    probabilities = [n / total for n in counts] if total else [None] * (1 << D)
    predictions = [int(2 * n >= total) for n in counts] if total else [None] * (1 << D)
    return {
        'model_count': total,
        'support_count': len({model[0] for model in survivors}),
        'evidence': total / MODEL_COUNT,
        'target_positive_model_counts': counts,
        'probabilities': probabilities,
        'predictions': predictions,
        'actions': [None if p is None else p + 1 for p in predictions],
        'complete': True,
        'unique_informative_sources': len(unique),
        'distinct_actuator_vectors': observed.bit_count(),
    }


def independent_marginal_formula(rows: list[dict]) -> dict:
    """A second derivation: integrate unknown table bits per support exactly."""
    unique = canonical_rows(rows)
    total = 0
    support_count = 0
    positives = [0] * (1 << D)
    evidence = Fraction(0)
    for support in SUPPORTS:
        assigned: dict[int, int] = {}
        consistent = True
        for row in unique:
            p = pattern(row['x'], support)
            if p in assigned and assigned[p] != row['label']:
                consistent = False
                break
            assigned[p] = row['label']
        if not consistent:
            continue
        support_count += 1
        free_bits = (1 << K) - len(assigned)
        completions = 1 << free_bits
        total += completions
        evidence += Fraction(1, len(SUPPORTS) * (1 << len(assigned)))
        for x in range(1 << D):
            p = pattern(x, support)
            if p in assigned:
                positives[x] += completions * assigned[p]
            else:
                positives[x] += completions // 2
    assert evidence == Fraction(total, MODEL_COUNT)
    return {'model_count': total, 'support_count': support_count,
            'target_positive_model_counts': positives,
            'evidence_fraction': [evidence.numerator, evidence.denominator]}


def partial_table_exhaustion() -> dict:
    """Check every ternary partial assignment of an eight-entry truth table."""
    cases = 0
    predictions = 0
    for assignments in itertools.product((-1, 0, 1), repeat=8):
        complete = [table for table in range(256) if all(
            value == -1 or ((table >> p) & 1) == value
            for p, value in enumerate(assignments))]
        free = assignments.count(-1)
        assert len(complete) == 1 << free
        for p, value in enumerate(assignments):
            expected = ((1 << free) * value if value != -1 else (1 << free) // 2)
            assert sum((table >> p) & 1 for table in complete) == expected
            predictions += 1
        cases += 1
    return {'partial_tables': cases, 'conditional_count_checks': predictions}


def fixtures(models: list[tuple[int, int, int]]) -> tuple[dict, dict]:
    rng = random.Random(SEED)
    cases = []
    duplicates = erasures = paid_attempts = charged = comparisons = 0
    for case_id in range(100):
        support = SUPPORTS[rng.randrange(len(SUPPORTS))]
        table = rng.randrange(256)
        rows, attempts = [], []
        count = case_id % 5
        seen_at_tick: set[int] = set()
        for attempt in range(count):
            timestamp = attempt // 2
            if attempt % 2 == 0:
                seen_at_tick = set()
            query = (case_id + attempt // 2) % 4
            erased = query not in seen_at_tick and rng.random() < 0.25
            seen_at_tick.add(query)
            attempt_id = f'c{case_id}:a{attempt}'
            attempts.append({'attempt_id': attempt_id, 'timestamp': timestamp,
                             'query': query, 'price': 2, 'erased': erased})
            paid_attempts += 1
            charged += 2
            if erased:
                rows.append({'source_id': attempt_id + ':erasure',
                             'timestamp': timestamp, 'x': rng.randrange(64), 'label': None})
                erasures += 1
                continue
            for r in range(12):
                x = rng.randrange(64)
                label = (table >> pattern(x, support)) & 1
                row = {'source_id': attempt_id + f':r{r}',
                       'timestamp': timestamp, 'x': x, 'label': label}
                rows.append(row)
                if (case_id + r + attempt) % 4 == 0:
                    rows.append(dict(row))
                    duplicates += 1
        assert len(attempts) <= 4
        assert sum(a['price'] for a in attempts) <= 8
        assert all(sum(a['timestamp'] == t for a in attempts) <= 2 for t in range(16))
        expected = exact_reference(rows, models)
        marginal = independent_marginal_formula(rows)
        for key in ('model_count', 'support_count', 'target_positive_model_counts'):
            assert expected[key] == marginal[key], (case_id, key)
        assert expected['evidence'] == float(Fraction(*marginal['evidence_fraction']))
        comparisons += 64
        cases.append({'case_id': case_id, 'rows': rows, 'attempts': attempts,
                      'targets': list(range(64)), 'expected': expected})
    return ({'schema_version': 1, 'dimension': D, 'parent_count': K,
             'prior': 'uniform_over_support_and_all_256_truth_tables',
             'seed': SEED, 'cases': cases},
            {'histories': len(cases), 'conditional_target_checks': comparisons,
             'duplicate_rows': duplicates, 'erasures': erasures,
             'paid_attempts': paid_attempts, 'charged_units': charged})


def decision_reversal(models: list[tuple[int, int, int]]) -> dict:
    support = (0, 1, 2)
    laws = {'coordinate_0': 0xAA, 'coordinate_1': 0xCC}
    shared = [{'source_id': 'shared:0', 'timestamp': 0, 'x': 0, 'label': 0}]
    assert all(((table >> pattern(0, support)) & 1) == 0 for table in laws.values())
    target = probe = 1
    outcomes = {}
    for name, table in laws.items():
        reply = (table >> pattern(probe, support)) & 1
        after = exact_reference(shared + [{'source_id': 'probe:0',
                                           'timestamp': 1, 'x': probe,
                                           'label': reply}], models)
        assert after['probabilities'][target] == reply
        assert after['actions'][target] == reply + 1
        outcomes[name] = {'paid_reply': reply, 'posterior_target_probability': reply,
                          'action': reply + 1, 'compatible_models': after['model_count']}
    assert outcomes['coordinate_0']['action'] != outcomes['coordinate_1']['action']
    before = exact_reference(shared, models)
    assert before['model_count'] == 2560
    assert before['probabilities'][target] == 0.25
    return {'shared_current_observation': shared[0], 'shared_target': target,
            'probe': probe, 'probe_price': 2, 'prior_target_probability': 0.25,
            'outcomes': outcomes,
            'scope': 'Known-class decision reversal; exact Bayesian control has same information.'}


def contradiction_reset() -> dict:
    support = {0, 1}
    epoch = 0
    spent = 0
    paid_ids: set[str] = set()
    per_tick: dict[int, int] = {}
    violations: set[int] = set()
    closed = []
    states = []

    def observe(allowed: set[int]) -> None:
        nonlocal support
        support &= allowed
        if not support:
            violations.add(epoch)
        states.append({'epoch': epoch, 'support': sorted(support), 'spent': spent,
                       'violated_epochs': sorted(violations)})

    def purchase(source: str, timestamp: int, reply: set[int] | None) -> None:
        nonlocal spent
        if source in paid_ids:
            raise ValueError('duplicate paid attempt')
        if spent + 2 > 8 or per_tick.get(timestamp, 0) >= 2:
            raise ValueError('attempt or budget cap')
        paid_ids.add(source)
        per_tick[timestamp] = per_tick.get(timestamp, 0) + 1
        spent += 2
        if reply is not None:
            observe(reply)

    observe({0})
    purchase('paid:0', 0, {1})
    assert support == set() and spent == 2 and violations == {0}
    observe({1})
    assert support == set()
    purchase('paid:1', 1, None)
    assert support == set() and spent == 4
    closed.append({'epoch': epoch, 'support': sorted(support), 'contradictory': True})
    epoch += 1  # Explicit trusted reset, not an ordinary packet.
    support = {0, 1}
    assert spent == 4 and violations == {0} and closed[0]['support'] == []
    observe({1})
    assert support == {1} and spent == 4 and violations == {0}
    duplicate_rejected = False
    try:
        purchase('paid:1', 1, None)
    except ValueError:
        duplicate_rejected = True
    assert duplicate_rejected and spent == 4
    purchase('paid:2', 2, {1})
    purchase('paid:3', 2, None)
    over_budget_rejected = False
    try:
        purchase('paid:4', 3, None)
    except ValueError:
        over_budget_rejected = True
    assert over_budget_rejected and spent == 8 and len(paid_ids) == 4
    assert all(n <= 2 for n in per_tick.values())
    return {'states': states, 'closed_segments': closed, 'final_spend': spent,
            'paid_attempts': len(paid_ids), 'violation_history': sorted(violations),
            'duplicate_charge_rejected': duplicate_rejected,
            'budget_overrun_rejected': over_budget_rejected,
            'scope': 'Independent public state-machine regression; not a Lean theorem.'}


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument('--out', type=Path, default=Path(__file__).parent)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    models = enumerate_models()
    table_checks = partial_table_exhaustion()
    fixture, history_checks = fixtures(models)
    duplicate_rejected = False
    try:
        canonical_rows([{'source_id': 's', 'timestamp': 0, 'x': 0, 'label': 0},
                        {'source_id': 's', 'timestamp': 0, 'x': 0, 'label': 1}])
    except ValueError:
        duplicate_rejected = True
    assert duplicate_rejected
    contradictory = [{'source_id': 'a', 'timestamp': 0, 'x': 3, 'label': 0},
                     {'source_id': 'b', 'timestamp': 1, 'x': 3, 'label': 1}]
    assert exact_reference(contradictory, models)['model_count'] == 0
    fixture_path = args.out / 'pilot_i_small_fixtures.json'
    fixture_bytes = (json.dumps(fixture, separators=(',', ':'), sort_keys=True) + '\n').encode()
    fixture_path.write_bytes(fixture_bytes)
    result = {
        'scope': 'public development regression only; no D1/D2/formal/F4 PASS',
        'status': 'passed', 'models_enumerated': len(models),
        'partial_table_checks': table_checks, 'history_checks': history_checks,
        'conflicting_source_id_rejected': duplicate_rejected,
        'contradictory_full_prefix_has_zero_models': True,
        'decision_reversal': decision_reversal(models),
        'contradiction_reset': contradiction_reset(),
        'source_sha256': hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        'fixtures_sha256': hashlib.sha256(fixture_bytes).hexdigest(),
        'candidate_comparison': 'pending external independent comparison',
    }
    result_path = args.out / 'pilot_i_independent_result.json'
    result_path.write_text(json.dumps(result, indent=2, sort_keys=True) + '\n')
    print(json.dumps(result, sort_keys=True))
    print(json.dumps({'result_path': str(result_path),
                      'result_sha256': hashlib.sha256(result_path.read_bytes()).hexdigest()}))


if __name__ == '__main__':
    main()
