"""Tests of the round-4 documents that are generated from the committed result files: the
preregistration draft, the held-out command file and the report. They check that the
documents are current (they name the hashes of the code as it is now), that nothing is
locked, that the command file only ever names held-out seeds behind the guard, and that no
committed text names a machine-local path.

From the repo root: python -m pytest continual/tests/test_round4_documents.py -q
"""
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
CONTINUAL = os.path.dirname(HERE)
sys.path.insert(0, CONTINUAL)

import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402

ROOT4 = os.path.join(CONTINUAL, "results", "round4")
DRAFT = os.path.join(ROOT4, "PREREG_DRAFT.md")
COMMANDS = os.path.join(ROOT4, "heldout_commands.sh")
REPORT = os.path.join(ROOT4, "REPORT.md")


# The owner's words of 2026-12-09 (LOG.md, note N19), typed here a second time on purpose: the
# builder of the draft has its own copy, and the two must agree with the draft word for word.
OWNER_REASON = (
    "Claim 2 was dropped after inspecting dev results (seeds 0-4), before any held-out run: its rule was not met on either "
    "deciding benchmark (+2.55 and +2.93 vs 3.00 required). The claim-2 bound itself passed the coverage test; the drop "
    "reflects insufficient margin, not a defect. This decision was informed by dev data and is disclosed as such."
)
OWNER_FLOORS = "floors certify accuracy on the audit-pool (training-file) distribution, not the test file"


def _read(path):
    return open(path, encoding="utf-8").read()


def _flat(text):
    """The text with its line breaks and indents taken out, as a reader of the rendered page sees it."""
    return " ".join(text.split())


def _section(text, n):
    """Section n of the draft: from its heading to the next one."""
    parts = re.split(r"(?m)^## (\d+)\. .*$", text)
    return _flat(parts[parts.index(str(n)) + 1])


def test_the_draft_is_a_draft_and_nothing_is_locked():
    text = _read(DRAFT)
    assert "STATUS: DRAFT" in text.splitlines()
    assert not run_round4.is_locked(DRAFT)
    assert not os.path.exists(os.path.join(CONTINUAL, run_round4.LOCK_FILE))
    assert not os.path.exists(os.path.join(CONTINUAL, "PREREG_S1.md"))
    assert not os.path.exists(os.path.join(ROOT4, "heldout")), "no held-out result may exist"


def test_the_draft_names_the_hashes_of_the_code_as_it_is_now():
    text = _read(DRAFT)
    assert S.FROZEN_CODE_SHA256 == run_round4.code_sha256() and S.FROZEN_CODE_SHA256 in text
    assert S.DECLARATION_SHA256 in text and S.ADDENDUM_SHA256 in text
    assert run_round4.file_sha256(os.path.join(CONTINUAL, "summarize_round4.py")) in text, "the scoring code changed after the draft was built"
    assert S.FROZEN["run"] in text and S.FROZEN["run_cifar"] in text


def test_the_command_file_runs_the_frozen_settings_on_held_out_seeds_only():
    lines = [ln.strip() for ln in _read(COMMANDS).splitlines()]
    seeds = [ln for ln in lines if ln.startswith("SEEDS=")]
    assert seeds == ['SEEDS="' + " ".join(str(s) for s in S.HELDOUT_SEEDS) + '"']
    calls = [ln for ln in lines if "run_round4.py" in ln and not ln.startswith("#")]
    assert calls and all(ln.endswith("--seeds $SEEDS --heldout") for ln in calls)
    assert not any(re.search(r"--seeds\s+\d", ln) for ln in lines), "seeds are only ever given through SEEDS"
    variant = [ln for ln in calls if "--codec b1" in ln]
    assert len(variant) == 3 and all("--audit 600" in ln and "--charged" in ln for ln in variant)
    assert sum("--control" in ln for ln in calls) == 3
    # baseline (a) is run at the audit sizes of the preregistered claims only (LOG.md, note N17)
    want = {b: sorted({S.HELDOUT_A[c][b] for c in S.PREREGISTERED_CLAIMS}) for b in S.ALL_BENCHMARKS}
    for b in S.BENCHMARKS:
        got = sorted(int(re.search(r"--audit (\d+)", ln).group(1)) for ln in calls if f"--benchmark {b} --baseline r3" in ln)
        assert got == want[b]
    got = sorted(int(re.search(r"--audit (\d+)", ln).group(1)) for ln in calls if "--benchmark split_cifar10 --codec u8" in ln)
    assert got == want["split_cifar10"]
    assert len(calls) == 3 + 3 + sum(len(want[b]) for b in S.ALL_BENCHMARKS)


def test_the_draft_preregisters_claim_1_only_and_says_why_claim_2_was_dropped():
    """The owner's decision of 2026-12-09 (LOG.md, note N17)."""
    assert S.PREREGISTERED_CLAIMS == (1,)
    text = _read(DRAFT)
    assert "**One claim: claim 1.**" in text
    assert "**Claim 2 was dropped before any held-out run.**" in text and "- **Why.**" in text
    assert "**Split-MNIST and Permuted-MNIST decide the claim.**" in text
    assert "**Split CIFAR-10 is secondary.**" in text and "decides nothing" in text
    assert "Claim 2 holds on held-out" not in text and "## 5. Rule\n" in text
    # the two limitations the owner asked for, and no patch of lid.py
    assert "is NOT REPRODUCED.**" in text and "**`lid.py` has an empty-box weakness, and it is not patched.**" in text
    # the claim-1-only draft exists only because the bounds passed the coverage test
    cov = json.load(open(os.path.join(ROOT4, "logs", "17_bound_coverage.json")))
    assert cov["passes"] is True and cov["smoke"] is False
    assert cov["scenarios_passing"] == cov["scenarios"] and max(cov["worst_miss_rate"].values()) <= 0.05
    assert "**The bounds pass.**" in text
    commands = _read(COMMANDS)
    assert "Claim 2 was dropped before any held-out run" in commands


def test_the_reason_for_dropping_claim_2_is_the_owners_word_for_word():
    """The owner's answer of 2026-12-09 to the claim-1-only draft (LOG.md, note N19)."""
    text = _read(DRAFT)
    one, eleven = _section(text, 1), _section(text, 11)
    assert "- **Why.** " + OWNER_REASON + " - **About these words.**" in one, "the Why bullet is the owner's text and nothing else"
    assert '"' + OWNER_REASON + '"' in eleven and "**Settled: the reason for dropping claim 2.**" in eleven
    assert _flat(text).count(OWNER_REASON) == 2
    # the reason the earlier draft gave, worded by the session that built it, is gone
    for old in ("to be confirmed by the owner", "Confirm or correct", "Not because the bound is faulty", "against the 3.00 needed"):
        assert old not in text
    assert _flat(text).count("not expected to hold") == 1  # once, where section 12 names the sentence as gone
    assert 'Its sentence "It was not expected to hold on held-out." is gone.' in _section(text, 12)
    # every fact the reason names, against the committed result files
    add = json.load(open(os.path.join(ROOT4, "summary_round4.json")))["addendum"]["benchmarks"]
    margins = [add[b]["margin2"] for b in S.BENCHMARKS]
    assert [f"{m['mean']:+.2f}" for m in margins] == ["+2.55", "+2.93"] and f"{S.MARGIN:.2f}" == "3.00"
    assert all(m["met"] is False and len(m["per_seed"]) == 5 for m in margins) and S.SEEDS == [0, 1, 2, 3, 4]
    cov = json.load(open(os.path.join(ROOT4, "logs", "17_bound_coverage.json")))
    assert cov["passes"] is True and cov["worst_miss_rate"]["claim2"] <= 0.05
    assert not os.path.exists(os.path.join(ROOT4, "heldout"))
    # the report gives the same words
    assert '"' + OWNER_REASON + '"' in _flat(_read(REPORT))


def test_the_draft_says_floors_certify_accuracy_on_the_audit_pool_distribution_not_the_test_file():
    """Asked for by the owner on 2026-12-09, in the wording of the claim and in section 10."""
    text = _read(DRAFT)
    one, ten = _section(text, 1), _section(text, 10)
    claim = one[one.index("- **Claim 1 (per-task floors, shared 95%).**"):one.index("- **Split-MNIST and Permuted-MNIST decide the claim.**")]
    assert "**The " + OWNER_FLOORS + ".**" in claim
    assert "- **F" + OWNER_FLOORS[1:] + ".**" in ten
    assert "- **F" + OWNER_FLOORS[1:] + ".**" in _flat(_read(REPORT))


def test_every_point_put_to_the_owner_is_settled_and_none_reads_as_open():
    """The owner accepted the resolutions of points 2 to 8 on 2026-12-09 (LOG.md, note N20)."""
    text = _read(DRAFT)
    eleven = _section(text, 11)
    assert "## 11. Points put to the owner before locking (all settled)\n" in text and eleven.startswith("Nothing is open.")
    points = re.split(r" (?=[1-8]\. \*\*)", eleven)[1:]
    assert [p[0] for p in points] == list("12345678")
    assert all("**Settled" in p for p in points), "a point is not marked settled"
    for old in ("What is left", "The owner may want to say", "Confirm or correct", "Open points for the owner"):
        assert old not in text
    # the resolutions keep the draft as it was: nothing that is fixed has moved
    assert S.FROZEN_CODE_SHA256 == run_round4.code_sha256() and S.MARGIN == 3.0 and S.MAX_BAD_RUNS == 3
    assert S.HELDOUT_SEEDS == list(range(100, 120)) and S.BASELINE_B_REPRODUCED is False


def test_the_reading_of_a_margin_of_exactly_3_is_the_declarations_and_the_codes():
    """Section 5 of the draft quotes the declaration's rule and says what the scoring code does."""
    five = _section(_read(DRAFT), 5)
    declaration = _flat(_read(os.path.join(ROOT4, "DECLARATION.md")))
    assert run_round4.file_sha256(os.path.join(ROOT4, "DECLARATION.md")) == S.DECLARATION_SHA256
    for quote in ("its F1 is at least 3.0 points above the F1 of baseline (a)", "Means are compared unrounded."):
        assert '"' + quote + '"' in five and quote in declaration
    assert "a margin of exactly 3.0 meets the rule" in five and "No tolerance and no rounding step is added." in five
    assert "A margin that prints as 3.00 and is below 3.0 unrounded is a miss." in five
    # the comparison itself, on the means as numpy gives them: at the bar is met, a hair under is not
    assert (3.0 >= S.MARGIN) and not (3.0 - 1e-12 >= S.MARGIN) and f"{3.0 - 1e-12:+.2f}" == "+3.00"
    import inspect
    source = inspect.getsource(S.heldout_scores)
    assert "met = all(m >= MARGIN for b in names for m in margins[b].values())" in source
    assert 'margins[b] = {"over_a": 100 * (res["frozen"][key] - res[f"a_claim{claim}"][key])}' in source
    assert "summary_heldout.json" in _read(COMMANDS)


def test_a_baseline_that_was_not_reproduced_is_not_run_and_not_claimed_against():
    assert S.BASELINE_B_REPRODUCED is False  # the outcome of the reproduction check (addendum 1, section D)
    calls = [ln for ln in _read(COMMANDS).splitlines() if not ln.lstrip().startswith("#")]
    assert not any("--baseline lid" in ln for ln in calls)
    for path in (DRAFT, REPORT):
        text = _read(path)
        assert "NOT REPRODUCED" in text
        assert re.search(r"[Nn]o claim of beating (it|baseline \(b\)) is made", text)


def test_the_report_says_what_was_not_done():
    text = _read(REPORT)
    assert "No held-out seed was run. Nothing is locked. Nothing is merged." in text


def test_no_committed_text_of_round_4_names_a_machine_local_path():
    tracked = subprocess.run(["git", "ls-files", "continual"], cwd=os.path.dirname(CONTINUAL), capture_output=True, text=True).stdout.split("\n")
    bad = []
    for rel in tracked:
        if not rel or not rel.endswith((".md", ".json", ".txt", ".log", ".sh", ".py")):
            continue
        path = os.path.join(os.path.dirname(CONTINUAL), rel)
        if not os.path.exists(path):
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        if re.search(r"/Users/[A-Za-z]|/home/[a-z]|/private/tmp/", text) and not rel.endswith("test_round4_documents.py"):
            bad.append(rel)
    assert bad == []
