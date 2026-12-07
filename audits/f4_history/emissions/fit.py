"""Fit public observation likelihoods to the original control calibration episodes."""
from collections import Counter, defaultdict
from pathlib import Path
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
D2 = ROOT / "audits/full_f4/d2"
sys.path.insert(0, str(D2))
import fit_controls
from perception import Encoder

def features(pub, symbols, history):
    """Each value describes a physical bit. Use only public symbols and their clock."""
    t = max(pub["sensor_ticks"])
    camera = symbols[0] if symbols[0] is not None else symbols[1]
    slot = 0 if symbols[0] is not None else 1
    capture = pub["sensor_ticks"][slot]
    current_masks = pub["aliases"]
    out = []
    if camera is not None:
        # A duplicated message contributes one likelihood. When a time-stamped
        # observation can be placed at this station, use the legend at capture.
        if capture == t:
            out.append(("doorA","current",camera ^ current_masks[slot]))
        elif capture >= 0 and history[capture][0] == pub["position"]:
            out.append(("doorA","same station",camera ^ history[capture][1][slot]))
        else:
            out.append(("doorA","old exposure",camera ^ current_masks[slot]))
    if symbols[2] is not None:
        repeated = pub["prev_messages"][2] == symbols[2]
        context = ("current odd copy" if t%2==1 and capture==t and repeated else "other")
        out.append(("doorB",context,symbols[2] ^ current_masks[2]))
    if symbols[3] is not None:
        out.append(("credential","current",symbols[3] ^ current_masks[3]))
    return out

def fit():
    counts=defaultdict(Counter)
    untimed=defaultdict(lambda:[0,0])
    encoder=Encoder.load()
    n=0
    for _,_,_,seq in fit_controls.public_stream(range(12)):
        history=[]
        for pub,scorer in seq:
            symbols,_=encoder.predict(pub)
            for kind,context,bit in features(pub,symbols,history):
                target=(scorer["truth"] >> ("doorA","doorB","credential").index(kind)) & 1
                k=kind+"|"+context
                counts[k]["observed"]+=1
                counts[k]["mismatched"]+=int(bit!=target)
            for index,(kind,slot) in enumerate((("doorA",0 if symbols[0] is not None else 1),
                                               ("doorB",2),("credential",3))):
                if symbols[slot] is None:
                    continue
                declared = symbols[slot] ^ pub["aliases"][slot]
                target = (scorer["truth"]>>index)&1
                untimed[kind][0]+=1; untimed[kind][1]+=int(declared!=target)
            history.append((pub["position"],pub["aliases"]))
            n+=1
    assert n==288
    return {"opportunities":n,"counts":counts,"untimed":untimed}

def weights(pub,symbols,history,family,calibration,control):
    # Symmetric Beta(1,1) smoothing. Unseen feature contexts contribute no evidence.
    out=[1+n for n in control["by_family"][family]["prior"]]
    for kind,context,bit in features(pub,symbols,history):
        counts=calibration["counts"].get(kind+"|"+context,{})
        error=(1+counts.get("mismatched",0))/(2+counts.get("observed",0))
        i=("doorA","doorB","credential").index(kind)
        out=[m*(1-error if (w>>i)&1==bit else error) for w,m in enumerate(out)]
    return out

if __name__=="__main__":
    with (HERE/"fit.json").open("x") as fp:
        json.dump(fit(),fp,sort_keys=True,indent=2); fp.write("\n")

