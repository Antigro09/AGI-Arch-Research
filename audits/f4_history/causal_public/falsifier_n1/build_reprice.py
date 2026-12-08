#!/usr/bin/env python3
"""Falsifier N1: derive a re-pricing / wider-output variant of cycle_n1/n1_capped.cpp.

usage: python3 -B -I build_reprice.py IN_n1_capped.cpp OUT_n1_reprice.cpp

Every edit is an exact single-occurrence string replacement; the script aborts if a
snippet is missing or ambiguous. With all knobs at their defaults the derived program
computes exactly what the original computes (checked by reprice_sweep.py, config P0).

Knobs, read from environment variables by the derived program:
  X_TICK      work added once per solve, before planning (archive: begin() = 80)
  X_CLEAR     work per table entry used, plus 8, per solve (archive: clear() = C*3+8)
  X_DEDUP     work per target comparison when the distinct-target list is built
  X_DISTINCT  work per distinct target stored in that list
  X_CUR2      work per evaluation of "two bought this tick: decide now, continue next tick"
              (one risk-table probe and one arithmetic step that the caller's 62 does not cover)
  X_NODE      extra work per plan node (the risk-table read that W_NODE=92 may not cover)
  X_SCALE     uniform multiplier on the work of every solve
  X_CUM       1 = no offline depth table: depth d is feasible only if the solves at
              depths 1..d together fit the limit (iterative deepening)
List mode additionally evaluates multiplier 4, prints the depth per tick, accepts a
horizon up to 16 without a passive stream, and takes optimum = unlimited control when
the list gives optimum < 0.
"""
import sys

src = open(sys.argv[1]).read()
n_edits = 0


def rep(old, new):
    global src, n_edits
    assert src.count(old) == 1, (src.count(old), old[:70])
    src = src.replace(old, new)
    n_edits += 1


rep("static bool G_TIE=false;",
    "static long X_TICK=0,X_CLEAR=0,X_DEDUP=0,X_DISTINCT=0,X_CUR2=0,X_NODE=0;static double X_SCALE=1.0;static bool X_CUM=false; // falsifier N1 knobs\n"
    "static bool G_TIE=false;")
rep("if(D<=2)return Rall[size_t(k)];return now+val(d,2);}",
    "if(D<=2)return Rall[size_t(k)];work+=X_CUR2;return now+val(d,2);}")
rep("evalR(d);work+=W_NODE;nNode++;", "evalR(d);work+=W_NODE+X_NODE;nNode++;")
rep("array<int,4> z{{0,0,0,0}};val(z,0);}",
    "array<int,4> z{{0,0,0,0}};val(z,0);\n"
    "  long ncmp=0;{vector<pair<int,bool>> seen;for(int u=t;u<e.T;u++){ncmp+=long(seen.size());bool f=false;for(auto& s:seen)if(s.first==e.fs[size_t(u)].mask&&s.second==e.fs[size_t(u)].conj)f=true;if(!f)seen.push_back({e.fs[size_t(u)].mask,e.fs[size_t(u)].conj});}}\n"
    "  work+=X_TICK+X_DEDUP*ncmp+X_DISTINCT*long(dts.size())+(X_CLEAR?X_CLEAR*(nBlock+nJoint+nNode)+8:0);work=long(ceil(double(work)*X_SCALE-1e-9));}")
rep("int cap=min(n,t==e.T-1?2:4),best=0;for(int d=1;d<=cap;d++)if(double(dt.W[size_t(t)][size_t(d)])<=limit)best=d;return best;}",
    "int cap=min(n,t==e.T-1?2:4),best=0;double cum=0;for(int d=1;d<=cap;d++){cum+=double(dt.W[size_t(t)][size_t(d)]);if((X_CUM?cum:double(dt.W[size_t(t)][size_t(d)]))<=limit)best=d;}return best;}")
rep("double c_never=0,c1=0,c2=0,cu=0,se1=0,se2=0;long w1=0,w2=0;int d1=0,d2=0;};",
    "double c_never=0,c1=0,c2=0,cu=0,se1=0,se2=0;long w1=0,w2=0;int d1=0,d2=0;double c4=0,se4=0;long w4=0;int d4=0;string dt1,dt2,dt4;array<long,5> wt0{{0,0,0,0,0}};};")
rep("r.d1=pick_depth(e,dt,0,4,double(LIMIT1));r.d2=pick_depth(e,dt,0,4,2.0*LIMIT1);",
    "r.d1=pick_depth(e,dt,0,4,double(LIMIT1));r.d2=pick_depth(e,dt,0,4,2.0*LIMIT1);r.d4=pick_depth(e,dt,0,4,4.0*LIMIT1);"
    "for(int d=0;d<=4;d++)r.wt0[size_t(d)]=dt.W[0][size_t(d)];"
    "for(int t=0;t<e.T;t++){r.dt1+=char('0'+pick_depth(e,dt,t,4,double(LIMIT1)));r.dt2+=char('0'+pick_depth(e,dt,t,4,2.0*LIMIT1));r.dt4+=char('0'+pick_depth(e,dt,t,4,4.0*LIMIT1));}")
rep("{Exact x(e,dt,INF);r.cu=x.go(0,z,4)/den;}",
    "{Exact x(e,dt,INF);r.cu=x.go(0,z,4)/den;}{Exact x(e,dt,4.0*LIMIT1);r.c4=x.go(0,z,4)/den;r.w4=x.maxwork;}"
    "if(r.e.ref_opt<0)r.e.ref_opt=r.cu;if(r.e.ref_never<0)r.e.ref_never=r.c_never;")
rep("r.w2=b.maxwork;r.cu=-1;r.c_never=-1;}",
    "r.w2=b.maxwork;McOut c4=mc_run(e,dt,4.0*LIMIT1,1000000,base+4,false);r.c4=c4.sum/c4.n;r.se4=sqrt((c4.sum2/c4.n-r.c4*r.c4)/c4.n);r.w4=c4.maxwork;r.cu=-1;r.c_never=-1;}")
rep("<<\",\\\"checks_pass\\\":\"<<(ok?\"true\":\"false\")<<\"}\"",
    "<<\",\\\"cost_x4\\\":\"<<r.c4<<\",\\\"se_x4\\\":\"<<r.se4<<\",\\\"H_x4\\\":\"<<(r.c4-e.ref_opt+(e.passive?Z*r.se4:0))<<\",\\\"depth_first_tick_x4\\\":\"<<r.d4"
    "<<\",\\\"largest_work_x4\\\":\"<<r.w4<<\",\\\"depth_by_tick_x1\\\":\\\"\"<<r.dt1<<\"\\\",\\\"depth_by_tick_x2\\\":\\\"\"<<r.dt2<<\"\\\",\\\"depth_by_tick_x4\\\":\\\"\"<<r.dt4<<\"\\\"\""
    "<<\",\\\"work_tick0_by_depth\\\":[\"<<r.wt0[0]<<\",\"<<r.wt0[1]<<\",\"<<r.wt0[2]<<\",\"<<r.wt0[3]<<\",\"<<r.wt0[4]<<\"]\""
    "<<\",\\\"checks_pass\\\":\"<<(ok?\"true\":\"false\")<<\"}\"")
rep("r.e.T>=1&&r.e.T<=12,\"schedule or horizon\"", "r.e.T>=1&&r.e.T<=16,\"schedule or horizon\"")
rep("js<<\"{\\n \\\"mode\\\":\\\"list\\\",\\n",
    "js<<\"{\\n \\\"falsifier_knobs\\\":{\\\"X_TICK\\\":\"<<X_TICK<<\",\\\"X_CLEAR\\\":\"<<X_CLEAR<<\",\\\"X_DEDUP\\\":\"<<X_DEDUP<<\",\\\"X_DISTINCT\\\":\"<<X_DISTINCT<<\",\\\"X_CUR2\\\":\"<<X_CUR2<<\",\\\"X_NODE\\\":\"<<X_NODE<<\",\\\"X_SCALE\\\":\"<<X_SCALE<<\",\\\"X_CUM\\\":\"<<(X_CUM?1:0)<<\"},\\n \\\"mode\\\":\\\"list\\\",\\n")
rep("int main(int argc,char** argv){",
    "int main(int argc,char** argv){\n"
    " {auto gl=[](const char* k,long& v){const char* s=getenv(k);if(s)v=atol(s);};gl(\"X_TICK\",X_TICK);gl(\"X_CLEAR\",X_CLEAR);gl(\"X_DEDUP\",X_DEDUP);gl(\"X_DISTINCT\",X_DISTINCT);gl(\"X_CUR2\",X_CUR2);gl(\"X_NODE\",X_NODE);"
    "const char* s=getenv(\"X_SCALE\");if(s)X_SCALE=atof(s);s=getenv(\"X_CUM\");if(s)X_CUM=atoi(s)!=0;}")
src = "// DERIVED by falsifier_n1/build_reprice.py from cycle_n1/n1_capped.cpp. Not the N1 program.\n" + src
open(sys.argv[2], "x").write(src)
print("edits applied:", n_edits)
