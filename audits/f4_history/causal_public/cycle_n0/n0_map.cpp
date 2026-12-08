// N0: exact headroom map over a class of priced-verification environments.
// Two hidden two-bit blocks are decision-relevant; eight decisions; four paid
// attempts shared across the episode, at most two per tick. For each environment
// the optimum over all causal policies and the exact expected cost of several
// conventional acquisition rules are computed on the same state space. No sampling.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;
constexpr int T=8,NB=4,NBLK=2,ATT=4;
constexpr double EPS=1e-9,P_NOW=.75*.70,P_D1=.1125/.475,P_D2=.1125/.3625,VALID=.88,RA=219.0/79.0;
static void ck(bool v,const char* what){if(!v){fprintf(stderr,"FAILED: %s\n",what);abort();}}
struct Target{int mask=0;bool conj=false;};
struct Env{string name;double price=2,rel=.85,erase=.15;bool passive=true;array<double,4> prior{{.56,.04,.04,.36}};array<Target,T> fs{};};
template<class F> static void pfor(long n,int nth,F f){if(n<2048||nth==1){for(long x=0;x<n;x++)f(x);return;}vector<thread> th;atomic<long> next(0);const long chunk=max(1L,min(4096L,n/(8L*nth)+1));for(int k=0;k<nth;k++)th.emplace_back([&]{for(;;){long i=next.fetch_add(chunk);if(i>=n)break;long e=min(n,i+chunk);for(long x=i;x<e;x++)f(x);}});for(auto& t:th)t.join();}
struct Ball{int dim=0,rad=0,N=0;vector<array<signed char,8>> v;vector<int> norm,cnt,nbr;
 void build(int d,int r){dim=d;rad=r;vector<pair<int,array<signed char,8>>> all;array<signed char,8> cur{};
  function<void(int,int)> rec=[&](int i,int left){if(i==d){all.push_back({r-left,cur});return;}for(int x=-left;x<=left;x++){cur[i]=(signed char)x;rec(i+1,left-abs(x));}cur[i]=0;};
  rec(0,r);stable_sort(all.begin(),all.end(),[](const auto& a,const auto& b){return a.first<b.first;});N=(int)all.size();v.resize(N);norm.resize(N);cnt.assign(r+1,0);
  unordered_map<uint64_t,int> idx;auto key=[&](const array<signed char,8>& x){uint64_t k=0;for(int i=0;i<d;i++)k=k*32+uint64_t(x[i]+12);return k;};
  for(int i=0;i<N;i++){v[i]=all[i].second;norm[i]=all[i].first;idx[key(v[i])]=i;for(int q=norm[i];q<=r;q++)cnt[q]++;}
  nbr.assign(size_t(N)*2*d,-1);for(int i=0;i<N;i++)for(int j=0;j<d;j++)for(int s=0;s<2;s++){auto x=v[i];x[j]=(signed char)(x[j]+(s?-1:1));int nn=0;for(int q=0;q<d;q++)nn+=abs(x[q]);if(nn<=r)nbr[size_t(i)*2*d+2*j+s]=idx.at(key(x));}}
 int go(int i,int j,int s)const{return nbr[size_t(i)*2*dim+2*j+s];}};
struct BE{double px,py,ex,ey,exy,p11;};
struct Field{array<vector<double>,5> a;};
// actions[t][v] : stage-2 and stage-1 choice per (b, state); -1 = stop
struct Act{array<vector<signed char>,5> a2,a1;};
using Actions=array<array<Act,4>,T>;

struct Solver{
 Env e;int M=0,nth=1;Ball mb,nbll;array<int,5> nsz{};long NN=0;vector<BE> bt;vector<array<int,NBLK>> mpart,npart;array<array<int,NBLK>,T> tsub{};double RC=0;
 void setup(const Env& env,int threads){e=env;nth=threads;M=e.passive?T:0;RC=e.rel/(1-e.rel);mb.build(NB,M);nbll.build(NB,ATT);NN=nbll.N;for(int b=0;b<=ATT;b++)nsz[b]=nbll.cnt[ATT-b];
  for(int t=0;t<T;t++)for(int l=0;l<NBLK;l++)tsub[t][l]=(e.fs[t].mask>>(2*l))&3;
  bt.resize(17*17*9*9);for(int mx=-8;mx<=8;mx++)for(int my=-8;my<=8;my++)for(int nx=-4;nx<=4;nx++)for(int ny=-4;ny<=4;ny++){double w[4],s=0;for(int j=0;j<4;j++){w[j]=e.prior[j];if(j&1)w[j]*=pow(RA,mx)*pow(RC,nx);if(j&2)w[j]*=pow(RA,my)*pow(RC,ny);s+=w[j];}for(double& x:w)x/=s;BE b;b.px=w[1]+w[3];b.py=w[2]+w[3];b.p11=w[3];b.ex=2*b.px-1;b.ey=2*b.py-1;b.exy=w[0]+w[3]-w[1]-w[2];bt[size_t(((mx+8)*17+(my+8))*81+(nx+4)*9+(ny+4))]=b;}
  mpart.resize(mb.N);for(int i=0;i<mb.N;i++)for(int l=0;l<NBLK;l++)mpart[i][l]=((mb.v[i][2*l]+8)*17+(mb.v[i][2*l+1]+8))*81;
  npart.resize(nbll.N);for(int i=0;i<nbll.N;i++)for(int l=0;l<NBLK;l++)npart[i][l]=(nbll.v[i][2*l]+4)*9+(nbll.v[i][2*l+1]+4);}
 inline const BE& be(int mi,int ni,int l)const{return bt[size_t(mpart[mi][l]+npart[ni][l])];}
 inline void probs(int mi,int ni,double* px)const{for(int l=0;l<NBLK;l++){const BE& b=be(mi,ni,l);px[2*l]=b.px;px[2*l+1]=b.py;}}
 inline double risk(int t,int mi,int ni)const{if(!e.fs[t].conj){double v=1;for(int l=0;l<NBLK;l++){int s=tsub[t][l];if(!s)continue;const BE& b=be(mi,ni,l);v*=s==1?b.ex:s==2?b.ey:b.exy;}return 5*(1-fabs(v));}double p=1;for(int l=0;l<NBLK;l++){int s=tsub[t][l];if(!s)continue;const BE& b=be(mi,ni,l);p*=s==1?b.px:s==2?b.py:b.p11;}return 5*(1-fabs(2*p-1));}
 inline void pz(double px,double& pp,double& pm)const{pp=(1-e.erase)*(px*e.rel+(1-px)*(1-e.rel));pm=(1-e.erase)-pp;}
 long nm(int t)const{return mb.cnt[min(M,t+1)];}
 // Purchase stage. act==nullptr: optimise (and record into rec if given). Otherwise follow act.
 void buy_stage(const Field& stop,const Field& cont,Field& out,long NMt,const array<vector<signed char>,5>* act,array<vector<signed char>,5>* rec)const{for(int b=0;b<=ATT;b++)out.a[b].assign(size_t(NMt)*nsz[b],0);out.a[0]=stop.a[0];if(rec)for(int b=0;b<=ATT;b++)(*rec)[b].assign(size_t(NMt)*nsz[b],-1);
  for(int b=1;b<=ATT;b++){const vector<double>&S=stop.a[b],&Cn=cont.a[b-1];vector<double>& O=out.a[b];const long sb=nsz[b],sc=nsz[b-1];
   pfor(NMt,nth,[&](long mi){double px[NB];for(long ni=0;ni<sb;ni++){probs((int)mi,(int)ni,px);auto val=[&](int j){double pp,pm;pz(px[j],pp,pm);return e.price+e.erase*Cn[mi*sc+ni]+pp*Cn[mi*sc+nbll.go((int)ni,j,0)]+pm*Cn[mi*sc+nbll.go((int)ni,j,1)];};
     if(act){int j=(*act)[b][mi*sb+ni];O[mi*sb+ni]=j<0?S[mi*sb+ni]:val(j);}
     else{double best=S[mi*sb+ni];int bj=-1;for(int j=0;j<NB;j++){double v=val(j);if(v<best-1e-12){best=v;bj=j;}}O[mi*sb+ni]=best;if(rec)(*rec)[b][mi*sb+ni]=(signed char)bj;}}});}}
 void arrive(const Field& in,Field& out,long NMt)const{for(int b=0;b<=ATT;b++){out.a[b].assign(size_t(NMt)*nsz[b],0);const vector<double>& I=in.a[b];vector<double>& O=out.a[b];const long sb=nsz[b];
   pfor(NMt,nth,[&](long mi){double px[NB];for(long ni=0;ni<sb;ni++){probs((int)mi,(int)ni,px);double acc=0,pin=0;for(int j=0;j<NB;j++){double gp=VALID/8*(px[j]*219+(1-px[j])*79)/400,gm=VALID/8*(px[j]*79+(1-px[j])*219)/400;pin+=gp+gm;int a=mb.go((int)mi,j,0),c=mb.go((int)mi,j,1);if(a>=0&&a<NMt)acc+=gp*I[size_t(a)*sb+ni];if(c>=0&&c<NMt)acc+=gm*I[size_t(c)*sb+ni];}O[mi*sb+ni]=acc+(1-pin)*I[mi*sb+ni];}});}}
 // Backward pass. arrivals=false solves the certainty-equivalent model with no passive groups.
 double backward(const Actions* act,Actions* rec,bool arrivals)const{array<Field,4> Anext,Acur;const double pn=arrivals&&e.passive?P_NOW:0,p1=arrivals&&e.passive?P_D1:0,p2=arrivals&&e.passive?P_D2:0;
  for(int t=T-1;t>=0;t--){const long NMt=nm(t);array<array<Field,4>,4> CD;
   for(int v=0;v<4;v++){Field W0,W1;for(int b=0;b<=ATT;b++){W0.a[b].assign(size_t(NMt)*nsz[b],0);vector<double>& O=W0.a[b];const long sb=nsz[b];const vector<double>* An=(t+1<T)?&Anext[v].a[b]:nullptr;pfor(NMt,nth,[&](long mi){for(long ni=0;ni<sb;ni++)O[mi*sb+ni]=risk(t,(int)mi,(int)ni)+(An?(*An)[mi*sb+ni]:0.0);});}
    buy_stage(W0,W0,W1,NMt,act?&(*act)[t][v].a1:nullptr,rec?&(*rec)[t][v].a1:nullptr);buy_stage(W0,W1,CD[0][v],NMt,act?&(*act)[t][v].a2:nullptr,rec?&(*rec)[t][v].a2:nullptr);for(int k=1;k<=3;k++)arrive(CD[k-1][v],CD[k][v],NMt);}
   const long NMa=mb.cnt[min(M,t)];
   for(int u=0;u<4;u++){int u1=u>>1,u2=u&1;for(int b=0;b<=ATT;b++){const long sb=nsz[b];vector<double>& O=Acur[u].a[b];O.assign(size_t(NMa)*sb,0);
     for(int a0=0;a0<2;a0++)for(int a1=0;a1<(u1?1:2);a1++)for(int a2=0;a2<(u2?1:2);a2++){double pr=(a0?pn:1-pn)*(u1?1.0:(a1?p1:1-p1))*(u2?1.0:(a2?p2:1-p2));if(pr==0)continue;int k=a0+a1+a2,v=a0*2+(u1?1:a1);const vector<double>& I=CD[k][v].a[b];for(size_t i=0;i<O.size();i++)O[i]+=pr*I[i];}}}
   Anext=std::move(Acur);}
  return Anext[3].a[ATT][0]/(10.0*T);}
 // ---- conventional acquisition rules (state feedback; independent of pending status) ----
 // rs[t](mi,ni): sum of Bayes risks of the decisions at ticks t..T-1 under the current belief.
 vector<vector<double>> rs;
 void risk_sums(){rs.assign(T+1,{});rs[T].assign(size_t(mb.N)*NN,0);for(int t=T-1;t>=0;t--){rs[t].assign(size_t(mb.N)*NN,0);const long NMt=nm(t);pfor(NMt,nth,[&](long mi){for(long ni=0;ni<NN;ni++)rs[t][mi*NN+ni]=rs[t+1][mi*NN+ni]+risk(t,(int)mi,(int)ni);});}}
 // one check of bit j applied to a function of the paid counts
 inline double kq(const vector<double>& F,long mi,long ni,int j,double pxj)const{double pp,pm;pz(pxj,pp,pm);return e.erase*F[mi*NN+ni]+pp*F[mi*NN+nbll.go((int)ni,j,0)]+pm*F[mi*NN+nbll.go((int)ni,j,1)];}
 static void same_all_v(Actions& A){for(int t=0;t<T;t++)for(int v=1;v<4;v++)A[t][v]=A[t][0];}
 // Myopic two-check rule: the archived acquisition objective solved exactly, with threshold tau.
 Actions myopic(double tau)const{Actions A;for(int t=0;t<T;t++){const long NMt=nm(t);const vector<double>& R=rs[t];vector<double> best1(size_t(NMt)*NN,0);vector<signed char> arg1(size_t(NMt)*NN,-1);
   pfor(NMt,nth,[&](long mi){double px[NB];for(long ni=0;ni<NN;ni++){if(nbll.norm[ni]>=ATT)continue;probs((int)mi,(int)ni,px);double lb=tau;int bq=-1;for(int j=0;j<NB;j++){double net=R[mi*NN+ni]-kq(R,mi,ni,j,px[j])-e.price;if(net>lb+EPS){lb=net;bq=j;}}if(bq>=0){best1[mi*NN+ni]=lb;arg1[mi*NN+ni]=(signed char)bq;}}});
   Act& a=A[t][0];for(int b=0;b<=ATT;b++){a.a1[b].assign(size_t(NMt)*nsz[b],-1);a.a2[b].assign(size_t(NMt)*nsz[b],-1);if(b==0)continue;const long sb=nsz[b];
    pfor(NMt,nth,[&](long mi){double px[NB];for(long ni=0;ni<sb;ni++){a.a1[b][mi*sb+ni]=arg1[mi*NN+ni];if(b==1){a.a2[b][mi*sb+ni]=arg1[mi*NN+ni];continue;}probs((int)mi,(int)ni,px);double lb=tau;int bq=-1;for(int j=0;j<NB;j++){double pp,pm;pz(px[j],pp,pm);double net=R[mi*NN+ni]-kq(R,mi,ni,j,px[j])-e.price;auto pos=[&](long n2){return best1[mi*NN+n2];};double low=net+e.erase*pos(ni)+pp*pos(nbll.go((int)ni,j,0))+pm*pos(nbll.go((int)ni,j,1));if(low>lb+EPS){lb=low;bq=j;}}a.a2[b][mi*sb+ni]=(signed char)bq;}});}}
  same_all_v(A);return A;}
 // Receding-horizon set rule: value every multiset of at most b checks as if bought now, buy the first bit of the best.
 Actions setvoi()const{Actions A;vector<array<int,NB>> sets;for(int a=0;a<=ATT;a++)for(int b=0;a+b<=ATT;b++)for(int c=0;a+b+c<=ATT;c++)for(int d=0;a+b+c+d<=ATT;d++)if(a+b+c+d>0)sets.push_back({a,b,c,d});stable_sort(sets.begin(),sets.end(),[](const auto& x,const auto& y){return x[0]+x[1]+x[2]+x[3]<y[0]+y[1]+y[2]+y[3];});
  unordered_map<int,int> id;auto code=[](const array<int,NB>& s){return s[0]+5*s[1]+25*s[2]+125*s[3];};
  for(int t=0;t<T;t++){const long NMt=nm(t);const vector<double>& R=rs[t];vector<vector<double>> F(sets.size());id.clear();
   for(size_t k=0;k<sets.size();k++){id[code(sets[k])]=(int)k;int j=0;while(!sets[k][j])j++;auto prev=sets[k];prev[j]--;int sz=sets[k][0]+sets[k][1]+sets[k][2]+sets[k][3];const vector<double>& G=sz==1?R:F[id.at(code(prev))];F[k].assign(size_t(NMt)*NN,0);pfor(NMt,nth,[&](long mi){double px[NB];for(long ni=0;ni<NN;ni++){if(nbll.norm[ni]+sz>ATT)continue;probs((int)mi,(int)ni,px);F[k][mi*NN+ni]=kq(G,mi,ni,j,px[j]);}});}
   Act& a=A[t][0];for(int b=0;b<=ATT;b++){a.a1[b].assign(size_t(NMt)*nsz[b],-1);a.a2[b].assign(size_t(NMt)*nsz[b],-1);if(b==0)continue;const long sb=nsz[b];
    pfor(NMt,nth,[&](long mi){for(long ni=0;ni<sb;ni++){double lb=0;int bq=-1;for(size_t k=0;k<sets.size();k++){int sz=sets[k][0]+sets[k][1]+sets[k][2]+sets[k][3];if(sz>b)break;double v=R[mi*NN+ni]-F[k][mi*NN+ni]-e.price*sz;if(v>lb+EPS){lb=v;int j=0;while(!sets[k][j])j++;bq=j;}}a.a1[b][mi*sb+ni]=a.a2[b][mi*sb+ni]=(signed char)bq;}});}}
  same_all_v(A);return A;}
 Actions never()const{Actions A;for(int t=0;t<T;t++){const long NMt=nm(t);for(int v=0;v<4;v++)for(int b=0;b<=ATT;b++){A[t][v].a1[b].assign(size_t(NMt)*nsz[b],-1);A[t][v].a2[b].assign(size_t(NMt)*nsz[b],-1);}}return A;}
};

static array<Target,T> rep(const vector<Target>& base){array<Target,T> f{};for(int t=0;t<T;t++)f[t]=base[t%base.size()];return f;}
int main(int argc,char** argv){
 if(argc!=3){cerr<<"usage: n0_map THREADS NEW_OUTPUT_FILE\n";return 2;}int nth=atoi(argv[1]);string out=argv[2];{ifstream probe(out);ck(!probe.good(),"output file already exists");}
 // local bits: block 0 = {0,1}, block 1 = {2,3}
 const Target P_ac{0b0101,false},P_bd{0b1010,false},P_abc{0b0111,false},P_all{0b1111,false},C_bd{0b1010,true},C_ac{0b0101,true},C_ab{0b0011,true},C_cd{0b1100,true};
 vector<pair<string,array<Target,T>>> schedules={{"L_persistent_4",rep({P_ac,C_bd,P_abc})},{"parity4_repeated",rep({P_all})},{"parity3_repeated",rep({P_abc})},{"mixed_4",rep({P_all,C_ac,P_bd,C_bd})},{"eight_distinct",rep({P_ac,P_bd,P_abc,P_all,C_ac,C_bd,C_ab,C_cd})}};
 const double taus[]={0.25,0.5,1,2,3};ofstream js(out);js<<setprecision(12);js<<"[\n";bool first=true;double worst=-1;string worstname;int count=0;
 for(double price:{1.0,2.0})for(double rel:{.85,.95})for(int passive=1;passive>=0;passive--)for(int corr=1;corr>=0;corr--)for(auto& sc:schedules){
  Env e;e.price=price;e.rel=rel;e.passive=passive;if(!corr)e.prior={{.25,.25,.25,.25}};e.fs=sc.second;e.name=sc.first+"|price"+to_string((int)price)+"|rel"+to_string((int)round(rel*100))+(passive?"|passive":"|nopassive")+(corr?"|corr":"|uniform");
  Solver S;S.setup(e,nth);S.risk_sums();Actions ce;double opt=S.backward(nullptr,nullptr,true),ce_model=S.backward(nullptr,&ce,false);
  auto val=[&](const Actions& A){return S.backward(&A,nullptr,true);};
  double v_never=val(S.never()),v_my=val(S.myopic(0)),v_set=val(S.setvoi()),v_ce=val(ce);double v_tau=1e9,btau=0;for(double tau:taus){double v=val(S.myopic(tau));if(v<v_tau){v_tau=v;btau=tau;}}
  double best=min(min(v_never,v_my),min(v_tau,v_set)),head=best-opt;if(head>worst){worst=head;worstname=e.name;}count++;
  ck(opt<=v_never+1e-9&&opt<=v_my+1e-9&&opt<=v_tau+1e-9&&opt<=v_set+1e-9&&opt<=v_ce+1e-9,"a rule beat the optimum");
  js<<(first?"":",\n")<<" {\"env\": \""<<e.name<<"\", \"optimum\": "<<opt<<", \"never\": "<<v_never<<", \"myopic2\": "<<v_my<<", \"myopic2_best_threshold\": "<<v_tau<<", \"best_threshold\": "<<btau<<", \"set_rule\": "<<v_set<<", \"certainty_equivalent_replanning\": "<<v_ce<<", \"certainty_equivalent_model_value\": "<<ce_model<<", \"best_cap_feasible_rule\": "<<best<<", \"headroom\": "<<head<<", \"headroom_vs_certainty_equivalent\": "<<v_ce-opt<<"}";first=false;
  cout<<e.name<<" opt "<<opt<<" never "<<v_never<<" myopic "<<v_my<<" tau "<<v_tau<<" set "<<v_set<<" ce "<<v_ce<<" headroom "<<head<<endl;}
 js<<"\n]\n";cout<<"environments "<<count<<" largest headroom "<<worst<<" at "<<worstname<<endl;return 0;}
