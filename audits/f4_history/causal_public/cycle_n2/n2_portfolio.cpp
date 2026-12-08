// N2: a small portfolio of standard capped planners at the archived allowance.
// Public development only. See PROTOCOL.md in this directory. No candidate here.
//
// The N1 program is included unchanged. Its planner is P1 (declared) and P2 (tie-break),
// and it is the risk-table engine of the new open-loop feedback planners P3a and P3b
// (block posteriors, target margins and their charges are N1's own code).
//
// Usage: n2_portfolio selftest NEW_OUTPUT_FILE
//        n2_portfolio list NEW_OUTPUT_TSV THREADS LIST_TSV
//        n2_portfolio check1 NEW_OUTPUT_FILE THREADS LIST_TSV   (protocol amendment 1)
#define main n1_main
#include "../cycle_n1/n1_capped.cpp"
#undef main
#include <algorithm>
#include <functional>

// Charges of P3a/P3b beyond N1's, fixed in PROTOCOL.md.
constexpr long W3_START=80,W3_RESET=8,W3_ENTRY=3,W3_LIST=30,W3_CMP=10,W3_LAW=62,W3_NOW=186,W3_FUT=124,W3_PLAN=204,W3_STAKE=62;
static const int ORDER[16]={0,1,2,4,8,3,5,6,9,10,12,7,11,13,14,15};   // bit sets by size, then as a mask
static const long NSTATES[5]={1,9,33,65,81};                          // joint states touching at most m bits
static inline int pc(int m){return __builtin_popcount(unsigned(m));}
static inline int lidx(int dx,int dy){return (dx+1)*3+(dy+1);}
using Belief=array<array<double,4>,2>;

static double bel_mom(const Belief& b,int blk,int sub){const auto& w=b[size_t(blk)];return sub==1?2*(w[1]+w[3])-1:sub==2?2*(w[2]+w[3])-1:w[0]+w[3]-w[1]-w[2];}
// Bayes risk (loss 10 per wrong action) of one target under a belief, computed directly.
static double risk_direct(const Belief& b,const Target& f){double v;
 if(!f.conj){v=1;for(int blk=0;blk<2;blk++){int sub=(f.mask>>(2*blk))&3;if(sub)v*=bel_mom(b,blk,sub);}}
 else if(pc(f.mask)!=2){double pr=1;for(int blk=0;blk<2;blk++){int sub=(f.mask>>(2*blk))&3;if(!sub)continue;pr*=sub==3?(1+bel_mom(b,blk,1)+bel_mom(b,blk,2)+bel_mom(b,blk,3))/4:(1+bel_mom(b,blk,sub))/2;}v=2*pr-1;}
 else{int x=__builtin_ctz(unsigned(f.mask)),y=31-__builtin_clz(unsigned(f.mask));double a1=bel_mom(b,x/2,1<<(x%2)),a2=bel_mom(b,y/2,1<<(y%2)),a3=(x/2==y/2)?bel_mom(b,x/2,3):a1*a2;v=(a1+a2+a3-1)/2;}
 double r=5*(1-fabs(v));return r<0?0:r;}
static double pz_direct(const Env& e,const Belief& b,int q,int z){if(z==0)return e.erase;double m=bel_mom(b,q/2,1<<(q%2));return (1-e.erase)*(1+z*(2*e.rel-1)*m)/2;}
static Belief belief_paid(const Env& e,const array<int,4>& paid){array<int,4> z{{0,0,0,0}};return belief_of(e,z,paid);}

// What a planner does in one tick: first purchase, and the second per outcome of the first (index outcome+1).
struct Decision{int q1=-1;array<int,3> q2{{-1,-1,-1}};long work=0;long bytes=0;int aux=0;};

// Exact expected cost of a per-tick policy without a passive stream. Same recursion as N1's Exact::go,
// with risks and outcome laws taken directly from the belief.
template<class Policy> struct Eval{
 const Env& e;Policy& pol;map<array<int,6>,double> memo;long maxwork=0,maxbytes=0;int aux0=-1;
 Eval(const Env& env,Policy& p):e(env),pol(p){}
 double go(int t,array<int,4> paid,int n){
  if(t==e.T)return 0;array<int,6> key{{t,paid[0],paid[1],paid[2],paid[3],n}};auto it=memo.find(key);if(it!=memo.end())return it->second;
  Belief b0=belief_paid(e,paid);const Target& f=e.fs[size_t(t)];double v;
  if(n==0)v=risk_direct(b0,f)+go(t+1,paid,0);
  else{Decision d=pol.decide(t,paid,n);maxwork=max(maxwork,d.work);maxbytes=max(maxbytes,d.bytes);if(aux0<0)aux0=d.aux;
   if(d.q1<0)v=risk_direct(b0,f)+go(t+1,paid,n);
   else{v=0;for(int z1=-1;z1<=1;z1++){double pr1=pz_direct(e,b0,d.q1,z1);array<int,4> p1=paid;p1[size_t(d.q1)]+=z1;Belief b1=belief_paid(e,p1);int q2=n>=2?d.q2[size_t(z1+1)]:-1;double inner;
     if(q2<0)inner=risk_direct(b1,f)+go(t+1,p1,n-1);
     else{inner=0;for(int z2=-1;z2<=1;z2++){double pr2=pz_direct(e,b1,q2,z2);array<int,4> p2=p1;p2[size_t(q2)]+=z2;Belief b2=belief_paid(e,p2);inner+=pr2*(e.price+risk_direct(b2,f)+go(t+1,p2,n-2));}}
     v+=pr1*(e.price+inner);}}}
  memo[key]=v;return v;}
};

// P1 / P2: the N1 planner (G_TIE selects the tie-break variant), exactly as N1's evaluator uses it.
struct PolN1{
 const Env& e;const DepthTable& dt;double limit;Planner p;
 PolN1(const Env& env,const DepthTable& d,double lim):e(env),dt(d),limit(lim),p(env){}
 Decision decide(int t,const array<int,4>& paid,int n){Decision d;int D=pick_depth(e,dt,t,n,limit);array<int,4> z{{0,0,0,0}};p.solve(belief_paid(e,paid),t,D);d.work=p.work;d.bytes=p.bytes();d.aux=D;d.q1=p.action(z,0);
  if(d.q1>=0&&D>=2)for(int z1=-1;z1<=1;z1++){array<int,4> o=z;o[size_t(d.q1)]+=z1;d.q2[size_t(z1+1)]=p.action(o,1);}return d;}
};

// The targets a P3 solve considers, with the work of building the list.
struct TargetList{vector<Planner::DT> v;long over=0,sum=0;bool hasfut=false;};
static void tl_add(TargetList& L,const Target& f,bool future){
 for(auto& x:L.v){L.over+=W3_CMP;if(x.f.mask==f.mask&&x.f.conj==f.conj){x.call++;if(future)x.cfut++;return;}}
 Planner::DT x;x.f=f;x.call=1;x.cfut=future?1:0;x.charge=Planner::target_charge(f);L.v.push_back(x);L.over+=W3_LIST;}
static void tl_finish(TargetList& L){L.sum=0;L.hasfut=false;for(auto& x:L.v){L.sum+=x.charge;if(x.cfut>0)L.hasfut=true;}}

// P3a (window) and P3b (target pruning): open-loop feedback planner, one solve per tick.
struct P3{
 const Env& e;bool prune;double limit;Planner p;
 array<array<array<double,9>,4>,2> law{};   // law[block][set of its bits][outcome pattern]
 array<double,16> enow{},efut{};            // expected current / later loss after a set of checks, from the root
 array<array<double,4>,9> G{};              // inner sums: [block-0 pattern][set of block-1 bits]
 array<double,4> en1{};array<array<double,4>,2> ef1{};   // second-slot tables (kept for the self-test)
 long entries=0,fixed0[5][2],w1max[5][2],e1max[5][2];int m=0;bool hf=false;vector<array<int,4>> st81;
 P3(const Env& env,bool pr,double lim):e(env),prune(pr),limit(lim),p(env){
  p.Rall.assign(6561,0);p.Rfut.assign(6561,0);p.haveR.assign(6561,0);
  for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++)for(int d=-1;d<=1;d++)st81.push_back({{a,b,c,d}});
  calibrate();}
 static int supp(const array<int,4>& d){return (d[0]!=0)+(d[1]!=0)+(d[2]!=0)+(d[3]!=0);}
 double rnow(const array<int,4>& d)const{size_t k=size_t(key4(d));ck(p.haveR[k],"P3 risk read before evaluation");return p.Rall[k]-p.Rfut[k];}
 double rfut(const array<int,4>& d)const{size_t k=size_t(key4(d));ck(p.haveR[k],"P3 risk read before evaluation");return p.Rfut[k];}
 void put(){entries++;p.work+=W3_ENTRY;}
 // All tables of the first-slot solve. Work does not depend on the belief.
 void tables(const Belief& belief,int t,int n,const TargetList& L){
  p.root=belief;p.tick=t;p.D=0;p.work=W3_START+W3_RESET+L.over;p.nBlock=p.nJoint=p.nNode=0;entries=0;m=min(4,n);hf=L.hasfut;
  for(auto& b:p.bt)for(auto& s:b)s.have=false;for(auto& s:st81)p.haveR[size_t(key4(s))]=0;p.dts=L.v;
  for(int b=0;b<2;b++)for(int dx=-1;dx<=1;dx++)for(int dy=-1;dy<=1;dy++){p.block(b,dx,dy);put();put();put();}
  for(auto& s:st81)if(supp(s)<=m){p.evalR(s);put();put();}
  for(int b=0;b<2;b++)for(int s=0;s<4;s++)for(int dx=-1;dx<=1;dx++)for(int dy=-1;dy<=1;dy++){
   if((dx&&!(s&1))||(dy&&!(s&2)))continue;array<int,4> d{{0,0,0,0}};double pr=1;
   if(s&1){pr*=p.pz(d,2*b,dx);d[size_t(2*b)]=dx;p.work+=W3_LAW;}
   if(s&2){pr*=p.pz(d,2*b+1,dy);p.work+=W3_LAW;}
   law[size_t(b)][size_t(s)][size_t(lidx(dx,dy))]=pr;put();}
  enow.fill(INF);efut.fill(INF);{array<int,4> z{{0,0,0,0}};enow[0]=rnow(z);}
  for(int A=1;A<16;A++){if(pc(A)>min(2,n))continue;double s=0;
   for(auto& d:st81){bool ok=true;for(int q=0;q<4;q++)if(d[size_t(q)]&&!((A>>q)&1))ok=false;if(!ok)continue;
    s+=law[0][size_t(A&3)][size_t(lidx(d[0],d[1]))]*law[1][size_t((A>>2)&3)][size_t(lidx(d[2],d[3]))]*rnow(d);p.work+=W3_NOW;}
   enow[size_t(A)]=s;put();}
  if(hf){
   for(int dx=-1;dx<=1;dx++)for(int dy=-1;dy<=1;dy++)for(int s1=0;s1<4;s1++){size_t l0=size_t(lidx(dx,dy));G[l0][size_t(s1)]=INF;if((dx!=0)+(dy!=0)+pc(s1)>m)continue;double s=0;
    for(int ex=-1;ex<=1;ex++)for(int ey=-1;ey<=1;ey++){if((ex&&!(s1&1))||(ey&&!(s1&2)))continue;array<int,4> d{{dx,dy,ex,ey}};s+=law[1][size_t(s1)][size_t(lidx(ex,ey))]*rfut(d);p.work+=W3_FUT;}
    G[l0][size_t(s1)]=s;put();}
   for(int S=0;S<16;S++){if(pc(S)>m)continue;int s0=S&3,s1=S>>2;double s=0;
    for(int dx=-1;dx<=1;dx++)for(int dy=-1;dy<=1;dy++){if((dx&&!(s0&1))||(dy&&!(s0&2)))continue;s+=law[0][size_t(s0)][size_t(lidx(dx,dy))]*G[size_t(lidx(dx,dy))][size_t(s1)];p.work+=W3_FUT;}
    efut[size_t(S)]=s;put();}}}
 // Best plan from the root with at most maxA bits now and at most n checks in all. Returns the bit to buy or -1.
 int plans_root(int maxA,int n){double bw=INF,bb=INF;int arg=-1;
  for(int ia=0;ia<16;ia++){int A=ORDER[ia];if(pc(A)>min(maxA,n))continue;
   for(int ib=0;ib<16;ib++){int B=ORDER[ib];if(B&A)continue;if(pc(B)>min(2,n-pc(A)))continue;if(B&&!hf)continue;
    double v=e.price*(pc(A)+pc(B))+enow[size_t(A)]+(hf?efut[size_t(A|B)]:0);p.work+=W3_PLAN;
    if(A==0){if(v<bw-1e-12)bw=v;}else if(v<bb-1e-12){bb=v;arg=A;}}}
  return (arg>=0&&bb<bw-1e-12)?__builtin_ctz(unsigned(arg)):-1;}
 // Second purchase of the tick after bit q1 gave outcome z1; n1 attempts are left.
 int second(int q1,int z1,int n1){
  if(n1<=0)return -1;
  if(z1==0)return plans_root(1,n1);
  array<int,4> d1{{0,0,0,0}};d1[size_t(q1)]=z1;int b1=q1/2,r=q1^1,bo=1-b1,u0=2*bo,u1=2*bo+1,cap=min(3,n1);
  double cl[3];for(int zr=-1;zr<=1;zr++){cl[zr+1]=p.pz(d1,r,zr);p.work+=W3_LAW;put();}
  en1.fill(INF);for(int u=0;u<4;u++){if(u==q1)continue;double s=0;
   for(int z=-1;z<=1;z++){array<int,4> d=d1;d[size_t(u)]=z;double pr=(u==r)?cl[z+1]:law[size_t(bo)][size_t(1<<(u%2))][size_t(u%2==0?lidx(z,0):lidx(0,z))];s+=pr*rnow(d);p.work+=W3_NOW;}
   en1[size_t(u)]=s;put();}
  double H[3][4];for(auto& row:ef1)row.fill(INF);
  if(hf){
   for(int so=0;so<4;so++)for(int zr=-1;zr<=1;zr++){H[zr+1][so]=INF;if(pc(so)+(zr!=0)>cap)continue;double s=0;
    for(int ex=-1;ex<=1;ex++)for(int ey=-1;ey<=1;ey++){if((ex&&!(so&1))||(ey&&!(so&2)))continue;array<int,4> d=d1;d[size_t(r)]=zr;d[size_t(u0)]=ex;d[size_t(u1)]=ey;s+=law[size_t(bo)][size_t(so)][size_t(lidx(ex,ey))]*rfut(d);p.work+=W3_FUT;}
    H[zr+1][so]=s;put();}
   for(int sr=0;sr<2;sr++)for(int so=0;so<4;so++){if(sr+pc(so)>cap)continue;double s;
    if(!sr){s=H[1][so];p.work+=W3_FUT;}else{s=0;for(int zr=-1;zr<=1;zr++){s+=cl[zr+1]*H[zr+1][so];p.work+=W3_FUT;}}
    ef1[size_t(sr)][size_t(so)]=s;put();}}
  auto fut=[&](int S)->double{if(!hf)return 0;return ef1[size_t((S>>r)&1)][size_t((S>>(2*bo))&3)];};
  double bw=INF,bb=INF;int arg=-1;
  for(int ib=0;ib<16;ib++){int B=ORDER[ib];if((B>>q1)&1)continue;if(pc(B)>min(2,n1))continue;if(B&&!hf)continue;double v=e.price*pc(B)+rnow(d1)+fut(B);p.work+=W3_PLAN;if(v<bw-1e-12)bw=v;}
  for(int u=0;u<4;u++){if(u==q1)continue;for(int ib=0;ib<16;ib++){int B=ORDER[ib];if(((B>>q1)&1)||((B>>u)&1))continue;if(pc(B)>min(2,n1-1))continue;if(B&&!hf)continue;
    double v=e.price*(1+pc(B))+en1[size_t(u)]+fut(B|(1<<u));p.work+=W3_PLAN;if(v<bb-1e-12){bb=v;arg=u;}}}
  return (arg>=0&&bb<bw-1e-12)?arg:-1;}
 // Work of a tick is fixed0 + list overhead + (joint states) x (per-state charge) + worst second slot.
 long per_state(const TargetList& L)const{return W_WRAP+2*W_TABLE+2*W3_ENTRY+L.sum;}
 long predict(int n,const TargetList& L)const{return fixed0[n][L.hasfut]+L.over+NSTATES[min(4,n)]*per_state(L)+w1max[n][L.hasfut];}
 void calibrate(){array<int,4> z{{0,0,0,0}};Belief b=belief_paid(e,z);
  for(int n=1;n<=4;n++)for(int h=0;h<2;h++){TargetList L;Target f;f.mask=1;f.conj=false;tl_add(L,f,false);if(h)tl_add(L,f,true);tl_finish(L);
   tables(b,0,n,L);plans_root(2,n);fixed0[n][h]=p.work-L.over-NSTATES[min(4,n)]*per_state(L);
   long worst=0,went=0,ent0=entries;for(int q=0;q<4;q++)for(int z1=0;z1<=1;z1++){long before=p.work;entries=ent0;second(q,z1,n-1);worst=max(worst,p.work-before);went=max(went,entries-ent0);}
   w1max[n][h]=worst;e1max[n][h]=went;}}
 bool choose(const Belief& b,int t,int n,TargetList& out,int& aux)const{
  if(!prune){for(int Lw=e.T-t;Lw>=1;Lw--){TargetList L;for(int u=t;u<t+Lw;u++)tl_add(L,e.fs[size_t(u)],u>t);tl_finish(L);if(double(predict(n,L))<=limit){out=L;aux=Lw;return true;}}return false;}
  TargetList F;for(int u=t;u<e.T;u++)tl_add(F,e.fs[size_t(u)],u>t);int D=int(F.v.size());long over=F.over+W3_CMP*(long(D)*(D-1)/2);vector<double> stake(static_cast<size_t>(D));
  for(int i=0;i<D;i++){stake[size_t(i)]=F.v[size_t(i)].call*risk_direct(b,F.v[size_t(i)].f);over+=F.v[size_t(i)].charge+W3_STAKE;}
  vector<int> ord;for(int i=1;i<D;i++)ord.push_back(i);stable_sort(ord.begin(),ord.end(),[&](int a,int c){return stake[size_t(a)]>stake[size_t(c)];});
  TargetList L;L.v.push_back(F.v[0]);L.over=over;tl_finish(L);if(double(predict(n,L))>limit)return false;
  for(int i:ord){TargetList L2=L;L2.v.push_back(F.v[size_t(i)]);tl_finish(L2);if(double(predict(n,L2))<=limit)L=L2;else break;}
  out=L;aux=int(L.v.size());return true;}
 Decision decide(int t,const array<int,4>& paid,int n){Decision d;Belief b=belief_paid(e,paid);TargetList L;if(!choose(b,t,n,L,d.aux)){d.aux=0;return d;}
  long pred=predict(n,L);ck(double(pred)<=limit,"P3 chosen list does not fit");
  tables(b,t,n,L);d.q1=plans_root(2,n);ck(p.work==pred-w1max[n][L.hasfut],"P3 metered work differs from its prediction");
  d.work=pred;d.bytes=8*(entries+e1max[n][L.hasfut]);
  if(d.q1>=0&&n>=2){long ent0=entries;for(int z1=-1;z1<=1;z1++){long before=p.work;entries=ent0;d.q2[size_t(z1+1)]=second(d.q1,z1,n-1);ck(p.work-before<=w1max[n][L.hasfut],"P3 second-slot work above its bound");ck(entries-ent0<=e1max[n][L.hasfut],"P3 second-slot entries above their bound");}entries=ent0;}
  return d;}
};

// ---- self-test (protocol check 4): expectation tables against direct enumeration, calibration environments only ----
static double directE(const Env& e,array<int,4> paid,int S,const function<double(const Belief&)>& R){
 int q=-1;for(int i=0;i<4;i++)if((S>>i)&1){q=i;break;}Belief b=belief_paid(e,paid);if(q<0)return R(b);
 double s=0;for(int z=-1;z<=1;z++){array<int,4> p2=paid;p2[size_t(q)]+=z;s+=pz_direct(e,b,q,z)*directE(e,p2,S&~(1<<q),R);}return s;}

static vector<Env> calibration_envs(){
 const Target P_ac{0b0101,false},P_bd{0b1010,false},P_abc{0b0111,false},P_all{0b1111,false},C_bd{0b1010,true},C_ac{0b0101,true};
 const array<double,4> corr{{.56,.04,.04,.36}},unif{{.25,.25,.25,.25}};vector<Env> v;
 auto add=[&](string name,vector<Target> fs,double price,double rel,array<double,4> prior,double ro){Env e;e.name=name;e.T=8;e.fs=fs;e.price=price;e.rel=rel;e.prior=prior;e.passive=false;e.ref_opt=ro;v.push_back(e);};
 add("L_persistent_4|price2|rel85|nopassive|uniform",rep({P_ac,C_bd,P_abc},8),2,.85,unif,0.355838703125);
 add("L_persistent_4|price2|rel85|nopassive|corr",rep({P_ac,C_bd,P_abc},8),2,.85,corr,0.254779277373);
 add("mixed_4|price1|rel95|nopassive|corr",rep({P_all,C_ac,P_bd,C_bd},8),1,.95,corr,0.118205008134);
 return v;}

static int selftest(const string& outp){
 ostringstream js;js<<setprecision(15);js<<"{\n \"mode\":\"selftest\",\n \"environments\":[\n";bool allok=true;vector<Env> envs=calibration_envs();
 for(size_t ei=0;ei<envs.size();ei++){const Env& e=envs[ei];double worst_now=0,worst_fut=0,worst_now1=0,worst_fut1=0;long compared=0;
  P3 x(e,false,INF);
  for(int t:{0,3,6,7})for(int n=1;n<=4;n++)for(auto& paid:x.st81){if(P3::supp(paid)>2)continue;
   TargetList L;for(int u=t;u<e.T;u++)tl_add(L,e.fs[size_t(u)],u>t);tl_finish(L);Belief b=belief_paid(e,paid);x.tables(b,t,n,L);
   function<double(const Belief&)> Rn=[&](const Belief& bb){return risk_direct(bb,e.fs[size_t(t)]);};
   function<double(const Belief&)> Rf=[&](const Belief& bb){double s=0;for(int u=t+1;u<e.T;u++)s+=risk_direct(bb,e.fs[size_t(u)]);return s;};
   for(int A=0;A<16;A++){if(pc(A)<=min(2,n)){worst_now=max(worst_now,fabs(x.enow[size_t(A)]-directE(e,paid,A,Rn)));compared++;}
    if(x.hf&&pc(A)<=x.m){worst_fut=max(worst_fut,fabs(x.efut[size_t(A)]-directE(e,paid,A,Rf)));compared++;}}
   if(n>=2)for(int q1=0;q1<4;q1++)for(int z1:{-1,1}){x.second(q1,z1,n-1);array<int,4> p1=paid;p1[size_t(q1)]+=z1;int r=q1^1,bo=1-q1/2,cap=min(3,n-1);
    for(int u=0;u<4;u++){if(u==q1)continue;worst_now1=max(worst_now1,fabs(x.en1[size_t(u)]-directE(e,p1,1<<u,Rn)));compared++;}
    if(x.hf)for(int sr=0;sr<2;sr++)for(int so=0;so<4;so++){if(sr+pc(so)>cap)continue;int S=(sr<<r)|(so<<(2*bo));worst_fut1=max(worst_fut1,fabs(x.ef1[size_t(sr)][size_t(so)]-directE(e,p1,S,Rf)));compared++;}}}
  bool ok=worst_now<1e-12&&worst_fut<1e-12&&worst_now1<1e-12&&worst_fut1<1e-12;allok=allok&&ok;
  DepthTable dt=depth_table(e);array<int,4> z{{0,0,0,0}};double den=10.0*e.T;PolN1 po(e,dt,INF);Eval<PolN1> eo(e,po);double opt=eo.go(0,z,4)/den;bool okopt=fabs(opt-e.ref_opt)<1e-9;allok=allok&&okopt;
  js<<"  {\"name\":\""<<e.name<<"\",\"tables_compared\":"<<compared<<",\"largest_difference_current\":"<<worst_now<<",\"largest_difference_later\":"<<worst_fut<<",\"largest_difference_current_second_slot\":"<<worst_now1<<",\"largest_difference_later_second_slot\":"<<worst_fut1<<",\"tables_agree\":"<<(ok?"true":"false")<<",\"optimum\":"<<opt<<",\"optimum_matches_reference\":"<<(okopt?"true":"false")<<",\n   \"planners\":[";
  cout<<e.name<<" tables compared "<<compared<<" largest differences "<<worst_now<<" "<<worst_fut<<" "<<worst_now1<<" "<<worst_fut1<<" optimum "<<setprecision(12)<<opt<<"\n";
  bool first=true;for(int pr=0;pr<2;pr++)for(double lim:{INF,double(LIMIT1)}){P3 y(e,pr!=0,lim);Eval<P3> ev(e,y);double c=ev.go(0,z,4)/den;bool okc=c>=opt-1e-9;allok=allok&&okc;
   js<<(first?"":",")<<"{\"planner\":\""<<(pr?"P3b":"P3a")<<"\",\"limit\":"<<(std::isinf(lim)?-1.0:lim)<<",\"cost\":"<<c<<",\"minus_optimum\":"<<c-opt<<",\"largest_work\":"<<ev.maxwork<<",\"largest_bytes\":"<<ev.maxbytes<<",\"window_or_targets_first_tick\":"<<ev.aux0<<"}";first=false;
   cout<<"  "<<(pr?"P3b":"P3a")<<" limit "<<lim<<" cost "<<c<<" minus optimum "<<c-opt<<" largest work "<<ev.maxwork<<" bytes "<<ev.maxbytes<<" first-tick window or targets "<<ev.aux0<<"\n";}
  js<<"]}"<<(ei+1<envs.size()?",":"")<<"\n";}
 js<<" ],\n \"all_checks_pass\":"<<(allok?"true":"false")<<"\n}\n";ofstream f(outp);f<<js.str();f.close();cout<<"all_checks_pass "<<(allok?"true":"false")<<"\n";return allok?0:1;}

// ---- declared runs: every environment of a list file ----
struct Row{string scan;Env e;int nd=0;double opt=0;double c[3][4];long w[4]={0,0,0,0};int aux[4]={0,0,0,0};long bytes3=0;};
static const double LIMITS[3]={double(LIMIT1),double(LIMIT1)/1.25,double(LIMIT1)/1.5};

static int run_list2(const string& listp,const string& outp,int threads){
 ifstream in(listp);ck(in.good(),"cannot read list");string line;getline(in,line);vector<Row> rows;
 while(getline(in,line)){if(line.empty())continue;vector<string> c;{string x;istringstream ss(line);while(getline(ss,x,'\t'))c.push_back(x);}ck(c.size()==16,"list columns");
  if(stoi(c[6])!=0)continue;   // environments with a passive stream are not rerun (protocol)
  Row r;r.scan=c[0];r.e.T=stoi(c[1]);ck(stoi(c[2])==4,"four attempts only");r.e.price=stod(c[3]);r.e.rel=stod(c[4]);r.e.erase=stod(c[5]);r.e.passive=false;for(int j=0;j<4;j++)r.e.prior[size_t(j)]=stod(c[size_t(7+j)]);
  vector<Target> cyc;{string x;istringstream ss(c[11]);while(getline(ss,x,',')){size_t k=x.find(':');ck(k!=string::npos,"schedule item");Target f;f.mask=stoi(x.substr(0,k));f.conj=stoi(x.substr(k+1))!=0;ck(f.mask>0&&f.mask<16,"mask");cyc.push_back(f);}}
  ck(!cyc.empty()&&r.e.T>=1&&r.e.T<=16,"schedule or horizon");for(int t=0;t<r.e.T;t++)r.e.fs.push_back(cyc[size_t(t)%cyc.size()]);r.e.name=c[0];
  {TargetList L;for(auto& f:r.e.fs)tl_add(L,f,false);r.nd=int(L.v.size());}
  for(auto& a:r.c)for(double& x:a)x=-1;rows.push_back(r);}
 auto phase=[&](bool tie){G_TIE=tie;atomic<size_t> next{0};vector<thread> th;
  for(int i=0;i<threads;i++)th.emplace_back([&]{for(;;){size_t k=next++;if(k>=rows.size())return;Row& r=rows[k];const Env& e=r.e;DepthTable dt=depth_table(e);array<int,4> z{{0,0,0,0}};double den=10.0*e.T;
    if(!tie){{PolN1 po(e,dt,INF);Eval<PolN1> ev(e,po);r.opt=ev.go(0,z,4)/den;}
     for(int li=0;li<3;li++){{PolN1 po(e,dt,LIMITS[li]);Eval<PolN1> ev(e,po);r.c[li][0]=ev.go(0,z,4)/den;if(!li){r.w[0]=ev.maxwork;r.aux[0]=ev.aux0;}}
      for(int pr=0;pr<2;pr++){P3 y(e,pr!=0,LIMITS[li]);Eval<P3> ev(e,y);r.c[li][2+pr]=ev.go(0,z,4)/den;if(!li){r.w[2+pr]=ev.maxwork;r.aux[2+pr]=ev.aux0;r.bytes3=max(r.bytes3,ev.maxbytes);}}}}
    else for(int li=0;li<3;li++){PolN1 po(e,dt,LIMITS[li]);Eval<PolN1> ev(e,po);r.c[li][1]=ev.go(0,z,4)/den;if(!li){r.w[1]=ev.maxwork;r.aux[1]=ev.aux0;}}}});
  for(auto& t:th)t.join();};
 phase(false);phase(true);G_TIE=false;
 ostringstream os;os<<setprecision(12);os<<"row\tscan\tT\tdistinct_targets\toptimum";const char* pn[4]={"P1","P2","P3a","P3b"};const char* ln[3]={"x1","p125","p150"};
 for(int li=0;li<3;li++)for(int k=0;k<4;k++)os<<"\tcost_"<<pn[k]<<"_"<<ln[li];for(int k=0;k<4;k++)os<<"\twork_"<<pn[k]<<"_x1";os<<"\tdepth_P1_first\tdepth_P2_first\twindow_P3a_first\ttargets_P3b_first\tbytes_P3\n";
 long below=0,above[3]={0,0,0};double worst[3]={-1,-1,-1};size_t arg[3]={0,0,0};long over=0;
 for(size_t k=0;k<rows.size();k++){const Row& r=rows[k];os<<k<<"\t"<<r.scan<<"\t"<<r.e.T<<"\t"<<r.nd<<"\t"<<r.opt;
  for(int li=0;li<3;li++){double hm=INF;for(int j=0;j<4;j++){os<<"\t"<<r.c[li][j];if(r.c[li][j]<r.opt-1e-9)below++;hm=min(hm,r.c[li][j]-r.opt);}if(hm>0.05)above[li]++;if(hm>worst[li]){worst[li]=hm;arg[li]=k;}}
  for(int j=0;j<4;j++){os<<"\t"<<r.w[j];if(r.w[j]>LIMIT1)over++;}for(int j=0;j<4;j++)os<<"\t"<<r.aux[j];os<<"\t"<<r.bytes3<<"\n";}
 ofstream f(outp);f<<os.str();f.close();
 cout<<setprecision(12)<<"environments "<<rows.size()<<" cost_below_optimum "<<below<<" work_over_limit "<<over<<" H_min>0.05 at x1 "<<above[0]<<" at +25% "<<above[1]<<" at +50% "<<above[2]<<" largest_H_min x1 "<<worst[0]<<" (row "<<arg[0]<<") +25% "<<worst[1]<<" (row "<<arg[1]<<") +50% "<<worst[2]<<" (row "<<arg[2]<<")\n";
 return (below||over)?1:0;}

// Protocol amendment 1: check 1 at full precision. N1's own evaluator (Exact::go, included unchanged) against the
// evaluator used here, in one process, for the optimum, P1 and P2 at the archived limit, on every row of a list.
static int run_check1(const string& listp,const string& outp,int threads){
 ifstream in(listp);ck(in.good(),"cannot read list");string line;getline(in,line);vector<Env> envs;
 while(getline(in,line)){if(line.empty())continue;vector<string> c;{string x;istringstream ss(line);while(getline(ss,x,'\t'))c.push_back(x);}ck(c.size()==16,"list columns");if(stoi(c[6])!=0)continue;
  Env e;e.T=stoi(c[1]);e.price=stod(c[3]);e.rel=stod(c[4]);e.erase=stod(c[5]);e.passive=false;for(int j=0;j<4;j++)e.prior[size_t(j)]=stod(c[size_t(7+j)]);
  vector<Target> cyc;{string x;istringstream ss(c[11]);while(getline(ss,x,',')){size_t k=x.find(':');ck(k!=string::npos,"schedule item");Target f;f.mask=stoi(x.substr(0,k));f.conj=stoi(x.substr(k+1))!=0;cyc.push_back(f);}}
  ck(!cyc.empty()&&e.T>=1&&e.T<=16,"schedule or horizon");for(int t=0;t<e.T;t++)e.fs.push_back(cyc[size_t(t)%cyc.size()]);e.name=c[0];envs.push_back(e);}
 vector<array<double,3>> diff(envs.size(),array<double,3>{{0,0,0}});
 auto phase=[&](bool tie){G_TIE=tie;atomic<size_t> next{0};vector<thread> th;
  for(int i=0;i<threads;i++)th.emplace_back([&]{for(;;){size_t k=next++;if(k>=envs.size())return;const Env& e=envs[k];DepthTable dt=depth_table(e);array<int,4> z{{0,0,0,0}};
    auto one=[&](double lim){Exact x(e,dt,lim);double a=x.go(0,z,4);PolN1 po(e,dt,lim);Eval<PolN1> ev(e,po);double b=ev.go(0,z,4);return fabs(a-b)/(10.0*e.T);};
    if(!tie){diff[k][0]=one(INF);diff[k][1]=one(double(LIMIT1));}else diff[k][2]=one(double(LIMIT1));}});
  for(auto& t:th)t.join();};
 phase(false);phase(true);G_TIE=false;double m[3]={0,0,0};for(auto& d:diff)for(int j=0;j<3;j++)m[j]=max(m[j],d[size_t(j)]);bool ok=m[0]<1e-13&&m[1]<1e-13&&m[2]<1e-13;
 ostringstream js;js<<setprecision(6);js<<"{\n \"mode\":\"check1\",\n \"environments\":"<<envs.size()<<",\n \"largest_difference_optimum\":"<<m[0]<<",\n \"largest_difference_P1_at_limit\":"<<m[1]<<",\n \"largest_difference_P2_at_limit\":"<<m[2]<<",\n \"tolerance\":1e-13,\n \"pass\":"<<(ok?"true":"false")<<"\n}\n";
 ofstream f(outp);f<<js.str();f.close();cout<<"check1 environments "<<envs.size()<<" largest differences optimum "<<m[0]<<" P1 "<<m[1]<<" P2 "<<m[2]<<" pass "<<(ok?"true":"false")<<"\n";return ok?0:1;}

int main(int argc,char** argv){
 if(argc==5&&string(argv[1])=="check1"){int th=atoi(argv[3]);ck(th>=1&&th<=64,"threads");{ifstream probe(argv[2]);ck(!probe.good(),"output already exists");}return run_check1(argv[4],argv[2],th);}
 if(argc==3&&string(argv[1])=="selftest"){{ifstream probe(argv[2]);ck(!probe.good(),"output already exists");}return selftest(argv[2]);}
 if(argc==5&&string(argv[1])=="list"){int th=atoi(argv[3]);ck(th>=1&&th<=64,"threads");{ifstream probe(argv[2]);ck(!probe.good(),"output already exists");}return run_list2(argv[4],argv[2],th);}
 cerr<<"usage: n2_portfolio selftest NEW_OUTPUT_FILE\n       n2_portfolio list NEW_OUTPUT_TSV THREADS LIST_TSV\n       n2_portfolio check1 NEW_OUTPUT_FILE THREADS LIST_TSV\n";return 2;}
