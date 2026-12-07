"""Independent finite path enumeration for the certificate and native tree wire."""
def verify_plan(req, proposed, compatible, certificate, original):
    count = req["replyCount"]+1
    prices = req["prices"]
    permitted = set(req["legal"])
    actions = range(len(req["losses"][0]))
    max_tries = req["erase"]+1

    def feasible(node, left, budget):
        if "act" in node:
            return node["act"] in actions
        q=node["ask"]
        return (left>0 and q in permitted and q in range(len(prices)) and prices[q]<=budget
                and len(node["replies"])==count and
                all(feasible(child,left-1,budget-prices[q]) for child in [node["erased"],*node["replies"]]))

    def attainable(w, node, evidence):
        if "act" in node:
            return req["losses"][w][node["act"]]
        q=node["ask"]
        bit=req["replies"][w][q]
        trials=evidence.get(q,0)
        honest=attainable(w,node["replies"][bit],evidence | {q:None})
        if trials is None or trials < req["erase"]:
            after=None if trials is None else trials+1
            missed=attainable(w,node["erased"],evidence | {q:after})
            honest=max(honest,missed)
        return prices[q]+honest

    risk=max((attainable(w,proposed,{}) for w in compatible), default=0)
    accept=feasible(proposed,max_tries,req["budget"]) and risk<=certificate
    return accept,risk,proposed if accept else original

def follow(tree, prices, wire):
    """Read only the selected contact using its own consumed-position cursor."""
    visits={}
    trace=[]
    while "ask" in tree:
        q=tree["ask"]; i=visits.get(q,0); visits[q]=i+1
        available,payload=wire(q,i)
        trace.append([q,i,available,payload if available else None,prices[q]])
        tree=tree["replies"][payload] if available else tree["erased"]
    return trace,tree["act"]

