#!/usr/bin/env python3
"""Falsifier N0: build a parameterised copy of cycle_n0/n0_map.cpp.

The solver, the four rules and the certainty-equivalent reference are kept verbatim.
Changes, each an exact single-occurrence replacement that is asserted:
  * horizon T and attempt budget ATT become compile-time macros (PROBE_T, PROBE_ATT,
    defaults 8 and 4) and the fixed table sizes 5, 17, 9, 81 follow them;
  * main() is replaced by one that reads environments from a file, one per line:
      NAME PRICE RELIABILITY ERASURE PASSIVE(0|1) P00 P10 P01 P11 MASK:CONJ[,MASK:CONJ...]
    (the target list is repeated by t mod its length) and prints one JSON line each.
With defaults and the original 80 environments it must reproduce run1/map.json.

usage: build_n0_probe.py n0_map.cpp NEW_OUTPUT.cpp
"""
import hashlib, os, sys
src, dst = sys.argv[1:3]
text = open(src).read()
assert not os.path.exists(dst), "refuse to overwrite"
REPL = [
 ("constexpr int T=8,NB=4,NBLK=2,ATT=4;",
  "#ifndef PROBE_T\n#define PROBE_T 8\n#endif\n#ifndef PROBE_ATT\n#define PROBE_ATT 4\n#endif\nconstexpr int T=PROBE_T,NB=4,NBLK=2,ATT=PROBE_ATT,MW=2*T+1,NW=2*ATT+1;"),
 ("struct Field{array<vector<double>,5> a;};", "struct Field{array<vector<double>,ATT+1> a;};"),
 ("struct Act{array<vector<signed char>,5> a2,a1;};", "struct Act{array<vector<signed char>,ATT+1> a2,a1;};"),
 ("Ball mb,nbll;array<int,5> nsz{};", "Ball mb,nbll;array<int,ATT+1> nsz{};"),
 ("bt.resize(17*17*9*9);for(int mx=-8;mx<=8;mx++)for(int my=-8;my<=8;my++)for(int nx=-4;nx<=4;nx++)for(int ny=-4;ny<=4;ny++){",
  "bt.resize(size_t(MW)*MW*NW*NW);for(int mx=-T;mx<=T;mx++)for(int my=-T;my<=T;my++)for(int nx=-ATT;nx<=ATT;nx++)for(int ny=-ATT;ny<=ATT;ny++){"),
 ("bt[size_t(((mx+8)*17+(my+8))*81+(nx+4)*9+(ny+4))]=b;", "bt[size_t(((mx+T)*MW+(my+T))*(NW*NW)+(nx+ATT)*NW+(ny+ATT))]=b;"),
 ("mpart[i][l]=((mb.v[i][2*l]+8)*17+(mb.v[i][2*l+1]+8))*81;", "mpart[i][l]=((mb.v[i][2*l]+T)*MW+(mb.v[i][2*l+1]+T))*(NW*NW);"),
 ("npart[i][l]=(nbll.v[i][2*l]+4)*9+(nbll.v[i][2*l+1]+4);", "npart[i][l]=(nbll.v[i][2*l]+ATT)*NW+(nbll.v[i][2*l+1]+ATT);"),
 ("const array<vector<signed char>,5>* act,array<vector<signed char>,5>* rec", "const array<vector<signed char>,ATT+1>* act,array<vector<signed char>,ATT+1>* rec"),
 ("return s[0]+5*s[1]+25*s[2]+125*s[3];", "const int B1=ATT+1;return s[0]+B1*s[1]+B1*B1*s[2]+B1*B1*B1*s[3];"),
]
for old, new in REPL:
    assert text.count(old) == 1, old
    text = text.replace(old, new)
cut = text.index("static array<Target,T> rep(")
assert text.count("int main(int argc,char** argv){") == 1 and text.index("int main(int argc,char** argv){") > cut
NEW_MAIN = r'''#include <sstream>
int main(int argc,char** argv){
 if(argc!=3){cerr<<"usage: n0_probe THREADS ENV_FILE\n";return 2;}int nth=atoi(argv[1]);ifstream in(argv[2]);ck(in.good(),"environment file");
 const double taus[]={0.25,0.5,1,2,3};cout<<setprecision(12);string line;
 while(getline(in,line)){if(line.empty()||line[0]=='#')continue;istringstream ss(line);Env e;int passive;string sched;
  ss>>e.name>>e.price>>e.rel>>e.erase>>passive>>e.prior[0]>>e.prior[1]>>e.prior[2]>>e.prior[3]>>sched;ck(!ss.fail(),"environment line");e.passive=passive!=0;
  vector<Target> base;size_t p=0;while(p<sched.size()){size_t c=sched.find(',',p);if(c==string::npos)c=sched.size();string it=sched.substr(p,c-p);size_t q=it.find(':');ck(q!=string::npos,"target");Target f;f.mask=atoi(it.substr(0,q).c_str());f.conj=atoi(it.substr(q+1).c_str())!=0;ck(f.mask>0&&f.mask<16,"mask");base.push_back(f);p=c+1;}
  for(int t=0;t<T;t++)e.fs[t]=base[t%base.size()];
  Solver S;S.setup(e,nth);S.risk_sums();Actions ce;double opt=S.backward(nullptr,nullptr,true),ce_model=S.backward(nullptr,&ce,false);
  auto val=[&](const Actions& A){return S.backward(&A,nullptr,true);};
  double v_never=val(S.never()),v_my=val(S.myopic(0)),v_set=val(S.setvoi()),v_ce=val(ce);double v_tau=1e9,btau=0;for(double tau:taus){double v=val(S.myopic(tau));if(v<v_tau){v_tau=v;btau=tau;}}
  double best=min(min(v_never,v_my),min(v_tau,v_set)),head=best-opt;
  ck(opt<=v_never+1e-9&&opt<=v_my+1e-9&&opt<=v_tau+1e-9&&opt<=v_set+1e-9&&opt<=v_ce+1e-9,"a rule beat the optimum");
  cout<<"{\"env\": \""<<e.name<<"\", \"T\": "<<T<<", \"attempts\": "<<ATT<<", \"price\": "<<e.price<<", \"rel\": "<<e.rel<<", \"erase\": "<<e.erase<<", \"passive\": "<<(e.passive?1:0)<<", \"prior\": ["<<e.prior[0]<<", "<<e.prior[1]<<", "<<e.prior[2]<<", "<<e.prior[3]<<"], \"schedule\": \""<<sched<<"\", \"optimum\": "<<opt<<", \"never\": "<<v_never<<", \"myopic2\": "<<v_my<<", \"myopic2_best_threshold\": "<<v_tau<<", \"best_threshold\": "<<btau<<", \"set_rule\": "<<v_set<<", \"certainty_equivalent_replanning\": "<<v_ce<<", \"certainty_equivalent_model_value\": "<<ce_model<<", \"best_cap_feasible_rule\": "<<best<<", \"headroom\": "<<head<<"}"<<endl;}
 return 0;}
'''
out = text[:cut] + NEW_MAIN
open(dst, "w").write(out)
print("source", hashlib.sha256(open(src).read().encode()).hexdigest())
print("probe", hashlib.sha256(out.encode()).hexdigest())
