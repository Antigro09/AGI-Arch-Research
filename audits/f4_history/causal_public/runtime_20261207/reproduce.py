#!/usr/bin/env python3
"""Recheck pinned historical Lean sources without altering repository artifacts.

Requires Python 3.9+, git, and the exact native Lean/Lake release on PATH (or
--lean-bin). Uses only the Python standard library. No installation or network
access is performed. All builds run in a fresh git-archive copy under --output.

Exit 0: strict checks and rebuilt frozen artifact identities pass.
Exit 1: environment, source, compiler, axiom, or preservation check failed.
Exit 2: strict checks pass, but rebuilt native bytes differ from frozen artifacts.
Neither exit code nor this script changes any research gate.
"""

import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tarfile


SOURCE_COMMIT = "573ffc490daea879681fecf6fb47026cf4d48fd4"
LEAN_VERSION = "4.34.0"
LEAN_COMMIT = "293d5d0c0c3f3dded4688b3ccd6a33939ac5102b"
LAKE_VERSION = "Lake version 5.0.0-src+293d5d0 (Lean version 4.34.0)"
APPROVED_AXIOMS = {"Classical.choice", "propext", "Quot.sound"}
FROZEN_LOCKS = (
    "audits/online_f2/SOURCE_LOCK.json",
    "audits/full_f3/SOURCE_LOCK.json",
    "audits/full_f4/d1/SOURCE_LOCK.json",
    "audits/full_f4/d2/SOURCE_LOCK.json",
    "audits/f4_amend/LOCK.json",
)
HISTORY_SNAPSHOT = "audits/f4_history/d1/results.json"
SOURCE_PATHS = (
    "src", "lean-toolchain", "lake-manifest.json", "lakefile.toml",
    "lakefile.proofs.toml", "lakefile.f4.toml", "lakefile.f4tree.toml",
    "lakefile.f4history.toml", "audits/full_f4/verify_formal.py",
    "audits/full_f4/formal/Falsifier.lean", "audits/f4_amend/verify_formal.py",
    "audits/f4_amend/freeze.py", "audits/f4_amend/cohort.py",
) + FROZEN_LOCKS + (HISTORY_SNAPSHOT,)
ORIGINAL_PAIRS = (
    ("candidateExact", "Candidate"), ("duplicateInvariant", "Duplicate"),
    ("minimaxAction", "MinimaxAction"), ("offerOptimal", "Offer"),
    ("replyCellSound", "ReplyCell"), ("retryDelivery", "Delivery"),
    ("stepResources", "UnconditionalResource"), ("stepCertified", "Step"),
    ("episodeCertified", "Episode"), ("passiveLower", "PassiveLower"),
    ("strictWitness", "StrictWitness"), ("violationBound", "ViolationBound"),
    ("f4FullModel", "FullModel"),
)
TREE_NAMES = (
    "safe_sound", "advanced_trust", "worldCost_sound", "worldCost_attained",
    "resources", "certified", "retry_execution", "legacy_exact",
    "selected_exact", "legal_audit", "episode_certified", "mixed_episode",
    "switch_witness", "exact_risk", "method_verified",
)
HISTORY_NAMES = (
    "in_catalog", "pack_key", "movement_sound", "consistent_of_honest",
    "update_subset", "update_sound", "honest_receipts", "restricted_candidates",
    "restricted_offer", "trace_sound", "active_subset", "solve_resources",
    "solve_certified", "HistoryRound.current_sound", "HistoryRound.round_verified",
    "prefix_episode", "row_offer", "native_refinement", "native_safe",
    "native_bounded", "native_prefix_episode", "native_clean_episode",
    "strict_history_witness", "stale_prefix_witness", "pack_bits",
    "possible_exact", "native_paid_observations", "native_legal",
    "history_verified", "recover_empty", "native_empty",
)
BUILD_COMMANDS = (
    ("f4-strict-build", ["lake", "-f", "lakefile.f4.toml", "--wfail", "build"]),
    ("f4tree-strict-build", ["lake", "-f", "lakefile.f4tree.toml", "--wfail", "build"]),
    ("f4history-strict-build", ["lake", "-f", "lakefile.f4history.toml", "--wfail", "build"]),
    ("f2online-native-build", ["lake", "--wfail", "build", "f2online"]),
    ("f3audit-native-build", ["lake", "-f", "lakefile.proofs.toml", "--wfail", "build", "f3audit"]),
    ("original-f4-native-build", ["lake", "-f", "lakefile.f4.toml", "--wfail", "build", "f4D1", "f4policy"]),
)


class CheckFailure(RuntimeError):
    pass


def utc_now():
    return datetime.now(timezone.utc).isoformat()


def sha_bytes(data):
    return hashlib.sha256(data).hexdigest()


def sha_file(path):
    if not path.is_file():
        return None
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def git(repo, *args):
    return subprocess.check_output(["git", "-C", str(repo), *args], stderr=subprocess.PIPE)


class Reporter:
    def __init__(self, directory, timeout):
        self.directory = directory
        self.timeout = timeout
        self.commands = []

    def text(self, name, text):
        with (self.directory / name).open("x", encoding="utf-8") as stream:
            stream.write(text)

    def json(self, name, value):
        self.text(name, json.dumps(value, indent=2, sort_keys=True) + "\n")

    def run(self, label, argv, cwd, env, stdin=None, expected=(0,)):
        started = utc_now()
        try:
            cp = subprocess.run(argv, cwd=cwd, env=env, input=stdin, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                timeout=self.timeout)
        except subprocess.TimeoutExpired as exc:
            partial = exc.stdout or ""
            if isinstance(partial, bytes):
                partial = partial.decode("utf-8", errors="replace")
            self.text(label + ".txt", "$ " + shlex.join(argv) + "\n" + partial + "\nTIMEOUT\n")
            self.commands.append({"label": label, "argv": argv, "started": started,
                                  "finished": utc_now(), "status": "TIMEOUT"})
            raise CheckFailure(label + " timed out") from exc
        self.text(label + ".txt", "$ " + shlex.join(argv) + "\n" + (stdin or "")
                  + cp.stdout + "\nEXIT_CODE " + str(cp.returncode) + "\n")
        self.commands.append({"label": label, "argv": argv, "started": started,
                              "finished": utc_now(), "exit_code": cp.returncode})
        print(label + ": exit " + str(cp.returncode), flush=True)
        if expected is not None and cp.returncode not in expected:
            raise CheckFailure(label + " failed; see " + label + ".txt")
        return cp


def source_snapshot(repo):
    """Compare protected inputs to the historical source commit, not current HEAD."""
    git(repo, "cat-file", "-e", SOURCE_COMMIT + "^{commit}")
    paths = git(repo, "ls-tree", "-r", "--name-only", SOURCE_COMMIT, "--", *SOURCE_PATHS)
    entries = []
    for name in paths.decode().splitlines():
        expected = sha_bytes(git(repo, "show", SOURCE_COMMIT + ":" + name))
        actual = sha_file(repo / name)
        entries.append({"path": name, "expected_sha256": expected,
                        "actual_sha256": actual,
                        "status": "MATCH" if actual == expected else "MISMATCH"})
    if not entries:
        raise CheckFailure("historical source snapshot is empty")
    return entries


def inventory(root):
    """Inventory byte identities only; execute no audit or benchmark driver."""
    reports = []
    for name in FROZEN_LOCKS + (HISTORY_SNAPSHOT,):
        obj = json.loads((root / name).read_text())
        table = obj.get("files", obj.get("source", obj))
        entries = []
        for relative, expected in sorted(table.items()):
            path = (root / relative).resolve()
            try:
                path.relative_to(root)
            except ValueError as exc:
                raise CheckFailure("lock path escapes repository: " + relative) from exc
            if not isinstance(expected, str) or not re.fullmatch(r"[a-f0-9]{64}", expected):
                raise CheckFailure("invalid digest in " + name + ": " + relative)
            actual = sha_file(path)
            entries.append({"path": relative,
                            "kind": "binary" if relative.startswith(".lake/") else "nonbinary",
                            "expected_sha256": expected, "actual_sha256": actual,
                            "status": "MISSING" if actual is None else
                                      "MATCH" if actual == expected else "MISMATCH"})
        reports.append({"lock_or_snapshot": name, "frozen_lock": name in FROZEN_LOCKS,
                        "lock_sha256": sha_file(root / name), "entries": entries})
    return reports


def checkout_source(repo, workspace):
    """Extract a fresh tracked snapshot; preserve every original .lake artifact."""
    workspace.mkdir()
    process = subprocess.Popen(["git", "-C", str(repo), "archive", "--format=tar", SOURCE_COMMIT],
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    count = size = 0
    try:
        with tarfile.open(fileobj=process.stdout, mode="r|") as archive:
            for member in archive:
                destination = (workspace / member.name).resolve()
                try:
                    destination.relative_to(workspace)
                except ValueError as exc:
                    raise CheckFailure("archive path escapes workspace") from exc
                if member.isdir():
                    destination.mkdir(parents=True, exist_ok=True)
                elif member.isfile():
                    destination.parent.mkdir(parents=True, exist_ok=True)
                    with archive.extractfile(member) as source, destination.open("xb") as target:
                        shutil.copyfileobj(source, target)
                    destination.chmod(member.mode & 0o777)
                    count += 1
                    size += member.size
                else:
                    raise CheckFailure("unsupported archive entry: " + member.name)
        stderr = process.stderr.read().decode("utf-8", errors="replace")
        if process.wait() != 0:
            raise CheckFailure("git archive failed: " + stderr)
    except BaseException:
        process.kill()
        process.wait()
        raise
    finally:
        process.stdout.close()
        process.stderr.close()
    return {"files": count, "source_bytes": size, "source_commit": SOURCE_COMMIT}


def check_axioms(report, workspace, env, label, config, module, names, exact=None):
    lines = ["import " + module]
    for name in names:
        expression = "(" + name + " : " + exact[name] + ")" if exact else name
        lines.extend(["#check " + expression, "#print axioms " + name])
    cp = report.run(label, ["lake", "-f", config, "env", "lean", "-DwarningAsError=true", "--stdin"],
                    workspace, env, stdin="\n".join(lines) + "\n")
    result = {}
    for name in names:
        no_axioms = "'" + name + "' does not depend on any axioms"
        if no_axioms in cp.stdout.splitlines():
            axioms = []
        else:
            match = re.search(r"^'" + re.escape(name) + r"' depends on axioms: \[([^]]*)\]$",
                              cp.stdout, re.MULTILINE)
            if not match:
                raise CheckFailure("missing axiom trace for " + name)
            axioms = [a.strip() for a in match[1].split(",") if a.strip()]
        if set(axioms) - APPROVED_AXIOMS:
            raise CheckFailure("unapproved axioms for " + name + ": " + repr(axioms))
        result[name] = axioms
    return {"module": module, "declaration_count": len(names), "status": "PASS", "axioms": result}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", type=Path, default=Path(__file__).resolve().parents[4],
                        help="repository containing source commit " + SOURCE_COMMIT[:7])
    parser.add_argument("--output", type=Path, required=True,
                        help="new, nonexistent directory for reports and the isolated build copy")
    parser.add_argument("--lean-bin", type=Path,
                        help="optional directory containing the exact native lean and lake binaries")
    parser.add_argument("--timeout", type=int, default=600, help="per-command timeout in seconds")
    args = parser.parse_args()
    repo = args.repo.resolve()
    output = args.output.resolve()
    if output.exists():
        parser.error("--output already exists; choose a new directory to preserve earlier receipts")
    if args.timeout <= 0:
        parser.error("--timeout must be positive")
    output.mkdir(parents=True, exist_ok=False)
    report = Reporter(output, args.timeout)
    env = os.environ.copy()
    if args.lean_bin:
        env["PATH"] = str(args.lean_bin.resolve()) + os.pathsep + env.get("PATH", "")
    summary = {"started": utc_now(), "source_commit": SOURCE_COMMIT,
               "repository": str(repo), "output": str(output),
               "scope": "Historical runtime/source checks only; no CG3, D1/D2 run, or gate change.",
               "strict_historical_checks": "NOT_COMPLETED", "frozen_rebuilt_artifact_identity": "NOT_CHECKED"}
    exit_code = 1
    before_source = before_inventory = None
    try:
        before_source = source_snapshot(repo)
        report.json("source-before.json", before_source)
        if any(entry["status"] != "MATCH" for entry in before_source):
            raise CheckFailure("protected inputs differ from the pinned source commit")
        before_inventory = inventory(repo)
        report.json("repository-inventory-before.json", before_inventory)
        lean = shutil.which("lean", path=env.get("PATH"))
        lake = shutil.which("lake", path=env.get("PATH"))
        if not lean or not lake:
            raise CheckFailure("exact native Lean/Lake is not installed or not on PATH")
        lean_text = report.run("lean-version", [lean, "--version"], repo, env).stdout.strip()
        lake_text = report.run("lake-version", [lake, "--version"], repo, env).stdout.strip()
        if not re.fullmatch(r"Lean \(version " + re.escape(LEAN_VERSION)
                            + r", [^,]+, commit " + LEAN_COMMIT + r", Release\)", lean_text):
            raise CheckFailure("Lean version/commit differs from the exact pinned release")
        if lake_text != LAKE_VERSION:
            raise CheckFailure("Lake version differs from the exact pinned release")
        summary["compiler"] = {"lean": lean_text, "lake": lake_text}
        workspace = output / "build-workspace"
        summary["isolated_checkout"] = checkout_source(repo, workspace)
        report.run("initial-historical-verifier",
                   [sys.executable, "-B", "audits/full_f4/verify_formal.py"],
                   workspace, env, expected=None)
        for label, command in BUILD_COMMANDS:
            report.run(label, command, workspace, env)
        matches = []
        for path in sorted((workspace / "src").rglob("*.lean")):
            for number, line in enumerate(path.read_text().splitlines(), 1):
                if re.search(r"\b(sorry|admit)\b", line):
                    matches.append({"path": str(path.relative_to(workspace)), "line": number, "text": line})
        report.json("placeholder-scan.json", {"scope": "src/**/*.lean", "matches": matches})
        if matches:
            raise CheckFailure("source scan found sorry/admit placeholders")
        falsifier = report.run("f4-falsifier",
                              ["lake", "-f", "lakefile.f4.toml", "env", "lean", "-DwarningAsError=true",
                               "audits/full_f4/formal/Falsifier.lean"], workspace, env)
        if "(15, 15, 14, 7, 2160, 0)" not in falsifier.stdout.splitlines():
            raise CheckFailure("original formal falsifier output differs from its recorded tuple")
        exact = {"F4Grounding." + proof: "F4Grounding.F4" + target + "Target"
                 for proof, target in ORIGINAL_PAIRS}
        declarations = [
            check_axioms(report, workspace, env, "f4-declarations-axioms", "lakefile.f4.toml",
                         "F4Proof", list(exact), exact),
            check_axioms(report, workspace, env, "f4tree-declarations-axioms", "lakefile.f4tree.toml",
                         "F4Tree", ["F4Grounding.Adaptive." + name for name in TREE_NAMES]),
            check_axioms(report, workspace, env, "f4history-declarations-axioms", "lakefile.f4history.toml",
                         "F4History", ["F4Grounding.History." + name for name in HISTORY_NAMES]),
        ]
        report.json("named-declarations.json", declarations)
        summary["named_declaration_counts"] = {item["module"]: item["declaration_count"] for item in declarations}
        summary["strict_historical_checks"] = "PASS"
        rebuilt = inventory(workspace)
        report.json("rebuilt-inventory.json", rebuilt)
        frozen_differences = [entry for lock in rebuilt if lock["frozen_lock"]
                              for entry in lock["entries"] if entry["status"] != "MATCH"]
        nonbinary_differences = [entry for entry in frozen_differences if entry["kind"] != "binary"]
        summary["frozen_rebuilt_differences"] = frozen_differences
        full_checks = []
        for label, script in (("historical-verifier-after-native-build", "audits/full_f4/verify_formal.py"),
                              ("amended-verifier-after-native-build", "audits/f4_amend/verify_formal.py")):
            cp = report.run(label, [sys.executable, "-B", script], workspace, env, expected=None)
            full_checks.append({"script": script, "exit_code": cp.returncode,
                                "binary_lock_rejection": cp.returncode != 0 and "lock mismatch" in cp.stdout
                                                         and ".lake/" in cp.stdout})
        summary["unmodified_full_verifiers"] = full_checks
        history = next(lock for lock in rebuilt if not lock["frozen_lock"])
        summary["earlier_history_d1_snapshot"] = {
            "differences": [entry for entry in history["entries"] if entry["status"] != "MATCH"],
            "documented_later_proof_update": "audits/f4_history/d1/RESULTS.md",
            "referenced_final_replay_present": (workspace / "audits/f4_history/d1/final_replay.json").is_file(),
            "interpretation": "Earlier snapshot, separate from immutable original/amended lock checks."}
        if nonbinary_differences:
            summary["frozen_rebuilt_artifact_identity"] = "NONBINARY_DISCREPANCY"
            raise CheckFailure("a frozen nonbinary file differs; inspect rebuilt-inventory.json")
        if frozen_differences:
            summary["frozen_rebuilt_artifact_identity"] = "BINARY_MISMATCH"
            if not all(item["exit_code"] == 0 or item["binary_lock_rejection"] for item in full_checks):
                raise CheckFailure("a complete verifier failed for a reason other than native byte identity")
            exit_code = 2
        else:
            summary["frozen_rebuilt_artifact_identity"] = "PASS"
            if any(item["exit_code"] != 0 for item in full_checks):
                raise CheckFailure("a complete verifier failed despite matching frozen inputs")
            exit_code = 0
    except (CheckFailure, OSError, ValueError, subprocess.SubprocessError) as exc:
        summary["error"] = str(exc)
        exit_code = 1
    finally:
        try:
            if before_source is not None:
                after_source = source_snapshot(repo)
                report.json("source-after.json", after_source)
                summary["protected_sources_unchanged"] = after_source == before_source
                if after_source != before_source:
                    exit_code = 1
            if before_inventory is not None:
                after_inventory = inventory(repo)
                report.json("repository-inventory-after.json", after_inventory)
                summary["repository_archived_artifacts_unchanged"] = after_inventory == before_inventory
                if after_inventory != before_inventory:
                    exit_code = 1
        except (OSError, ValueError, CheckFailure, subprocess.SubprocessError) as exc:
            summary["preservation_check_error"] = str(exc)
            exit_code = 1
    summary["commands"] = report.commands
    summary["finished"] = utc_now()
    summary["exit_code"] = exit_code
    summary["status"] = {0: "COMPLETED", 1: "FAILED", 2: "COMPLETED_WITH_ARCHIVE_DIFFERENCES"}[exit_code]
    report.json("summary.json", summary)
    print(json.dumps({key: summary[key] for key in
                      ("status", "strict_historical_checks", "frozen_rebuilt_artifact_identity", "exit_code")}, indent=2))
    print("Reports: " + str(output))
    return exit_code


if __name__ == "__main__":
    sys.exit(main())
