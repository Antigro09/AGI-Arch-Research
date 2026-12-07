"""Public pre-opening tests for the independent window audit."""
from itertools import product
from window_native import launch, native_trace, payload
from window_reference import statistical_step


def controls(binary, launches, resets):
    counts = {}
    with launch(binary, "public/exhaustive", launches) as cli:
        for width in (1,3):
            checked = 0
            for n in range(width+1):
                for xs in product("?01", repeat=n):
                    votes = "".join(xs)
                    for old, event, scope in product((0,1), "-?01", (0,1)):
                        expected, next_votes = statistical_step(old,votes,event,width)
                        bitlist = [0,0,1]
                        bitlist[scope] = old
                        windows = ["",""]
                        windows[scope] = votes
                        bits = "".join(map(str, bitlist))
                        assert cli.load(width,payload(bits,windows))[:2] == (bits,tuple(windows))
                        events = ["-","-"]
                        events[scope] = event
                        bitlist[scope] = expected
                        windows[scope] = next_votes
                        bits = "".join(map(str,bitlist))
                        assert cli.step(events)[:2] == (bits,tuple(windows))
                        assert cli.forward(bits) == tuple(2*int(b)-1 for b in bits)
                        checked += 1
            counts[str(width)] = checked
    for scope, protected in product((0,1),(0,1)):
        def evt(s):
            x = ["-","-"]
            x[scope] = s
            return tuple(x)
        # The externally queued first label becomes legal at clock 2. Later entries
        # exercise an erasure, the third vote, a subsequent switch and a no-arrival.
        tape = list(map(evt, "--1-?-1-1-0-0-"))
        init = payload("00"+str(protected),("",""))
        tag = f"public/witness/{scope}/{protected}"
        one = native_trace(binary,3,init,tape,[],tag+"/continuous",launches,resets)
        split = native_trace(binary,3,init,tape,[1,3,5,7,10],tag+"/reset",launches,resets)
        assert one == split and all(x[0][2] == str(protected) for x in one)
        assert one[1][0][scope] == "0" and one[5][0][scope] == "0" and one[6][0][scope] == "1"
        with launch(binary, tag+"/weights-only-forward",launches) as cli:
            signs = cli.forward(one[6][0])
            assert signs == one[6][2] and signs[scope] == 1 and signs[2] == 2*protected-1
            frozen = cli.forward("00"+str(protected))
            assert frozen[scope] == -1 and frozen[1-scope:] == tuple(
                2*int(b)-1 for b in ("00"+str(protected))[1-scope:])
            inverted = list(one[6][0])
            inverted[scope] = "0"
            changed = cli.forward("".join(inverted))
            assert all(changed[k] == (-signs[k] if k == scope else signs[k]) for k in range(3))
        assert one[-2][0][scope] == "0"
    orig = native_trace(binary,3,"100 111 -",[("0","-"),("0","-")],[],
                        "public/preserve-window",launches,resets)
    wiped = native_trace(binary,3,"100 - -",[("0","-"),("0","-")],[],
                         "public/wipe-window",launches,resets)
    assert orig[-1][0] == "000" and wiped[-1][0] == "100"
    # Distinct pending values do not enter the model until their timestamp.
    hidden_worlds = [dict(hidden="0000",pending="0"),dict(hidden="1111",pending="1")]
    blinded = []
    for j, world in enumerate(hidden_worlds):
        tape = [("-","-"),("?","-"),("-","-"),(world["pending"],"-")]
        blinded.append(native_trace(binary,1,"000 - -",tape,[2],f"public/causal-{j}",launches,resets))
    assert blinded[0][:-1] == blinded[1][:-1] and blinded[0][-1][0] != blinded[1][-1][0]
    with launch(binary,"public/tie",launches) as cli:
        cli.load(2,"100 1 -")
        assert cli.step(("0","-"))[0][0] == "0"
    return {"exhaustive_transitions_by_width_both_heads":counts,"cold_witnesses":4,
            "public_reset_cuts_per_witness":5,"weights_only_wipe_differs":True,
            "identical_public_prefix_control":True,"even_width_tie_false":True}
