// DERIVED by falsifier_n1/build_reprice.py from cycle_n1/n1_capped.cpp. Not the N1 program.
// N1: a depth-limited exact planner under the archived work allowance.
// Public development only. See PROTOCOL.md in this directory. No candidate here.
//
// Bits a,b | c,d = bits 0,1 | 2,3. Block state j in 0..3: x=(j&1), y=(j>>1)&1.
// Usage: n1_capped MODE NEW_OUTPUT_FILE [THREADS]
//   MODE = calibrate  (three N0 grid environments without passive, two with)
//   MODE = declared   (cases A, B, C, D of the protocol)
//        n1_capped list NEW_OUTPUT_FILE THREADS SHORTLIST_TSV   (protocol amendment 2)
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;

static void ck(bool v,const char* what){if(!v){fprintf(stderr,"FAILED: %s\n",what);abort();}}

struct Target{int mask=0;bool conj=false;};
struct Env{string name;int T=8;vector<Target> fs;double price=2,rel=.85,erase=.15;array<double,4> prior{{.25,.25,.25,.25}};bool passive=false;double ref_opt=-1,ref_ce=-1,ref_never=-1;};

constexpr double RA=219.0/79.0;                 // passive likelihood ratio (L/M stream)
constexpr double P_STAMP=.75,P_USABLE=.88,P_AGREE=.745,P_RIGHT=219.0/298.0;
constexpr long LIMIT1=295000;                   // archived planning limit at multiplier 1
constexpr double INF=numeric_limits<double>::infinity();

// Charges, fixed in PROTOCOL.md before any count was seen.
static long X_TICK=0,X_CLEAR=0,X_DEDUP=0,X_DISTINCT=0,X_CUR2=0,X_NODE=0;static double X_SCALE=1.0;static bool X_CUM=false; // falsifier N1 knobs
static bool G_TIE=false;   // Amendment 3 (post hoc): prefer, among tied checks, the lower expected loss at the current decision
constexpr long W_BLOCK=160,W_MOMENTS=300,W_TABLE=30,W_MARGIN=24,W_MOMENT=32,W_RISK=12,W_ACC=32,W_WRAP=20,W_NODE=92,W_Q=80,W_STEP=62;

inline int idx2(int dx,int dy){return (dx+4)*9+(dy+4);}
inline int key4(const array<int,4>& d){return ((d[0]+4)*9+(d[1]+4))*81+(d[2]+4)*9+(d[3]+4);}

struct Planner{
 const Env& e;double RC;
 explicit Planner(const Env& env):e(env),RC(env.rel/(1-env.rel)){}
 // per-solve tables
 struct BS{bool have=false;double ex=0,ey=0,exy=0;};
 array<array<BS,81>,2> bt;
 vector<double> Rall,Rfut,V,N;vector<char> haveR,haveV;vector<signed char> act;
 array<array<double,4>,2> root{};int tick=0,D=0;long work=0;long nBlock=0,nJoint=0,nNode=0;
 struct DT{Target f;int call=0,cfut=0;long charge=0;};vector<DT> dts;
 void block(int b,int dx,int dy){BS& s=bt[b][idx2(dx,dy)];if(s.have)return;s.have=true;double w[4],sum=0;for(int j=0;j<4;j++){w[j]=root[b][j];if(j&1)w[j]*=pow(RC,dx);if(j&2)w[j]*=pow(RC,dy);sum+=w[j];}for(double& x:w)x/=sum;s.ex=2*(w[1]+w[3])-1;s.ey=2*(w[2]+w[3])-1;s.exy=w[0]+w[3]-w[1]-w[2];work+=W_MOMENTS+((dx||dy)?W_BLOCK:0);nBlock++;}
 double mom(int b,const array<int,4>& d,int sub)const{const BS& s=bt[b][idx2(d[2*b],d[2*b+1])];return sub==1?s.ex:sub==2?s.ey:s.exy;}
 double margin(const Target& f,const array<int,4>& d)const{
  if(!f.conj){double v=1;for(int b=0;b<2;b++){int sub=(f.mask>>(2*b))&3;if(sub)v*=mom(b,d,sub);}return v;}
  if(__builtin_popcount(unsigned(f.mask))!=2){double pr=1;for(int b=0;b<2;b++){int sub=(f.mask>>(2*b))&3;if(!sub)continue;pr*=sub==3?(1+mom(b,d,1)+mom(b,d,2)+mom(b,d,3))/4:(1+mom(b,d,sub))/2;}return 2*pr-1;} // conjunction of 1, 3 or 4 bits
  int x=__builtin_ctz(unsigned(f.mask)),y=31-__builtin_clz(unsigned(f.mask));
  double a1=mom(x/2,d,1<<(x%2)),a2=mom(y/2,d,1<<(y%2)),a3=(x/2==y/2)?mom(x/2,d,3):a1*a2;return (a1+a2+a3-1)/2;}
 static long target_charge(const Target& f){
  if(!f.conj){int blocks=0;for(int b=0;b<2;b++)if((f.mask>>(2*b))&3)blocks++;return W_MARGIN+W_MOMENT+W_TABLE*blocks+W_RISK+W_ACC;}
  if(__builtin_popcount(unsigned(f.mask))!=2){int m=0;for(int b=0;b<2;b++){int sub=(f.mask>>(2*b))&3;if(sub)m+=sub==3?3:1;}return W_MARGIN+W_MOMENT*m+W_TABLE*m+W_RISK+W_ACC;} // same rule: 32 per moment, 30 per table read
  int x=__builtin_ctz(unsigned(f.mask)),y=31-__builtin_clz(unsigned(f.mask));int reads=2+((x/2==y/2)?1:2);return W_MARGIN+3*W_MOMENT+W_TABLE*reads+W_RISK+W_ACC;}
 void evalR(const array<int,4>& d){int k=key4(d);if(haveR[size_t(k)])return;haveR[size_t(k)]=1;double a=0,f=0;work+=W_WRAP+2*W_TABLE;for(auto& t:dts){double r=5*(1-fabs(margin(t.f,d)));if(r<0)r=0;a+=t.call*r;f+=t.cfut*r;work+=t.charge;}Rall[size_t(k)]=a;Rfut[size_t(k)]=f;nJoint++;}
 double pz(const array<int,4>& d,int q,int z)const{if(z==0)return e.erase;double m=mom(q/2,d,1<<(q%2));return (1-e.erase)*(1+z*(2*e.rel-1)*m)/2;}
 // value after j purchases of the plan; j<=1 current tick, j>=2 next tick (j==2: the current decision is taken first)
 double val(array<int,4> d,int j){
  int k=key4(d);size_t id=size_t(k)*5+size_t(j);if(haveV[id])return V[id];
  evalR(d);work+=W_NODE+X_NODE;nNode++;double best;int a=-1;
  double nown=0;
  if(j<2&&!G_TIE){best=Rall[size_t(k)];if(j<D)for(int q=0;q<4;q++){work+=W_Q+W_STEP;double v=e.price;for(int z=-1;z<=1;z++){work+=W_STEP;array<int,4> c=d;c[size_t(q)]+=z;double pr=pz(d,q,z);double child=(j+1<2)?val(c,j+1):cur2(c);v+=pr*child;}if(v<best-1e-12){best=v;a=q;}}}
  else if(j<2){best=Rall[size_t(k)];nown=Rall[size_t(k)]-Rfut[size_t(k)];double bv=INF,bn=INF;int bq=-1;
   if(j<D)for(int q=0;q<4;q++){work+=W_Q+W_STEP;double v=e.price,nq=0;for(int z=-1;z<=1;z++){work+=2*W_STEP;array<int,4> c=d;c[size_t(q)]+=z;double pr=pz(d,q,z);double child,cn;if(j+1<2){child=val(c,j+1);cn=N[size_t(key4(c))*5+size_t(j+1)];}else{child=cur2(c);cn=Rall[size_t(key4(c))]-Rfut[size_t(key4(c))];}v+=pr*child;nq+=pr*cn;}
    if(v<bv-1e-12||(v<=bv+1e-12&&nq<bn-1e-12)){bv=v;bn=nq;bq=q;}}
   if(bq>=0&&bv<best-1e-12){best=bv;a=bq;nown=bn;}}
  else{best=Rfut[size_t(k)];if(j<D)for(int q=0;q<4;q++){work+=W_Q+W_STEP;double v=e.price;for(int z=-1;z<=1;z++){work+=W_STEP;array<int,4> c=d;c[size_t(q)]+=z;v+=pz(d,q,z)*val(c,j+1);}if(v<best-1e-12){best=v;a=q;}}}
  haveV[id]=1;V[id]=best;N[id]=nown;act[id]=(signed char)a;return best;}
 // two purchases made this tick: decide now, then the next tick's purchases
 double cur2(const array<int,4>& d){evalR(d);int k=key4(d);double now=Rall[size_t(k)]-Rfut[size_t(k)];if(D<=2)return Rall[size_t(k)];work+=X_CUR2;return now+val(d,2);}
 double risk_now(const array<int,4>& d)const{int k=key4(d);ck(haveR[size_t(k)],"risk read before evaluation");return Rall[size_t(k)]-Rfut[size_t(k)];}
 void solve(const array<array<double,4>,2>& belief,int t,int depth){
  root=belief;tick=t;D=depth;work=0;nBlock=nJoint=nNode=0;for(auto& b:bt)for(auto& s:b)s.have=false;
  Rall.assign(6561,0);Rfut.assign(6561,0);haveR.assign(6561,0);V.assign(6561*5,0);N.assign(6561*5,0);haveV.assign(6561*5,0);act.assign(6561*5,-1);
  dts.clear();for(int u=t;u<e.T;u++){bool found=false;for(auto& x:dts)if(x.f.mask==e.fs[size_t(u)].mask&&x.f.conj==e.fs[size_t(u)].conj){x.call++;if(u>t)x.cfut++;found=true;}if(!found){DT x;x.f=e.fs[size_t(u)];x.call=1;x.cfut=u>t?1:0;x.charge=target_charge(x.f);dts.push_back(x);}}
  for(int b=0;b<2;b++)for(int dx=-depth;dx<=depth;dx++)for(int dy=-depth;dy<=depth;dy++)if(abs(dx)+abs(dy)<=depth)block(b,dx,dy);
  array<int,4> z{{0,0,0,0}};val(z,0);
  long ncmp=0;{vector<pair<int,bool>> seen;for(int u=t;u<e.T;u++){ncmp+=long(seen.size());bool f=false;for(auto& s:seen)if(s.first==e.fs[size_t(u)].mask&&s.second==e.fs[size_t(u)].conj)f=true;if(!f)seen.push_back({e.fs[size_t(u)].mask,e.fs[size_t(u)].conj});}}
  work+=X_TICK+X_DEDUP*ncmp+X_DISTINCT*long(dts.size())+(X_CLEAR?X_CLEAR*(nBlock+nJoint+nNode)+8:0);work=long(ceil(double(work)*X_SCALE-1e-9));}
 int action(const array<int,4>& d,int j)const{return act[size_t(key4(d))*5+size_t(j)];}
 double value(const array<int,4>& d,int j)const{size_t id=size_t(key4(d))*5+size_t(j);ck(haveV[id],"value read before evaluation");return V[id];}
 long bytes()const{return nBlock*3*8+nJoint*2*8+nNode*(8+1);}
};

array<array<double,4>,2> belief_of(const Env& e,const array<int,4>& pas,const array<int,4>& paid){
 double RC=e.rel/(1-e.rel);array<array<double,4>,2> out{};for(int b=0;b<2;b++){double s=0;for(int j=0;j<4;j++){double w=e.prior[size_t(j)];if(j&1)w*=pow(RA,pas[size_t(2*b)])*pow(RC,paid[size_t(2*b)]);if(j&2)w*=pow(RA,pas[size_t(2*b+1)])*pow(RC,paid[size_t(2*b+1)]);out[size_t(b)][size_t(j)]=w;s+=w;}for(double& x:out[size_t(b)])x/=s;}return out;}

// Work of a solve is independent of the belief: depth table per tick.
struct DepthTable{vector<array<long,5>> W;vector<array<long,5>> B;};
DepthTable depth_table(const Env& e){DepthTable t;t.W.resize(size_t(e.T));t.B.resize(size_t(e.T));Planner p(e);array<int,4> z{{0,0,0,0}};auto b=belief_of(e,z,z);for(int u=0;u<e.T;u++)for(int d=0;d<=4;d++){p.solve(b,u,d);t.W[size_t(u)][size_t(d)]=p.work;t.B[size_t(u)][size_t(d)]=p.bytes();}return t;}
int pick_depth(const Env& e,const DepthTable& dt,int t,int n,double limit){int cap=min(n,t==e.T-1?2:4),best=0;double cum=0;for(int d=1;d<=cap;d++){cum+=double(dt.W[size_t(t)][size_t(d)]);if((X_CUM?cum:double(dt.W[size_t(t)][size_t(d)]))<=limit)best=d;}return best;}

// One tick's plan as the agent would follow it: first action, second action per outcome.
struct TickPlan{int q1=-1;array<int,3> q2{{-1,-1,-1}};};

// Exact evaluation without a passive stream.
struct Exact{
 const Env& e;const DepthTable& dt;double limit;Planner p;map<array<int,6>,double> memo;long maxwork=0,maxbytes=0;vector<int> depth_used;
 Exact(const Env& env,const DepthTable& d,double lim):e(env),dt(d),limit(lim),p(env),depth_used(size_t(env.T),-1){}
 double go(int t,array<int,4> paid,int n){
  if(t==e.T)return 0;array<int,6> key{{t,paid[0],paid[1],paid[2],paid[3],n}};auto it=memo.find(key);if(it!=memo.end())return it->second;
  int D=pick_depth(e,dt,t,n,limit);array<int,4> z{{0,0,0,0}};p.solve(belief_of(e,z,paid),t,D);maxwork=max(maxwork,p.work);maxbytes=max(maxbytes,p.bytes());depth_used[size_t(t)]=max(depth_used[size_t(t)],D);
  // copy what the tick needs before recursion reuses the planner
  int q1=p.action(z,0);double r0=p.risk_now(z);
  struct Br{double pr;array<int,4> off;int q2;double r1;array<double,3> pr2;array<double,3> r2;};vector<Br> br;
  if(q1>=0)for(int z1=-1;z1<=1;z1++){Br b;b.off=z;b.off[size_t(q1)]+=z1;b.pr=p.pz(z,q1,z1);b.q2=(D>=2)?p.action(b.off,1):-1;p.evalR(b.off);b.r1=p.risk_now(b.off);b.pr2={{0,0,0}};b.r2={{0,0,0}};if(b.q2>=0)for(int z2=-1;z2<=1;z2++){array<int,4> o2=b.off;o2[size_t(b.q2)]+=z2;b.pr2[size_t(z2+1)]=p.pz(b.off,b.q2,z2);p.evalR(o2);b.r2[size_t(z2+1)]=p.risk_now(o2);}br.push_back(b);}
  double v;
  if(q1<0)v=r0+go(t+1,paid,n);
  else{v=0;for(auto& b:br){array<int,4> p1=paid;for(int i=0;i<4;i++)p1[size_t(i)]+=b.off[size_t(i)];double inner;if(b.q2<0)inner=b.r1+go(t+1,p1,n-1);else{inner=0;for(int z2=-1;z2<=1;z2++){array<int,4> p2=p1;p2[size_t(b.q2)]+=z2;inner+=b.pr2[size_t(z2+1)]*(e.price+b.r2[size_t(z2+1)]+go(t+1,p2,n-2));}}v+=b.pr*(e.price+inner);}}
  memo[key]=v;return v;}
};

// Monte Carlo with the passive stream. Loss is the posterior expected loss at each decision.
struct McOut{double sum=0,sum2=0;long n=0;long maxwork=0;};
struct PlanCacheVal{TickPlan pl;};
// lazy=true is a reference only (not the metered control): on an exact tie between buying now and
// not buying this tick in the no-arrival model it waits, as the N0 certainty-equivalent reference does.
McOut mc_run(const Env& e,const DepthTable& dt,double limit,long episodes,uint64_t seed,bool lazy){
 McOut out;mt19937_64 g(seed);auto U=[&]{return (g()>>11)*0x1.0p-53;};Planner p(e),p2(e);unordered_map<uint64_t,TickPlan> cache;
 auto next_value=[&](const array<int,4>& pas,const array<int,4>& paid,int t,int n)->double{if(t>=e.T)return 0;array<int,4> z{{0,0,0,0}};p2.solve(belief_of(e,pas,paid),t,pick_depth(e,dt,t,n,limit));return p2.value(z,0);};
 // risk under a belief for the current target, computed directly (no table)
 auto risk=[&](const array<int,4>& pas,const array<int,4>& paid,int t){auto b=belief_of(e,pas,paid);const Target& f=e.fs[size_t(t)];auto mm=[&](int blk,int sub){const auto& w=b[size_t(blk)];double ex=2*(w[1]+w[3])-1,ey=2*(w[2]+w[3])-1,exy=w[0]+w[3]-w[1]-w[2];return sub==1?ex:sub==2?ey:exy;};double v;if(!f.conj){v=1;for(int blk=0;blk<2;blk++){int sub=(f.mask>>(2*blk))&3;if(sub)v*=mm(blk,sub);}}else if(__builtin_popcount(unsigned(f.mask))!=2){double pr=1;for(int blk=0;blk<2;blk++){int sub=(f.mask>>(2*blk))&3;if(!sub)continue;pr*=sub==3?(1+mm(blk,1)+mm(blk,2)+mm(blk,3))/4:(1+mm(blk,sub))/2;}v=2*pr-1;}else{int x=__builtin_ctz(unsigned(f.mask)),y=31-__builtin_clz(unsigned(f.mask));double a1=mm(x/2,1<<(x%2)),a2=mm(y/2,1<<(y%2)),a3=(x/2==y/2)?mm(x/2,3):a1*a2;v=(a1+a2+a3-1)/2;}double r=5*(1-fabs(v));return r<0?0:r;};
 for(long ep=0;ep<episodes;ep++){
  int world=0;for(int b=0;b<2;b++){double x=U(),c=0;int j=0;for(;j<3;j++){c+=e.prior[size_t(j)];if(x<c)break;}world|=j<<(2*b);}
  array<int,4> pas{{0,0,0,0}},paid{{0,0,0,0}};int n=4;double cost=0;
  // arrivals[t] = list of (bit,sign)
  ck(e.T<=12,"horizon above 12");array<array<int,8>,12> arrq{};array<array<int,8>,12> arrs{};array<int,12> arrn{};
  for(int s=0;s<e.T;s++){if(!e.passive)break;bool stamp=U()<P_STAMP;int q=int(g()%8ULL);bool usable=U()<P_USABLE;bool agree=U()<P_AGREE;bool right=U()<P_RIGHT;double du=U();int delay=du<.70?0:du<.85?1:2;if(!stamp||!usable||!agree||q>=4)continue;int at=s+delay;if(at>=e.T)continue;int truth=(world>>q)&1?1:-1;int k=arrn[size_t(at)]++;arrq[size_t(at)][size_t(k)]=q;arrs[size_t(at)][size_t(k)]=right?truth:-truth;}
  for(int t=0;t<e.T;t++){
   for(int k=0;k<arrn[size_t(t)];k++)pas[size_t(arrq[size_t(t)][size_t(k)])]+=arrs[size_t(t)][size_t(k)];
   uint64_t key=uint64_t(t);for(int i=0;i<4;i++){ck(abs(pas[size_t(i)])<=8,"passive count outside key range");key=key*17+uint64_t(pas[size_t(i)]+8);}for(int i=0;i<4;i++)key=key*9+uint64_t(paid[size_t(i)]+4);key=key*5+uint64_t(n);
   auto it=cache.find(key);TickPlan pl;
   if(it==cache.end()){int D=pick_depth(e,dt,t,n,limit);array<int,4> z{{0,0,0,0}};p.solve(belief_of(e,pas,paid),t,D);out.maxwork=max(out.maxwork,p.work);pl.q1=p.action(z,0);
    if(lazy&&pl.q1>=0){double wait=p.risk_now(z)+next_value(pas,paid,t+1,n);if(p.value(z,0)>=wait-1e-12)pl.q1=-1;}
    if(pl.q1>=0&&D>=2)for(int z1=-1;z1<=1;z1++){array<int,4> o=z;o[size_t(pl.q1)]+=z1;int q2=p.action(o,1);
     if(lazy&&q2>=0){array<int,4> p1=paid;p1[size_t(pl.q1)]+=z1;double wait=p.risk_now(o)+next_value(pas,p1,t+1,n-1);if(p.value(o,1)>=wait-1e-12)q2=-1;}
     pl.q2[size_t(z1+1)]=q2;}
    cache.emplace(key,pl);}else pl=it->second;
   auto pay=[&](int q){n--;cost+=e.price;if(U()<e.erase)return 0;int truth=(world>>q)&1?1:-1;int zz=(U()<e.rel)?truth:-truth;paid[size_t(q)]+=zz;return zz;};
   if(pl.q1>=0){int z1=pay(pl.q1);int q2=pl.q2[size_t(z1+1)];if(q2>=0)pay(q2);}
   cost+=risk(pas,paid,t);}
  double c=cost/(10.0*e.T);out.sum+=c;out.sum2+=c*c;out.n++;}
 return out;}
McOut mc(const Env& e,const DepthTable& dt,double limit,long episodes,uint64_t seed,int threads,bool lazy){vector<McOut> part(static_cast<size_t>(threads));vector<thread> th;for(int i=0;i<threads;i++)th.emplace_back([&,i]{long m=episodes/threads+(i<episodes%threads?1:0);part[size_t(i)]=mc_run(e,dt,limit,m,seed+uint64_t(i),lazy);});for(auto& t:th)t.join();McOut o;for(auto& x:part){o.sum+=x.sum;o.sum2+=x.sum2;o.n+=x.n;o.maxwork=max(o.maxwork,x.maxwork);}return o;}

vector<Target> rep(const vector<Target>& base,int T){vector<Target> v;for(int t=0;t<T;t++)v.push_back(base[size_t(t)%base.size()]);return v;}

// Amendment 2: the same control on every environment of a shortlist file.
struct ListRow{string scan,schedule;Env e;double best_rule=0,headroom=0;bool ok_opt=true,ok_never=true;double c_never=0,c1=0,c2=0,cu=0,se1=0,se2=0;long w1=0,w2=0;int d1=0,d2=0;double c4=0,se4=0;long w4=0;int d4=0;string dt1,dt2,dt4;array<long,5> wt0{{0,0,0,0,0}};};
int run_list(const string& listp,const string& outp,int threads){
 ifstream in(listp);ck(in.good(),"cannot read shortlist");string line;getline(in,line);vector<ListRow> rows;
 while(getline(in,line)){if(line.empty())continue;vector<string> c;{string x;istringstream ss(line);while(getline(ss,x,'\t'))c.push_back(x);}ck(c.size()==16,"shortlist columns");
  ListRow r;r.scan=c[0];r.e.T=stoi(c[1]);ck(stoi(c[2])==4,"four attempts only");r.e.price=stod(c[3]);r.e.rel=stod(c[4]);r.e.erase=stod(c[5]);r.e.passive=stoi(c[6])!=0;for(int j=0;j<4;j++)r.e.prior[size_t(j)]=stod(c[size_t(7+j)]);r.schedule=c[11];
  vector<Target> cyc;{string x;istringstream ss(c[11]);while(getline(ss,x,',')){size_t k=x.find(':');ck(k!=string::npos,"schedule item");Target f;f.mask=stoi(x.substr(0,k));f.conj=stoi(x.substr(k+1))!=0;ck(f.mask>0&&f.mask<16,"mask");cyc.push_back(f);}}
  ck(!cyc.empty()&&r.e.T>=1&&r.e.T<=16,"schedule or horizon");for(int t=0;t<r.e.T;t++)r.e.fs.push_back(cyc[size_t(t)%cyc.size()]);
  r.e.ref_opt=stod(c[12]);r.e.ref_never=stod(c[13]);r.best_rule=stod(c[14]);r.headroom=stod(c[15]);r.e.name=c[0];rows.push_back(r);}
 atomic<size_t> next{0};vector<thread> th;
 for(int i=0;i<threads;i++)th.emplace_back([&]{for(;;){size_t k=next++;if(k>=rows.size())return;ListRow& r=rows[k];const Env& e=r.e;DepthTable dt=depth_table(e);r.d1=pick_depth(e,dt,0,4,double(LIMIT1));r.d2=pick_depth(e,dt,0,4,2.0*LIMIT1);r.d4=pick_depth(e,dt,0,4,4.0*LIMIT1);for(int d=0;d<=4;d++)r.wt0[size_t(d)]=dt.W[0][size_t(d)];for(int t=0;t<e.T;t++){r.dt1+=char('0'+pick_depth(e,dt,t,4,double(LIMIT1)));r.dt2+=char('0'+pick_depth(e,dt,t,4,2.0*LIMIT1));r.dt4+=char('0'+pick_depth(e,dt,t,4,4.0*LIMIT1));}
   if(!e.passive){array<int,4> z{{0,0,0,0}};double den=10.0*e.T;{Exact x(e,dt,-1);r.c_never=x.go(0,z,4)/den;}{Exact x(e,dt,double(LIMIT1));r.c1=x.go(0,z,4)/den;r.w1=x.maxwork;}{Exact x(e,dt,2.0*LIMIT1);r.c2=x.go(0,z,4)/den;r.w2=x.maxwork;}{Exact x(e,dt,INF);r.cu=x.go(0,z,4)/den;}{Exact x(e,dt,4.0*LIMIT1);r.c4=x.go(0,z,4)/den;r.w4=x.maxwork;}if(r.e.ref_opt<0)r.e.ref_opt=r.cu;if(r.e.ref_never<0)r.e.ref_never=r.c_never;
    r.ok_opt=fabs(r.cu-e.ref_opt)<1e-9;r.ok_never=fabs(r.c_never-e.ref_never)<1e-9;}
   else{uint64_t base=20261207001ULL+7000000ULL+10ULL*uint64_t(k);McOut a=mc_run(e,dt,double(LIMIT1),1000000,base+1,false);r.c1=a.sum/a.n;r.se1=sqrt((a.sum2/a.n-r.c1*r.c1)/a.n);r.w1=a.maxwork;McOut b=mc_run(e,dt,2.0*LIMIT1,1000000,base+2,false);r.c2=b.sum/b.n;r.se2=sqrt((b.sum2/b.n-r.c2*r.c2)/b.n);r.w2=b.maxwork;McOut c4=mc_run(e,dt,4.0*LIMIT1,1000000,base+4,false);r.c4=c4.sum/c4.n;r.se4=sqrt((c4.sum2/c4.n-r.c4*r.c4)/c4.n);r.w4=c4.maxwork;r.cu=-1;r.c_never=-1;}}});
 for(auto& t:th)t.join();
 const double Z=1.959963984540054;ostringstream js;js<<setprecision(12);long n=0,npass=0,bad=0,above1=0,above2=0,above02=0;double max1=-1,max2=-1;size_t arg1=0,arg2=0;
 js<<"{\n \"falsifier_knobs\":{\"X_TICK\":"<<X_TICK<<",\"X_CLEAR\":"<<X_CLEAR<<",\"X_DEDUP\":"<<X_DEDUP<<",\"X_DISTINCT\":"<<X_DISTINCT<<",\"X_CUR2\":"<<X_CUR2<<",\"X_NODE\":"<<X_NODE<<",\"X_SCALE\":"<<X_SCALE<<",\"X_CUM\":"<<(X_CUM?1:0)<<"},\n \"mode\":\"list\",\n \"post_hoc_tie_break_control\":"<<(G_TIE?"true":"false")<<",\n \"planning_limit_at_multiplier_1\":"<<LIMIT1<<",\n \"environments\":[\n";
 for(size_t k=0;k<rows.size();k++){const ListRow& r=rows[k];const Env& e=r.e;double h1=r.c1-e.ref_opt+(e.passive?Z*r.se1:0),h2=r.c2-e.ref_opt+(e.passive?Z*r.se2:0);n++;if(e.passive)npass++;bool ok=r.ok_opt&&r.ok_never;if(!ok)bad++;if(h1>0.05)above1++;if(h2>0.05)above2++;if(h1>0.02)above02++;if(h1>max1){max1=h1;arg1=k;}if(h2>max2){max2=h2;arg2=k;}
  js<<"  {\"row\":"<<k<<",\"scan\":\""<<r.scan<<"\",\"T\":"<<e.T<<",\"price\":"<<e.price<<",\"rel\":"<<e.rel<<",\"erase\":"<<e.erase<<",\"passive\":"<<(e.passive?1:0)<<",\"schedule\":\""<<r.schedule<<"\",\"optimum\":"<<e.ref_opt<<",\"best_simple_rule\":"<<r.best_rule<<",\"simple_rule_headroom\":"<<r.headroom<<",\"depth_first_tick_x1\":"<<r.d1<<",\"depth_first_tick_x2\":"<<r.d2<<",\"cost_x1\":"<<r.c1<<",\"cost_x2\":"<<r.c2<<",\"se_x1\":"<<r.se1<<",\"se_x2\":"<<r.se2<<",\"H_x1\":"<<h1<<",\"H_x2\":"<<h2<<",\"largest_work_x1\":"<<r.w1<<",\"largest_work_x2\":"<<r.w2<<",\"cost_unlimited\":"<<r.cu<<",\"cost_never\":"<<r.c_never<<",\"cost_x4\":"<<r.c4<<",\"se_x4\":"<<r.se4<<",\"H_x4\":"<<(r.c4-e.ref_opt+(e.passive?Z*r.se4:0))<<",\"depth_first_tick_x4\":"<<r.d4<<",\"largest_work_x4\":"<<r.w4<<",\"depth_by_tick_x1\":\""<<r.dt1<<"\",\"depth_by_tick_x2\":\""<<r.dt2<<"\",\"depth_by_tick_x4\":\""<<r.dt4<<"\""<<",\"work_tick0_by_depth\":["<<r.wt0[0]<<","<<r.wt0[1]<<","<<r.wt0[2]<<","<<r.wt0[3]<<","<<r.wt0[4]<<"]"<<",\"checks_pass\":"<<(ok?"true":"false")<<"}"<<(k+1<rows.size()?",":"")<<"\n";}
 js<<" ],\n \"summary\":{\"environments\":"<<n<<",\"with_passive_stream\":"<<npass<<",\"check_failures\":"<<bad<<",\"H_x1_above_0.05\":"<<above1<<",\"H_x1_above_0.02\":"<<above02<<",\"H_x2_above_0.05\":"<<above2<<",\"largest_H_x1\":"<<max1<<",\"largest_H_x1_row\":"<<arg1<<",\"largest_H_x2\":"<<max2<<",\"largest_H_x2_row\":"<<arg2<<"}\n}\n";
 ofstream f(outp);f<<js.str();f.close();
 cout<<setprecision(12)<<"environments "<<n<<" passive "<<npass<<" check_failures "<<bad<<" H_x1>0.05 "<<above1<<" H_x1>0.02 "<<above02<<" H_x2>0.05 "<<above2<<" largest_H_x1 "<<max1<<" (row "<<arg1<<") largest_H_x2 "<<max2<<" (row "<<arg2<<")\n";return bad?1:0;}

int main(int argc,char** argv){
 {auto gl=[](const char* k,long& v){const char* s=getenv(k);if(s)v=atol(s);};gl("X_TICK",X_TICK);gl("X_CLEAR",X_CLEAR);gl("X_DEDUP",X_DEDUP);gl("X_DISTINCT",X_DISTINCT);gl("X_CUR2",X_CUR2);gl("X_NODE",X_NODE);const char* s=getenv("X_SCALE");if(s)X_SCALE=atof(s);s=getenv("X_CUM");if(s)X_CUM=atoi(s)!=0;}
 // Amendment 3: a mode name ending in _tiebreak selects the post hoc tie-break control.
 string m0=argc>=2?string(argv[1]):string();const string suf="_tiebreak";static string stripped;if(m0.size()>suf.size()&&m0.compare(m0.size()-suf.size(),suf.size(),suf)==0){G_TIE=true;stripped=m0.substr(0,m0.size()-suf.size());argv[1]=&stripped[0];}
 if(argc>=2&&string(argv[1])=="list"){if(argc!=5){cerr<<"usage: n1_capped list NEW_OUTPUT_FILE THREADS SHORTLIST_TSV\n";return 2;}int th=atoi(argv[3]);ck(th>=1&&th<=64,"threads");{ifstream probe(argv[2]);ck(!probe.good(),"output already exists");}return run_list(argv[4],argv[2],th);}
 if(argc<3||argc>4){cerr<<"usage: n1_capped calibrate|declared NEW_OUTPUT_FILE [THREADS]\n";return 2;}
 string mode=argv[1],outp=argv[2];int threads=argc==4?atoi(argv[3]):8;ck(threads>=1&&threads<=64,"threads");
 {ifstream probe(outp);ck(!probe.good(),"output already exists");}
 const Target P_ac{0b0101,false},P_bd{0b1010,false},P_abc{0b0111,false},P_all{0b1111,false},C_bd{0b1010,true},C_ac{0b0101,true},C_ad{0b1001,true},P_bcd{0b1110,false};
 const array<double,4> corr{{.56,.04,.04,.36}},unif{{.25,.25,.25,.25}};
 vector<Env> envs;long episodes;
 auto add=[&](string name,int T,vector<Target> fs,double price,double rel,array<double,4> prior,bool passive,double ro,double rce,double rnv){Env e;e.name=name;e.T=T;e.fs=fs;e.price=price;e.rel=rel;e.prior=prior;e.passive=passive;e.ref_opt=ro;e.ref_ce=rce;e.ref_never=rnv;envs.push_back(e);};
 if(mode=="calibrate"){episodes=2000000;
  add("L_persistent_4|price2|rel85|nopassive|uniform",8,rep({P_ac,C_bd,P_abc},8),2,.85,unif,false,0.355838703125,-1,0.40625);
  add("L_persistent_4|price2|rel85|nopassive|corr",8,rep({P_ac,C_bd,P_abc},8),2,.85,corr,false,0.254779277373,-1,0.344);
  add("mixed_4|price1|rel95|nopassive|corr",8,rep({P_all,C_ac,P_bd,C_bd},8),1,.95,corr,false,0.118205008134,-1,0.2368);
  add("L_persistent_4|price2|rel85|passive|corr",8,rep({P_ac,C_bd,P_abc},8),2,.85,corr,true,0.246874969685,0.246927457605,0.324917981916);
  add("mixed_4|price2|rel85|passive|uniform",8,rep({P_all,C_ac,P_bd,C_bd},8),2,.85,unif,true,0.339745925558,0.339763229535,0.372507727171);
 }else if(mode=="declared"){episodes=4000000;
  add("A",8,rep({C_ad,P_bcd},8),1,.95,unif,false,0.197276052148,-1,0.375);
  add("B",8,rep({C_ad,P_bcd},8),2,.95,unif,false,0.241004958398,-1,0.375);
  add("C",4,{P_ac,P_bd,P_abc,P_all},2,.95,unif,true,0.425101019719,0.425104732212,0.499863993033);
  add("D",4,{P_ac,P_bd,P_abc,P_all},2,.95,unif,false,0.431576242891,-1,0.5);
 }else{cerr<<"unknown mode\n";return 2;}
 ostringstream js;js<<setprecision(12);js<<"{\n \"mode\":\""<<mode<<"\",\n \"post_hoc_tie_break_control\":"<<(G_TIE?"true":"false")<<",\n \"planning_limit_at_multiplier_1\":"<<LIMIT1<<",\n \"memory_allowance_bytes\":32768,\n \"monte_carlo_episodes\":"<<episodes<<",\n \"base_seed\":20261207001,\n \"environments\":[\n";
 bool allok=true;
 for(size_t ei=0;ei<envs.size();ei++){const Env& e=envs[ei];DepthTable dt=depth_table(e);
  js<<"  {\"name\":\""<<e.name<<"\",\"T\":"<<e.T<<",\"price\":"<<e.price<<",\"reliability\":"<<e.rel<<",\"passive\":"<<(e.passive?"true":"false")<<",\"reference_optimum\":"<<e.ref_opt<<",\n   \"work_by_tick_and_depth\":[";
  for(int t=0;t<e.T;t++){js<<(t?",":"")<<"[";for(int d=0;d<=4;d++)js<<(d?",":"")<<dt.W[size_t(t)][size_t(d)];js<<"]";}
  js<<"],\n   \"bytes_by_tick_and_depth\":[";for(int t=0;t<e.T;t++){js<<(t?",":"")<<"[";for(int d=0;d<=4;d++)js<<(d?",":"")<<dt.B[size_t(t)][size_t(d)];js<<"]";}js<<"],\n   \"allowances\":[\n";
  const char* names[6]={"never","x1","x2","x4","unlimited","unlimited_wait_on_ties_reference"};double limits[6]={-1,double(LIMIT1),2.0*LIMIT1,4.0*LIMIT1,INF,INF};
  int rows=e.passive?6:5;
  for(int a=0;a<rows;a++){double lim=limits[a];js<<"    {\"allowance\":\""<<names[a]<<"\",\"depth_by_tick\":[";for(int t=0;t<e.T;t++)js<<(t?",":"")<<pick_depth(e,dt,t,4,lim);js<<"]";
   if(!e.passive){Exact x(e,dt,lim);array<int,4> z{{0,0,0,0}};double v=x.go(0,z,4)/(10.0*e.T);js<<",\"exact_cost\":"<<v<<",\"minus_optimum\":"<<v-e.ref_opt<<",\"largest_work\":"<<x.maxwork<<",\"largest_bytes\":"<<x.maxbytes;
    if(a==4){bool ok=fabs(v-e.ref_opt)<1e-9;js<<",\"matches_reference_optimum\":"<<(ok?"true":"false");allok=allok&&ok;}
    if(a==0){bool ok=fabs(v-e.ref_never)<1e-9;js<<",\"matches_reference_never\":"<<(ok?"true":"false");allok=allok&&ok;}
    cout<<e.name<<" "<<names[a]<<" exact "<<setprecision(12)<<v<<" minus optimum "<<v-e.ref_opt<<" largest work "<<x.maxwork<<"\n"<<flush;}
   else{McOut m=mc(e,dt,lim,episodes,20261207001ULL+1000ULL*uint64_t(ei)+100ULL*uint64_t(a),threads,a==5);double mean=m.sum/m.n,se=sqrt((m.sum2/m.n-mean*mean)/m.n);js<<",\"mc_mean\":"<<mean<<",\"mc_se\":"<<se<<",\"minus_optimum\":"<<mean-e.ref_opt<<",\"upper_limit_minus_optimum\":"<<mean+1.959963984540054*se-e.ref_opt<<",\"lower_limit_minus_optimum\":"<<mean-1.959963984540054*se-e.ref_opt<<",\"largest_work\":"<<m.maxwork;
    if(a==4){js<<",\"reference_certainty_equivalent\":"<<e.ref_ce<<",\"z_against_reference\":"<<(mean-e.ref_ce)/se;}
    if(a==5){double zz=(mean-e.ref_ce)/se;bool ok=fabs(zz)<=3;js<<",\"reference_certainty_equivalent\":"<<e.ref_ce<<",\"z_against_reference\":"<<zz<<",\"within_three_se\":"<<(ok?"true":"false");allok=allok&&ok;}
    if(a==0){double zz=(mean-e.ref_never)/se;bool ok=fabs(zz)<=3;js<<",\"reference_never\":"<<e.ref_never<<",\"z_against_reference\":"<<zz<<",\"within_three_se\":"<<(ok?"true":"false");allok=allok&&ok;}
    cout<<e.name<<" "<<names[a]<<" mc "<<setprecision(12)<<mean<<" se "<<se<<" minus optimum "<<mean-e.ref_opt<<" largest work "<<m.maxwork<<"\n"<<flush;}
   js<<"}"<<(a<rows-1?",":"")<<"\n";}
  js<<"   ]}"<<(ei+1<envs.size()?",":"")<<"\n";}
 js<<" ],\n \"all_checks_pass\":"<<(allok?"true":"false")<<"\n}\n";
 ofstream f(outp);f<<js.str();f.close();cout<<"all_checks_pass "<<(allok?"true":"false")<<"\n";return allok?0:1;}
