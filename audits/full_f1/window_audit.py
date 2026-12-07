"""Independent F1 audit. Use public, lock, then run with the committed openings."""
import argparse
from datetime import datetime, timezone
import gzip
import hashlib
import json
from pathlib import Path
import platform
import sys
import traceback

from window_controls import controls
from window_native import sha
from window_reference import ARMS, ROWS, calibration, digest
from window_score import evaluate

BASE = Path(__file__).resolve().parent
ROOT = BASE.parents[1]
EXE = ROOT / ".lake/build/bin/f1audit"
LOCKFILES = (
    "audits/full_f1/WINDOW_PROTOCOL.md", "audits/full_f1/window_reference.py",
    "audits/full_f1/window_native.py", "audits/full_f1/window_controls.py",
    "audits/full_f1/window_score.py", "audits/full_f1/window_audit.py",
    "src/Target.lean", "src/F1AuditMain.lean", "lakefile.toml", "lake-manifest.json",
    "lean-toolchain", ".lake/build/bin/f1audit",
)
COMMITS = {
    "truth":"821fe4b53bc277a6933e08f83a1aac77188ba71884431e24f4e030bbdaacff4f",
    "erasures":"6e8223f2180398b77841b1a140965d2eb62b94396fe5f8cf01b04ff1365b467d",
    "initial":"a8c61a83ec9babbb21e0042cc93555a7fb53b09f5a7356a7bbfcf13bb4a45f52",
    "order":"bb9fb6e314dcdd26f4d7f4f58b45ebc6598b368fe1632e508f47974e1164e33b",
}


def stamp():
    return datetime.now(timezone.utc).isoformat()


def dump(path, obj):
    with path.open("x",encoding="utf8") as fp:
        json.dump(obj,fp,sort_keys=True,indent=2)
        fp.write("\n")


def file_digests():
    return {f:sha((ROOT/f).read_bytes()) for f in LOCKFILES}


def summarize(trials):
    rows = {}
    for row in ROWS:
        streams = [trial for trial in trials if trial["row"]==row.name]
        assert len(streams)==8
        data = {a:{} for a in ARMS}
        for arm in ARMS:
            for key in ("errors","purchases","price","regret_plus_price","erased_purchases","flipped_purchases"):
                data[arm][key] = sum(trial["metrics"][arm][key] for trial in streams)
            data[arm]["errors_by_scope"] = [sum(x["metrics"][arm]["scope_errors"][s] for x in streams) for s in range(2)]
        scopes = [q for x in streams for q in x["candidate_conditional_bound"]]
        rows[row.name] = {"arms":data, "head_streams":len(scopes),
                          "honest_head_streams":sum(q["qualifies"] for q in scopes),
                          "bad_window_clocks":sum(len(q["bad_clocks"]) for q in scopes),
                          "qualifying_prefix_violations":sum(len(q["bound_exceeded_prefixes"]) for q in scopes if q["qualifies"]),
                          "unqualified_prefix_violations":sum(len(q["bound_exceeded_prefixes"]) for q in scopes if not q["qualifies"]),
                          "protected_context_errors":[sum(x["both_context_protected_errors"][k] for x in streams) for k in range(2)],
                          "native_weight_changes":[sum(x["native_weight_changes"][s] for x in streams) for s in range(2)],
                          "paid_pending_at_end":sum(x["scheduler"]["pending_at_end"] for x in streams)}
    return rows


def run(keys, out, heldout):
    launches, resets, trials = [], [], []
    out.mkdir(parents=True, exist_ok=False)
    start = stamp()
    try:
        cal = calibration()
        ctrls = controls(EXE,launches,resets)
        order = sorted(range(8),key=lambda j:(digest(keys,"order",j,0,0),j))
        for row in ROWS:
            for j in order:
                trials.append(evaluate(EXE,keys,j,row,launches,resets))
        rows = summarize(trials)
        m = rows["primary"]["arms"]
        changed = sum(t["reset_changed_actions_vs_frozen"] for t in trials if t["row"]=="primary")
        result = {"started":start,"finished":stamp(),"heldout":heldout,"operational_pass":True,
             "useful_adaptation_primary_panel":changed>0 and m["candidate"]["regret_plus_price"]<m["frozen_no_buy"]["regret_plus_price"],
             "changed_primary_post_reset_actions_vs_frozen":changed,"streams_per_row":8,"rows":rows,
             "decisions_per_stream_per_row":128,"ordering":order,
             "scored_dynamic_decisions":2*128*len(trials),"protected_checks":2*128*len(trials),
             "prefix_checks_on_qualifying_head_streams":129*sum(r["honest_head_streams"] for r in rows.values()),
             "control_checks":ctrls,"calibration":cal,"native_processes":len(launches),
             "native_command_replies":sum(x["exchanges"] for x in launches),
             "fresh_resume_boundaries":len(resets),"protected_both_contexts_exact":True,
             "ordinary_majority_exact_on_all_tested_states_and_traces":True,
             "metering":{"active_plus_protected_weight_bits":3,"weight_ascii_bytes":3,
                 "maximum_report_slots_across_both_active_heads":6,
                 "peak_observed_vote_symbols":max(t["peak_occupied_slots"] for t in trials),
                 "peak_ascii_snapshot_bytes":max(t["peak_ascii_snapshot_bytes"] for t in trials),
                 "charged_snapshot_separators":2,"record_delimiter_newline_bytes":1,
                 "empty_window_encoding_bytes":1,"configured_width_decimal_command_bytes":1,
                 "load_command_L_and_extra_whitespace_bytes":3,
                 "peak_external_pending_scope_reports":max(t["scheduler"]["peak_external_pending_reports"] for t in trials),
                 "working_state":"two bounded chronological ternary windows plus lengths; fixed code/width separate"},
             "evidence":{"traces":"traces.json.gz","launches":"processes.json","resets":"reset_receipts.json"}}
        with (out/"traces.json.gz").open("xb") as fp:
            with gzip.GzipFile(fileobj=fp,mode="wb",mtime=0) as zipped:
                zipped.write(json.dumps(trials,separators=(",",":"),sort_keys=True).encode())
        dump(out/"summary.json", result)
    except BaseException as exc:
        dump(out/"failure.json", {"started":start,"stopped":stamp(),"heldout":heldout,
             "finished_stream_rows":len(trials),"exception":repr(exc),"traceback":traceback.format_exc()})
        if trials:
            dump(out/"completed_rows_before_failure.json",trials)
        raise
    finally:
        dump(out/"processes.json",launches)
        dump(out/"reset_receipts.json",resets)
    return result


def main():
    if not __debug__:
        raise RuntimeError("assertions must be enabled")
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("mode",choices=("public","lock","run"))
    ap.add_argument("--out",type=Path,required=True)
    ap.add_argument("--openings",type=Path)
    ap.add_argument("--lock",type=Path)
    args = ap.parse_args()
    if args.mode=="lock":
        dump(args.out, {"locked_at":stamp(),"files":file_digests(),"seed_commitments":COMMITS,
                        "python":sys.version,"platform":platform.platform(),
                        "reproduce":"lake build f1audit; python3 -B audits/full_f1/window_audit.py run --lock audits/full_f1/WINDOW_LOCK.json --openings audits/full_f1/WINDOW_OPENINGS.json --out <new-directory>"})
        print("Locked",len(LOCKFILES),"inputs")
        return
    if args.mode=="public":
        keys = {k:hashlib.sha256(("PUBLIC:"+k).encode()).digest() for k in COMMITS}
    else:
        manifest = json.loads(args.lock.read_text())
        assert manifest["files"]==file_digests() and manifest["seed_commitments"]==COMMITS
        opening = json.loads(args.openings.read_text())
        assert opening["opened_at"]>=manifest["locked_at"]
        keys = {k:bytes.fromhex(v) for k,v in opening["seeds"].items()}
        assert set(keys)==set(COMMITS) and all(len(v)==32 and sha(v)==COMMITS[k] for k,v in keys.items())
    res = run(keys,args.out,args.mode=="run")
    print(json.dumps({k:res[k] for k in ("heldout","operational_pass","native_processes","useful_adaptation_primary_panel")}))


if __name__=="__main__":
    main()
