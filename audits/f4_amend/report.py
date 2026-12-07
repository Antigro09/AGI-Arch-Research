"""Render the two primary rosters and independent receipts after replay."""
import json
from cohort import BASELINES, EXTRA, HERE, PRIMARY

def read(path):
    return json.loads(path.read_bytes())

def interval(r):
    return f"{r['mean']:+.4f} [{r['lower']:+.4f}, {r['upper']:+.4f}]"

def main():
    folder=HERE/"official"
    a=read(folder/"analysis.json")
    proof=read(folder/"independent.json")
    assert proof["status"]=="PASS" and a["verdict"]==proof["statistical_replay"]["verdict"]
    d1=read(HERE/"d1/replay.json")
    assert d1["status"]=="PASS"
    lines=["# Amended F4 confirmatory result","",
           f"**Superiority {a['verdict']}.** The independent replay passed on {proof['layouts']:,} layouts and {proof['counts']['decisions']:,} decisions. The original five-control analysis cleared {a['original_five']['cleared']}/15 joint comparisons. Including the additional unrestricted episode-aware planner, {a['all_six']['cleared']}/18 cleared all three criteria. [Exact selection](SELECTION.json) · [Frozen protocol](PROTOCOL.md) · [Source lock](LOCK.json) · [Opening](official/opening.json)",
           "", "## Paired results","",
           "Positive differences favor the contender. Cost is control minus contender normalized oracle excess plus paid price. Quality is the reduction in suboptimal action rate, including costly waits. Coverage is contender minus control nonabstention. Each interval covers its coordinate within the indicated simultaneous family with 95% confidence. Each primary cell and tick receives equal weight within each layout. The gates apply to the lower limits. [All values and interval widths](official/analysis.json)",""]
    for group,title in (("original_five","Original five matched controls"),("all_six","Six matched controls")):
        stat=a[group]
        lines += ["### "+title,"",f"Maximum-statistic critical value {stat['critical']:.6f}.","",
                  "| Family | Control | Cost benefit [95%] | Quality benefit [95%] | Coverage benefit [95%] | All clear |",
                  "|---|---|---:|---:|---:|---|"]
        for row in stat["entries"]:
            m=row["metrics"]
            lines.append(f"| {row['family']} | {row['control']} | {interval(m['normalized'])} | {interval(m['wrong'])} | {interval(m['coverage'])} | {'yes' if row['joint_gate'] else 'no'} |")
        lines.append("")
    lines+=["## Achievable benefit and closed-loop outcomes","",
            "At fixed opportunities, every priced decision cost is nonnegative. The joint control’s own cost is therefore a layout-by-layout upper bound on benefit, attained by the privileged free-perfect arm. These point ceilings describe this sample. The closed-loop column gives a descriptive paired 95% interval, using each policy’s own later positions.","",
            "| Family | Joint-control fixed cost / free-perfect benefit ceiling | Contender fixed cost | Closed-loop cost benefit vs joint [95%] |",
            "|---|---:|---:|---:|"]
    for f in sorted({r["family"] for r in a["arm_levels"]}):
        def value(arm):
            rows=[z["mean"] for z in a["arm_levels"] if z["arm"]==arm and z["family"]==f and z["mode"]=="same" and (z["mechanics"],z["sensors"]) in PRIMARY]
            assert len(rows)==4
            return sum(x["normalized"] for x in rows)/4
        assert value("perfect")==0
        closed=next(z for z in a["mode_aggregate_contrasts"] if (z["mode"],z["family"],z["control"])==("closed",f,"joint"))
        lines.append(f"| {f} | {value('joint'):.5f} | {value('native'):.5f} | {interval(closed['metrics']['normalized'])} |")
    lines+=["","## Verification and reproduction","",
            f"D1 independently reproduced {d1['counts']['episodes']:,} episodes and {d1['counts']['rounds']:,} decisions from the full historical grid. The native binary executed the selected program on each instrument tape. A separate path enumerator and reference loss/cost reductions checked terminal actions, charged queries, step certificates, unconditional budgets and the cap for mixed episodes. [D1 receipt](d1/replay.json) · [Raw native traces](d1/raw.jsonl.gz) · [Adversarial checks](adversarial.json) · [Named Lean declarations and axioms](FORMAL.txt)","",
            "D2 re-rendered every recorded observation, recomputed all proposals and five original controls, evaluated candidate and fallback certificates from finite paths, and reconstructed all paired intervals. [Independent replay](official/independent.json) · [Raw decisions](official/decisions.jsonl.gz) · [Frames](official/frames.jsonl.gz) · [Layout manifest](official/layouts.jsonl.gz) · [Depth-specific charges and outcomes](official/by_depth.csv) · [Run metadata and raw file hashes](official/execution.json)","",
            "Commands below are the recorded run from the AGI checkout. The official generation and evidence writers create new paths exclusively. The source lock can be rechecked in place with the verify command.","",
            "```sh","d=audits/f4_amend","lake -f lakefile.f4tree.toml --wfail build",
            'python3 -B "$d/verify_formal.py"','python3 -B "$d/d1.py" run','python3 -B "$d/d1.py" replay',
            'python3 -B "$d/experiment.py" pilot','python3 -B "$d/measure.py" pilot',
            'python3 -B "$d/independent.py" pilot --compare "$d/pilot/analysis.json"',
            'python3 -B "$d/freeze.py" freeze','python3 -B "$d/experiment.py" open',
            'python3 -B "$d/measure.py" official','python3 -B "$d/independent.py" official --compare "$d/official/analysis.json"',
            'python3 -B "$d/freeze.py" verify',"```",""]
    with (HERE/"RESULTS.md").open("x") as f:
        f.write("\n".join(lines))
if __name__=="__main__": main()

