#!/usr/bin/env python3
"""Recompute every stable-law erasure branch from recorded policy choices.
Shares independent generator and GF(2) algebra with network_replay.py,
not the C++ policy or Bellman solver. No reoptimization of recorded proposal choices.
"""
from collections import defaultdict
from fractions import Fraction
from pathlib import Path
import argparse, json
from network_replay import layout, form, reduce_row, extend, T

def replay(root):
    totals={'layouts':0,'policy_trees':0,'branch_nodes':0,'query_nodes':0,'terminal_nodes':0}
    for f in range(2):
        expected={}
        for line in (root/f'exact_{f}.tsv').read_text().splitlines():
            a=line.split('\t'); expected[int(a[1]),int(a[2])]=[Fraction(v) for v in a[4:7]]
        groups=defaultdict(dict)
        for line in (root/f'expected_tree_{f}.tsv').open():
            q=list(map(int,line.split('\t')[:-1])); r=Fraction(line.split('\t')[-1].strip())
            ff,c,j,ai,node,parent,branch,t,p,bal,n,seen,query=q
            assert ff==f and node not in groups[c,j,ai]
            groups[c,j,ai][node]=(parent,branch,t,p,bal,n,seen,query,r)
        assert len(groups)==192
        for (c,j,ai), nodes in groups.items():
            edges,cat,p0,last,rows=layout(f,c,j);children=defaultdict(dict)
            for node,(par,br,*rest) in nodes.items():
                if par<0:assert node==0 and br==-1
                else:
                    assert br not in children[par];children[par][br]=node
            visited=set()
            def go(node,t,p,bal,n,seen,basis):
                assert node not in visited;visited.add(node);totals['branch_nodes']+=1
                par,br,tt,pp,bb,nn,ss,q,recorded=nodes[node]
                assert (tt,pp,bb,nn,ss)==(t,p,bal,n,seen)
                tasks,flip,*_=rows[t]
                r=5 if reduce_row(basis,form(tasks[p]))[0] else 0
                assert recorded==r
                cs=children[node]
                if q<0:
                    totals['terminal_nodes']+=1
                    if t+1==T:assert not cs;return Fraction(r)
                    assert set(cs)=={2};return r+go(cs[2],t+1,p^flip,bal,0,-1,basis)
                assert 0<=q<len(edges) and n<2 and bal>=2;totals['query_nodes']+=1
                new,prob=extend(basis,form(edges[q]),0);assert prob>0
                if seen==q:
                    assert set(cs)=={1};return 2+go(cs[1],t,p^1,bal-2,n+1,q,new)
                assert set(cs)=={0,1}
                return 2+Fraction(1,4)*go(cs[0],t,p^1,bal-2,n+1,q,basis)+Fraction(3,4)*go(cs[1],t,p^1,bal-2,n+1,q,new)
            val=go(0,0,p0,8,0,-1,());assert len(visited)==len(nodes)
            assert val==expected[c,j][ai],(f,c,j,ai,val,expected[c,j][ai]);totals['policy_trees']+=1
        totals['layouts']+=len(expected)
    return {'status':'PASS_INDEPENDENT_STABLE_EXPECTED_POLICY_ACCOUNTING','counts':totals,'scope':'All erasure branches, policy query choices recorded rather than reoptimized; stable posterior query selection is sign-invariant.'}
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('root',type=Path);ap.add_argument('output',type=Path);a=ap.parse_args();r=replay(a.root)
    with a.output.open('x') as out:json.dump(r,out,indent=2);out.write('\n')
    print(json.dumps(r,indent=2))
