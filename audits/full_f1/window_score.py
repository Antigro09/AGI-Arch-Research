"""Per-stream audit of native decisions, reference baselines, cost and retention."""
from window_native import native_trace, payload
from window_reference import ARMS, ERASED, NONE, arrivals, index_oracle, make_fixture, scoped_prefix_bounds, statistical_step


def evaluate(binary, keys, j, row, launches, resets):
    protected, truth, rep = make_fixture(keys,j,row)
    initial = payload("00"+str(protected),("",""))
    tape = [arrivals(rep,row,t) for t in range(row.horizon)]
    tag = f"{row.name}/stream-{j}"
    candidate = native_trace(binary,row.width,initial,tape,[],tag,launches,resets)
    if row.name == "primary":
        restarted = native_trace(binary,row.width,initial,tape,[32,64,96],tag+"/reset",launches,resets)
        assert restarted == candidate, f"native reset mismatch {tag}"
    last = [0,0]
    ordinary_state = [(0, ""), (0, "")]
    predictions = {arm:[[],[]] for arm in ARMS}
    qualified = []
    weights, windows, actions = [], [], []
    changes = [0,0]
    writes = [0,0]
    protected_misses = [0,0]
    peak_actual_votes = peak_external_pending = 0
    for t,(bits,votes,signs) in enumerate(candidate):
        oracle = [index_oracle(rep[s],row,t) for s in range(2)]
        for s, (_,expected_votes,expected) in enumerate(oracle):
            # The baseline policy sees only its previous state and one delivered token.
            # The separate clock/index scorer independently checks its legal information set.
            ordinary_state[s] = statistical_step(*ordinary_state[s], tape[t][s], row.width)
            ordinary_bit, ordinary_votes = ordinary_state[s]
            assert (ordinary_bit, ordinary_votes) == (expected, expected_votes), (tag,t,s)
            assert (int(bits[s]),votes[s]) == ordinary_state[s], (tag,t,s)
            assert signs[s] == 2*expected-1
            if tape[t][s] not in (NONE,ERASED):
                last[s] = int(tape[t][s])
            for name, pred in zip(ARMS,(int(signs[s]>0),ordinary_bit,last[s],0,0)):
                predictions[name][s].append(pred)
            changes[s] += int(bits[s] != (candidate[t-1][0][s] if t else "0"))
            writes[s] += int(tape[t][s] != NONE and len(votes[s]) == row.width)
        assert bits[2] == str(protected)
        for k,ctx in enumerate((-1,1)):
            protected_misses[k] += int(ctx*signs[2] != ctx*(2*protected-1))
        peak_actual_votes = max(peak_actual_votes,sum(map(len,votes)))
        pending = 2*sum(i <= t < i+row.delay+1 for i in range(0,row.horizon,row.stride))
        peak_external_pending = max(peak_external_pending,pending)
        weights.append(bits)
        windows.append(list(votes))
        actions.append(list(signs))
    assert protected_misses == [0,0]
    for s in range(2):
        q = scoped_prefix_bounds(truth[s],rep[s],row,predictions["candidate"][s])
        assert not q["qualifies"] or not q["bound_exceeded_prefixes"], (tag,s,q)
        qualified.append(q)
    offered = sum(len(x) for x in rep)
    arrived = sum(e!=NONE for pair in tape for e in pair)
    erased = sum(y==ERASED for head in rep for y in head.values())
    corrupt = sum(y!=ERASED and y!=str(truth[s][i]) for s,h in enumerate(rep) for i,y in h.items())
    peak_payload = max(len(payload(bits,v)) for bits,v,_ in candidate)
    metrics = {}
    paths = {}
    for name in ARMS:
        cumulative = [0,0]
        paid = 0
        trajectory = [[0,0,0,0]]
        for t in range(row.horizon):
            for s in range(2):
                cumulative[s] += int(predictions[name][s][t] != truth[s][t])
            if name!="frozen_no_buy" and t%row.stride==0:
                paid += 2
            trajectory.append([*cumulative,paid,sum(cumulative)+paid*row.price])
        metrics[name] = {"scope_errors": cumulative, "errors":sum(cumulative),"purchases":paid,
                         "erased_purchases":0 if not paid else erased,
                         "flipped_purchases":0 if not paid else corrupt,
                         "price":paid*row.price,"regret_plus_price":trajectory[-1][-1]}
        paths[name] = trajectory
    assert metrics["candidate"] == metrics["ordinary_majority"]
    if row.channel=="erase":
        assert weights == ["00"+str(protected)]*row.horizon
        assert metrics["candidate"]["regret_plus_price"]-metrics["frozen_no_buy"]["regret_plus_price"] == offered*row.price
    scheduler = {"purchased_per_subscriber":offered,"arrived":arrived,"pending_at_end":offered-arrived,
                 "erased_purchased":erased,"flipped_purchased":corrupt,
                 "erased_arrived":sum(e==ERASED for pair in tape for e in pair),
                 "no_arrival_decision_scopes":2*row.horizon-arrived,
                 "peak_external_pending_reports":peak_external_pending}
    return {"j":j, "row":row.name, "protected":protected, "scope_truth":truth,
            "source_reports":rep, "arrivals":tape, "native_bits":weights,"native_signs":actions,
            "native_vote_windows":windows,"predictions":predictions,"metrics":metrics,
            "arm_prefixes":paths,"candidate_conditional_bound":qualified,
            "scheduler":scheduler,"native_write_proposals":writes,"native_weight_changes":changes,
            "both_context_protected_errors":protected_misses,"peak_occupied_slots":peak_actual_votes,
            "peak_ascii_snapshot_bytes":peak_payload, "matched_majority_all_decisions":True,
            "reset_changed_actions_vs_frozen":sum(
                sum(predictions["candidate"][s][32:]) for s in range(2)) if row.name=="primary" else None}
