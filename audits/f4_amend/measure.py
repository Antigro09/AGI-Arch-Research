"""Apply the original estimator and thresholds to the frozen amended rosters."""
import argparse
import json
from cohort import ARMS, BASELINES, EXTRA, HERE, PRIMARY
import analysis

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("run",choices=("pilot","official"))
    args=ap.parse_args()
    folder=HERE/args.run
    analysis.ARMS=ARMS
    analysis.CONTROLS=(*BASELINES,EXTRA)
    layout,depth=analysis.read(folder)
    series,levels,cells,modes=analysis.compare(layout,PRIMARY,args.run=="pilot")
    output={"arm_levels":levels,"cell_contrasts":cells,"mode_aggregate_contrasts":modes}
    for group,controls in (("original_five",BASELINES),("all_six",(*BASELINES,EXTRA))):
        analysis.CONTROLS=controls
        critical,entries=analysis.simultaneous(series)
        output[group]=dict(critical=critical,entries=entries,cleared=sum(i["joint_gate"] for i in entries),
                           passed=all(i["joint_gate"] for i in entries))
    output["verdict"]=("REHEARSAL" if args.run=="pilot" else
                       "PASS" if all(output[k]["passed"] for k in ("original_five","all_six")) else "UNMET")
    with (folder/"analysis.json").open("x") as fp:
        json.dump(output,fp,separators=(",",":"),allow_nan=False)
    with (folder/"by_depth.csv").open("x") as fp:
        fp.write(analysis.serialize_csv(depth))
    print({k:output[k]["cleared"] for k in ("original_five","all_six")},output["verdict"])
if __name__=="__main__":
    main()

