"""Independent minimax and channel replay. No import from generator or Lean.

Native fields are consumed only after all expected fields and flags are derived.
"""
from collections import Counter, defaultdict
from functools import lru_cache

ACTIONS = tuple(range(4))
TYPES = tuple(range(4))
PRICE = (0, 1, 1, 3)
MAX_LOSS = 12
ROUND_FIELDS = ("budget", "candidate_mask", "passive_action", "passive_risk",
                "admissible_mask", "query_plus_one", "certificate", "received_plus_one",
                "attempts", "spend", "action", "regret", "offer0", "offer1", "offer2", "offer3")
EPISODE_FIELDS = ("total_loss", "total_spend", "total_regret", "total_certificate")


def loss(w, g, a):
    target = ((w & 3) + 2 * g) & 3
    return 0 if a == target else MAX_LOSS


def reply(w, q):
    return (0, w & 1, (w >> 1) & 1, w & 3)[q]


def group_errors(w, row):
    g, e = row[:2]
    low, high, nuisance = w & 1, (w >> 1) & 1, (w >> 2) & 1
    predictions = [v ^ (e & 1) for v in (low, low, high, nuisance, low ^ high)]
    readings = row[7:12]
    differs = [v != 0 and v - 1 != expected for v, expected in zip(readings, predictions)]
    # Repeated copies are copies of the first reading inside the original group.
    grouped = [any([differs[0], differs[1]] + [differs[0]] * row[6]), *differs[2:]]
    return sum(grouped[:g])


@lru_cache(maxsize=8192)
def minimax(worlds, goal):
    actions = [(max((loss(w, goal, a) for w in worlds), default=0), a) for a in ACTIONS]
    return min(actions)


def split(worlds, q):
    return [tuple(w for w in worlds if reply(w, q) == value) for value in range(4)]


@lru_cache(maxsize=32768)
def tree_minimum(worlds, goal, queries, budget, erase):
    risks = [minimax(worlds, goal)[0]]
    for q in queries:
        if (erase + 1) * PRICE[q] > budget:
            continue
        children = [c for c in split(worlds, q) if c]
        rest = tuple(other for other in queries if other != q)
        if children:
            risks.append(max(n * PRICE[q] + tree_minimum(cell, goal, rest,
                                 budget - n * PRICE[q], erase)
                             for cell in children for n in range(1, erase + 2)))
    return min(risks)


@lru_cache(maxsize=8192)
def policy(size, budget, public):
    _, _, goal, cap, erase, menu = public[:6]
    compatible = tuple(w for w in range(size) if group_errors(w, public) <= cap)
    passive, fallback = minimax(compatible, goal)
    legal = tuple(q for q in TYPES if menu & (1 << q))
    affordable = tuple(q for q in legal if PRICE[q] * (erase + 1) <= budget)
    offers = tuple(PRICE[q] * (erase + 1) + max(minimax(cell, goal)[0]
                   for cell in split(compatible, q)) for q in TYPES)
    # Full enumeration. Order -1,0,... ensures ties go to passive, then low ID.
    certificate, selected = min([(passive, -1)] + [(offers[q], q) for q in affordable])
    return compatible, fallback, passive, legal, affordable, offers, certificate, selected


def replay_step(size, budget, row):
    _, _, goal, cap, erase = row[:5]
    truth, planes, payloads = row[12:]
    beliefs, fallback, passive, legal, affordable, offers, cert, q = policy(size, budget, tuple(row[:12]))
    # Decode the actual availability flags and payload for every type, including
    # unaffordable and unchosen ones. All legal types enter the formal premise.
    tapes = [tuple(bool(planes & (1 << (3*j+i))) for i in range(erase + 1)) for j in TYPES]
    pl = [(payloads >> (2*j)) & 3 for j in TYPES]
    reasons = []
    if not 0 <= truth < size:
        reasons.append("unseen_truth")
    errors = group_errors(truth, row)
    if errors > cap:
        reasons.append("too_many_fault_groups")
    if any(not any(tapes[j]) for j in legal):
        reasons.append("erasure_violation")
    if any(pl[j] != reply(truth, j) for j in legal):
        reasons.append("payload_violation")
    attempts, received, spend, action = 0, 0, 0, fallback
    if q >= 0:
        for attempt, delivered in enumerate(tapes[q], 1):
            attempts = attempt
            if delivered:
                received = pl[q] + 1
                action = minimax(split(beliefs, q)[pl[q]], goal)[1]
                break
        spend = attempts * PRICE[q]
    regret = loss(truth, goal, action)
    predicted = [budget, sum(1 << w for w in beliefs), fallback, passive,
                 sum(1 << j for j in affordable), q+1, cert, received, attempts,
                 spend, action, regret, *offers]
    meta = dict(reasons=reasons, errors=errors, legal=legal, beliefs=beliefs, price=PRICE[q] if q >= 0 else 0,
                stale_delivered=bool(received and pl[q] != reply(truth, q)))
    return predicted, meta


class Score:
    def __init__(self):
        self.by_panel = defaultdict(Counter)
        self.violations = Counter()
        self.examples = []
        self.witnesses = {}
        self.tree_rows = []
        self.duplicate_pair = None

    def error(self, name, label, expected=None, actual=None):
        self.violations[name] += 1
        if len(self.examples) < 20:
            self.examples.append(dict(issue=name, case=label, expected=expected, actual=actual))

    def match(self, name, lab, exp, observed):
        if exp != observed:
            self.error(name, lab, exp, observed)

    def episode(self, panel, idx, size, initial, rows, native):
        lab = [panel, idx]
        counts = self.by_panel[panel]
        counts["episodes"] += 1
        if len(native) != len(EPISODE_FIELDS) + len(ROUND_FIELDS) * len(rows):
            self.error("native_width", lab, 4 + 16*len(rows), len(native))
            return []
        remain = initial
        total_spend = total_regret = total_cert = total_passive = flag_bound = flagged = 0
        reasons_by_round = []
        for t, row in enumerate(rows):
            wanted, meta = replay_step(size, remain, row)
            actual = native[4+16*t:4+16*(t+1)]
            for name, desired_value, observed_value in zip(ROUND_FIELDS, wanted, actual):
                self.match("native_" + name, lab + [t], desired_value, observed_value)
            b, cm, fallback, passive, adm, picked, cert, delivery, attempts, spent, action, regret = actual[:12]
            reason = meta["reasons"]
            reasons_by_round.append(reason)
            counts["rounds"] += 1
            counts["out_of_contract" if reason else "in_contract"] += 1
            counts.update(reason)
            counts["admitted_two_or_more_fault_groups"] += int(meta["errors"] >= 2 and not reason)
            counts["empty_candidate"] += int(cm == 0)
            counts["chosen"] += int(picked != 0)
            counts["delivered_stale_selected"] += int(meta["stale_delivered"])
            counts["charged_erased_attempts"] += (attempts - int(bool(delivery))) if spent else 0
            counts["attempts"] += attempts
            counts["price_paid"] += spent
            counts["decision_loss"] += regret
            counts["wrong_actions"] += int(regret != 0)
            counts["changed_action"] += int(action != fallback)
            if spent > remain:
                self.error("round_overspend", lab+[t])
            if attempts > row[4]+1:
                self.error("attempt_cap", lab+[t])
            if action not in ACTIONS or (picked and (picked-1 not in meta["legal"] or not adm & (1 << (picked-1)))):
                self.error("illegal_action_or_offer", lab+[t])
            if not reason and regret + spent > cert:
                self.error("in_contract_round_bound", lab+[t])
            if cert > passive:
                self.error("passive_certificate_bound", lab+[t])
            if picked and PRICE[picked-1] * attempts != spent:
                self.error("retry_charge", lab+[t])
            if panel == "duplicates":
                if idx % 2 == 0:
                    self.duplicate_pair = native[:]
                else:
                    counts["duplicate_pairs"] += 1
                    self.match("duplicate_invariance", lab, self.duplicate_pair, native)
            if panel == "trees":
                tree = tree_minimum(meta["beliefs"], row[2], meta["legal"], remain, row[4])
                self.tree_rows.append(dict(case=idx, one_type=cert, adaptive_tree=tree, gap=cert-tree))
                if tree > cert:
                    self.error("tree_worse_than_one_type", lab)
            # Publicly identical, all-missing, full-menu, E=0, b=3,
            # cap=goal=epoch=0. Require different actual actions, same public row.
            if (panel == "sensors" and size == 8 and remain == 3 and row[:7] == [4,0,0,0,0,15,0]
                    and not any(row[7:12]) and row[12] in (0, 1) and not reason
                    and picked and cert < passive):
                self.witnesses["paid_world_" + str(row[12])] = dict(case=lab+[t], public=row[:12],
                    truth=row[12], passive=passive, certified=cert, action=action, price=spent)
            if (panel == "channels" and "no_useful" not in self.witnesses and cm == 255 and
                    row[5] == 129 and not reason and remain == 9 and row[2] == 0 and
                    not picked and cert == passive == 12):
                self.witnesses["no_useful"] = dict(case=lab+[t], public=row[:12], truth=row[12],
                    passive=passive, certified=cert, action=action, admissible_mask=adm)
            flagged += bool(reason)
            flag_bound += MAX_LOSS if reason else passive
            total_spend += spent
            total_regret += regret
            total_cert += cert
            total_passive += passive
            remain -= spent
        totals = [total_spend+total_regret, total_spend, total_regret, total_cert]
        for field, expected, value in zip(EPISODE_FIELDS, totals, native):
            self.match("episode_" + field, lab, expected, value)
        if total_spend > initial:
            self.error("episode_overspend", lab)
        if not flagged and (native[0] > native[3] or native[3] > total_passive):
            self.error("in_contract_episode_bound", lab)
        if native[0] > flag_bound + initial:
            self.error("flagged_loss_bound", lab)
        counts["all_in_contract_episodes"] += int(flagged == 0)
        counts["mixed_contract_episodes"] += int(0 < flagged < len(rows))
        counts["flagged_case_above_native_certificate"] += int(flagged > 0 and native[0] > native[3])
        return reasons_by_round

    def result(self, public):
        totals = sum(self.by_panel.values(), Counter())
        if not public:
            expected_panels = dict(sensors=(15408,15408), channels=(48384,48384),
                independent=(3024,3024), duplicates=(2916,2916), trees=(144,144), episodes=(750,2250))
            for panel, (episodes, rounds) in expected_panels.items():
                self.match("grid_episodes", [panel], episodes, self.by_panel[panel]["episodes"])
                self.match("grid_rounds", [panel], rounds, self.by_panel[panel]["rounds"])
            for gate in ("admitted_two_or_more_fault_groups", "empty_candidate", "delivered_stale_selected",
                         "charged_erased_attempts", "unseen_truth", "mixed_contract_episodes"):
                if not totals[gate]:
                    self.error("missing_" + gate, [])
            self.match("paired_duplicates", [], 1458, totals["duplicate_pairs"])
            a, b = [self.witnesses.get("paid_world_" + str(i), {}) for i in range(2)]
            if (not a or not b or a["public"] != b["public"] or a["action"] == b["action"]
                    or "no_useful" not in self.witnesses):
                self.error("missing_required_witness", [])
        hist = Counter(t["gap"] for t in self.tree_rows)
        return dict(status="FAIL" if self.violations else "PASS", panels=dict(self.by_panel),
                    total=totals, witnesses=self.witnesses, tree_gap_histogram=hist,
                    divergence_counts=self.violations, first_divergences=self.examples)
