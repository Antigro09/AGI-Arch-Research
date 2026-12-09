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


def _read(path):
    return open(path, encoding="utf-8").read()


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
