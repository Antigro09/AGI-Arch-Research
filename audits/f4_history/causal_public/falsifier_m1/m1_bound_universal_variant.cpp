// M1: exact relaxed episode-cost bound for stationary schedules of the L/M
// fixture, and the archived control's expected cost under the same law.
// The archived planner is included unmodified; its main() is renamed.
#define main archived_main
#include "planner_scaled.hpp"
#undef main
#include <atomic>
#include <functional>
#include <sstream>
#include <thread>
#include <unordered_map>
#include <vector>

// ---------------------------------------------------------------------------
// The law, split verbatim from archived generate(): schedule part, then the
// world / packet / paid-outcome part. selfcheck() proves the split regenerates
// every saved tape from the original seeds.
static Tape schedule_part(int f,Gen& r){Tape a;a.h=f==2?.2:0;for(int t=0;t<T;t++){if(f==0&&t>=3){a.fs[t]=a.fs[t%3];continue;}Target x;bool dup;do{x=r.target(f==0?r.chance(.5):t>=4);dup=false;for(int i=0;i<t;i++)if(a.fs[i].mask==x.mask&&a.fs[i].conj==x.conj)dup=true;}while(dup);a.fs[t]=x;}return a;}
static void law_part(Tape& a,Gen& r){int w=0;for(int b=0;b<B;b++)w|=r.block()<<(2*b);for(int t=0;t<T;t++){if(t)for(int b=0;b<B;b++)if(r.chance(a.h)){int v=r.block();int nw=(w&~(3<<(2*b)))|(v<<(2*b));a.changes+=nw!=w;w=nw;}a.worlds[t]=w;if(r.chance(.75)){Packet p;p.stamp=p.gid=t;p.q=r.n(Q);int root=signbit(w,p.q)*(r.chance(.25)?-1:1);p.n=2;for(int j=0;j<2;j++){p.id[j]=j;p.z[j]=root*(r.chance(.15)?-1:1);}if(r.chance(.25)){p.id[p.n]=0;p.z[p.n++]=p.z[0];}if(r.chance(.12)){p.id[p.n]=0;p.z[p.n++]=-p.z[0];}int arrival=t+(r.chance(.30)?1+r.n(2):0);bool du=r.chance(.35),co=r.chance(.25);append(a,arrival,p);if(du)append(a,arrival+1,p);if(co){for(int j=0;j<p.n;j++)if(p.id[j]==0)p.z[j]*=-1;append(a,arrival+1,p);}}}for(int t=0;t<T;t++)for(int i=0;i<2;i++)for(int q=0;q<Q;q++)a.z[t][i][q]=r.chance(ERASE)?0:signbit(a.worlds[t],q)*(r.chance(.15)?-1:1);}
static uint64_t original_seed(int f,int index){return 91000000+10000*f+index;}
static uint64_t fresh_seed(int f,int index,long k){return 4000000000000ULL+10000000ULL*uint64_t(64*f+index)+uint64_t(k);}
static bool same_tape(const Tape& a,const Tape& b){
 if(a.h!=b.h||a.changes!=b.changes)return false;
 for(int t=0;t<T;t++){if(a.fs[t].mask!=b.fs[t].mask||a.fs[t].conj!=b.fs[t].conj||a.worlds[t]!=b.worlds[t]||a.in[t].n!=b.in[t].n)return false;
  for(int k=0;k<a.in[t].n;k++){const Packet&p=a.in[t].packets[k],&q=b.in[t].packets[k];if(p.stamp!=q.stamp||p.gid!=q.gid||p.q!=q.q||p.n!=q.n)return false;for(int j=0;j<p.n;j++)if(p.id[j]!=q.id[j]||p.z[j]!=q.z[j])return false;}
  for(int i=0;i<2;i++)for(int q=0;q<Q;q++)if(a.z[t][i][q]!=b.z[t][i][q])return false;}
 return true;}
static Tape fresh_tape(const Tape& sched,uint64_t seed){Tape a=sched;Gen r(seed);law_part(a,r);return a;}

// ---------------------------------------------------------------------------
template<class F> static void pfor(long n,int nth,F f){vector<thread> th;atomic<long> next(0);const long chunk=max(1L,min(4096L,n/(8L*nth)+1));for(int k=0;k<nth;k++)th.emplace_back([&]{for(;;){long i=next.fetch_add(chunk);if(i>=n)break;long e=min(n,i+chunk);for(long x=i;x<e;x++)f(x);}});for(auto& t:th)t.join();}

// Integer vectors with L1 norm <= rad, sorted by norm so that every radius is a prefix.
struct Ball{int dim=0,rad=0,N=0;vector<array<signed char,8>> v;vector<int> norm,cnt,nbr;
 void build(int d,int r){dim=d;rad=r;vector<pair<int,array<signed char,8>>> all;array<signed char,8> cur{};
  function<void(int,int)> rec=[&](int i,int left){if(i==d){all.push_back({r-left,cur});return;}for(int x=-left;x<=left;x++){cur[i]=(signed char)x;rec(i+1,left-abs(x));}cur[i]=0;};
  rec(0,r);stable_sort(all.begin(),all.end(),[](const auto& a,const auto& b){return a.first<b.first;});N=(int)all.size();v.resize(N);norm.resize(N);cnt.assign(r+1,0);
  unordered_map<uint64_t,int> idx;idx.reserve(size_t(N)*2);
  auto key=[&](const array<signed char,8>& x){uint64_t k=0;for(int i=0;i<d;i++)k=k*32+uint64_t(x[i]+12);return k;};
  for(int i=0;i<N;i++){v[i]=all[i].second;norm[i]=all[i].first;idx[key(v[i])]=i;for(int q=norm[i];q<=r;q++)cnt[q]++;}
  ck(norm[0]==0,"origin first");nbr.assign(size_t(N)*2*d,-1);
  for(int i=0;i<N;i++)for(int j=0;j<d;j++)for(int s=0;s<2;s++){auto x=v[i];x[j]=(signed char)(x[j]+(s?-1:1));int nn=0;for(int q=0;q<d;q++)nn+=abs(x[q]);if(nn<=r)nbr[size_t(i)*2*d+2*j+s]=idx.at(key(x));}}
 int go(int i,int j,int s)const{return nbr[size_t(i)*2*dim+2*j+s];}};

struct BE{double px,py,ex,ey,exy,p11;};
struct Field{long NM=0;array<vector<double>,5> a;};

struct Solver{
 // problem
 array<Target,T> fs{};int nblk=0,nb=0,M=0,nth=1;array<int,4> gblk{};array<int,8> gbit{};array<int,8> lbit{}; // local->global, global->local(-1)
 array<array<int,4>,T> tsub{};
 Ball mb,nbll;array<int,5> nsz{};vector<BE> bt;vector<array<int,4>> mpart,npart;
 static constexpr double RA=219.0/79.0,RC=17.0/3.0;
 static constexpr double P_NOW=.75*.70,P_D1=.1125/.475,P_D2=.1125/.3625,VALID=1.0;
 // policy storage (optional)
 bool keep=false;vector<array<Field,4>> W0s,W1s;
 void setup(const array<Target,T>& f,int Mcap,int threads){fs=f;M=Mcap;nth=threads;int used=0;for(auto& x:fs)for(int b=0;b<B;b++)if((x.mask>>(2*b))&3)used|=1<<b;nblk=0;lbit.fill(-1);for(int b=0;b<B;b++)if(used&(1<<b)){gblk[nblk]=b;for(int y=0;y<2;y++){gbit[2*nblk+y]=2*b+y;lbit[2*b+y]=2*nblk+y;}nblk++;}nb=2*nblk;
  for(int t=0;t<T;t++)for(int l=0;l<nblk;l++)tsub[t][l]=(fs[t].mask>>(2*gblk[l]))&3;
  mb.build(nb,M);nbll.build(nb,4);for(int b=0;b<=4;b++)nsz[b]=nbll.cnt[4-b];
  bt.resize(17*17*9*9);for(int mx=-8;mx<=8;mx++)for(int my=-8;my<=8;my++)for(int nx=-4;nx<=4;nx++)for(int ny=-4;ny<=4;ny++){double w[4];double s=0;for(int j=0;j<4;j++){w[j]=P0[j];if(j&1)w[j]*=pow(RA,mx)*pow(RC,nx);if(j&2)w[j]*=pow(RA,my)*pow(RC,ny);s+=w[j];}for(double& x:w)x/=s;BE e;e.px=w[1]+w[3];e.py=w[2]+w[3];e.p11=w[3];e.ex=2*e.px-1;e.ey=2*e.py-1;e.exy=w[0]+w[3]-w[1]-w[2];bt[size_t(((mx+8)*17+(my+8))*81+(nx+4)*9+(ny+4))]=e;}
  mpart.resize(mb.N);for(int i=0;i<mb.N;i++)for(int l=0;l<nblk;l++)mpart[i][l]=((mb.v[i][2*l]+8)*17+(mb.v[i][2*l+1]+8))*81;
  npart.resize(nbll.N);for(int i=0;i<nbll.N;i++)for(int l=0;l<nblk;l++)npart[i][l]=(nbll.v[i][2*l]+4)*9+(nbll.v[i][2*l+1]+4);}
 inline const BE& be(int mi,int ni,int l)const{return bt[size_t(mpart[mi][l]+npart[ni][l])];}
 inline void probs(int mi,int ni,double* px)const{for(int l=0;l<nblk;l++){const BE& e=be(mi,ni,l);px[2*l]=e.px;px[2*l+1]=e.py;}}
 inline double margin(int t,int mi,int ni)const{if(!fs[t].conj){double v=1;for(int l=0;l<nblk;l++){int s=tsub[t][l];if(!s)continue;const BE& e=be(mi,ni,l);v*=s==1?e.ex:s==2?e.ey:e.exy;}return v;}double p=1;for(int l=0;l<nblk;l++){int s=tsub[t][l];if(!s)continue;const BE& e=be(mi,ni,l);p*=s==1?e.px:s==2?e.py:e.p11;}return 2*p-1;}
 inline double risk(int t,int mi,int ni)const{return 5*(1-fabs(margin(t,mi,ni)));}
 // one purchase stage: out[b] = min(stop[b], best query continuing into cont[b-1])
 void buy_stage(const Field& stop,const Field& cont,Field& out,long NMt)const{out.NM=NMt;for(int b=0;b<=4;b++)out.a[b].assign(size_t(NMt)*nsz[b],0);out.a[0]=stop.a[0];
  for(int b=1;b<=4;b++){const vector<double>&S=stop.a[b],&Cn=cont.a[b-1];vector<double>& O=out.a[b];const long sb=nsz[b],sc=nsz[b-1];
   pfor(NMt,nth,[&](long mi){double px[8];for(long ni=0;ni<sb;ni++){double best=S[mi*sb+ni];probs((int)mi,(int)ni,px);const double er=ERASE*Cn[mi*sc+ni];for(int j=0;j<nb;j++){double pp=(1-ERASE)*(px[j]*.85+(1-px[j])*.15),pm=(1-ERASE)-pp;double v=PRICE+er+pp*Cn[mi*sc+nbll.go((int)ni,j,0)]+pm*Cn[mi*sc+nbll.go((int)ni,j,1)];if(v<best)best=v;}O[mi*sb+ni]=best;}});}}
 // one first arrival of a generated group, content integrated; beyond the prefix counts as zero
 void arrive(const Field& in,Field& out,long NMt)const{out.NM=NMt;for(int b=0;b<=4;b++){out.a[b].assign(size_t(NMt)*nsz[b],0);const vector<double>& I=in.a[b];vector<double>& O=out.a[b];const long sb=nsz[b];
   pfor(NMt,nth,[&](long mi){double px[8];for(long ni=0;ni<sb;ni++){probs((int)mi,(int)ni,px);double acc=0,pin=0;for(int j=0;j<nb;j++){double gp=VALID/8*(px[j]*219+(1-px[j])*79)/400,gm=VALID/8*(px[j]*79+(1-px[j])*219)/400;pin+=gp+gm;int a=mb.go((int)mi,j,0),c=mb.go((int)mi,j,1);if(a>=0&&a<NMt)acc+=gp*I[size_t(a)*sb+ni];if(c>=0&&c<NMt)acc+=gm*I[size_t(c)*sb+ni];}O[mi*sb+ni]=acc+(1-pin)*I[mi*sb+ni];}});}}
 // Expected raw cost with a free reveal of the world at tick R (R=T: none).
 double solve(int R,bool store){keep=store;if(keep){W0s.assign(T,{});W1s.assign(T,{});}array<Field,4> Anext,Acur;
  for(int t=R-1;t>=0;t--){const long NMt=mb.cnt[min(M,t+1)];array<array<Field,4>,4> CD; // CD[k][v]
   for(int v=0;v<4;v++){Field W0,W1;W0.NM=NMt;for(int b=0;b<=4;b++){W0.a[b].assign(size_t(NMt)*nsz[b],0);vector<double>& O=W0.a[b];const long sb=nsz[b];const vector<double>* An=(t+1<R)?&Anext[v].a[b]:nullptr;pfor(NMt,nth,[&](long mi){for(long ni=0;ni<sb;ni++)O[mi*sb+ni]=risk(t,(int)mi,(int)ni)+(An?(*An)[mi*sb+ni]:0.0);});}
    buy_stage(W0,W0,W1,NMt);buy_stage(W0,W1,CD[0][v],NMt);for(int k=1;k<=3;k++)arrive(CD[k-1][v],CD[k][v],NMt);
    if(keep){W0s[t][v]=std::move(W0);W1s[t][v]=std::move(W1);}}
   const long NMa=mb.cnt[min(M,t)];
   for(int u=0;u<4;u++){int u1=u>>1,u2=u&1;Acur[u].NM=NMa;for(int b=0;b<=4;b++){const long sb=nsz[b];vector<double>& O=Acur[u].a[b];O.assign(size_t(NMa)*sb,0);
     for(int a0=0;a0<2;a0++)for(int a1=0;a1<(u1?1:2);a1++)for(int a2=0;a2<(u2?1:2);a2++){double pr=(a0?P_NOW:1-P_NOW)*(u1?1.0:(a1?P_D1:1-P_D1))*(u2?1.0:(a2?P_D2:1-P_D2));int k=a0+a1+a2,v=a0*2+(u1?1:a1);const vector<double>& I=CD[k][v].a[b];for(size_t i=0;i<O.size();i++)O[i]+=pr*I[i];}}}
   Anext=std::move(Acur);}
  return R==0?0.0:Anext[3].a[4][0];}
 // Simulate the stored L_T policy on one tape.
 Tot simulate(const Tape& a)const{int mi=0,ni=0,b=4;bool seen[T]={};Tot tot;
  for(int t=0;t<T;t++){for(int i=0;i<a.in[t].n;i++){const Packet& p=a.in[t].packets[i];if(seen[p.gid])continue;seen[p.gid]=true;int zz[2]={0,0};bool good=p.n>=1&&p.n<=4;for(int e=0;e<p.n&&good;e++){int j=p.id[e],z=p.z[e];if(j<0||j>1||abs(z)!=1||(zz[j]&&zz[j]!=z))good=false;else zz[j]=z;}if(!good||zz[0]!=zz[1]||zz[0]==0)continue;int j=lbit[p.q];if(j<0)continue;mi=mb.go(mi,j,zz[0]>0?0:1);ck(mi>=0,"simulation left the solved state space");}
   int v=(seen[t]?2:0)+((t==0||seen[t-1])?1:0);const Field &W0=W0s[t][v],&W1=W1s[t][v];
   for(int k=2,att=0;k>=1&&b>=1;k--,att++){const Field& Cn=k==2?W1:W0;double stop=W0.a[b][size_t(mi)*nsz[b]+ni],best=stop;int bj=-1;double px[8];probs(mi,ni,px);const long sc=nsz[b-1];for(int j=0;j<nb;j++){double pp=(1-ERASE)*(px[j]*.85+(1-px[j])*.15),pm=(1-ERASE)-pp;double val=PRICE+ERASE*Cn.a[b-1][size_t(mi)*sc+ni]+pp*Cn.a[b-1][size_t(mi)*sc+nbll.go(ni,j,0)]+pm*Cn.a[b-1][size_t(mi)*sc+nbll.go(ni,j,1)];if(val<best-1e-12){best=val;bj=j;}}
    if(bj<0)break;int z=a.z[t][att][gbit[bj]];b--;tot.spent+=PRICE;if(z)ni=nbll.go(ni,bj,z>0?0:1);}
   int act=margin(t,mi,ni)>=0?1:-1;tot.loss+=10*(act!=truth(a.fs[t],a.worlds[t]));}
  return tot;}
};

struct Stat{double mean=0,se=0;};
static Stat stat(const vector<double>& x){double s=0,q=0;for(double v:x){s+=v;q+=v*v;}double n=(double)x.size(),m=s/n;return {m,sqrt(max(0.0,(q/n-m*m)/(n-1)))};}

int main(int argc,char** argv){
 if(argc!=9){cerr<<"usage: m1_bound FAMILY LAYOUT PASSIVE_CAP N_FRESH THREADS ALL_REVEALS(0|1) SIMULATE_POLICY(0|1) NEW_DIRECTORY\n";return 2;}
 int f=atoi(argv[1]),index=atoi(argv[2]),M=atoi(argv[3]);long N=atol(argv[4]);int nth=atoi(argv[5]);bool allR=atoi(argv[6]),sim=atoi(argv[7]);string out=argv[8];
 ck(f>=0&&f<2&&index>=0&&index<64&&M>=1&&M<=8&&N>=0&&nth>=1,"arguments (stationary families only)");ck(filesystem::create_directory(out),"output already exists or cannot create");
 // 1. the split law regenerates every saved public tape
 int same=0;for(int ff=0;ff<3;ff++)for(int i=0;i<64;i++){Gen r(original_seed(ff,i));Tape a=schedule_part(ff,r);law_part(a,r);same+=same_tape(a,generate(ff,i));}ck(same==192,"split law differs from archived generate()");
 Gen r0(original_seed(f,index));Tape sched=schedule_part(f,r0);
 // 2. control on the saved tape of this layout, for comparison with the archived 1x rows
 {ofstream log(out+"/harness_control_decisions.tsv");log<<setprecision(17);log<<"family\tlayout\tcache\tt\taction\ttruth\tq1\tz1\tq2\tz2\tremaining\tpaid\tloss\twork\tcap_hit\ttried\tskips\tunresolved\tpair_after_skip\thits\tmisses\tinvalidated\treplays\tduplicates\tconflicts\tdelays\tmargin\tplan_lower\tns";for(int q=0;q<Q;q++)log<<"\tlo"<<q<<"\thi"<<q<<"\tpairlo"<<q;log<<'\n';run(generate(f,index),f,index,false,log);}
 // 3. bounds
 Solver S;S.setup(sched.fs,M,nth);const bool truncated=M<T; // at most T informative passive groups exist
 array<double,T+1> L{};auto t0=chrono::steady_clock::now();
 if(allR)for(int R=1;R<T;R++)L[R]=S.solve(R,false);
 L[T]=S.solve(T,sim);double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 ck(!(sim&&truncated),"policy simulation needs an untruncated solve");
 // 4. fresh tapes under the same law: control (and the L_T policy)
 vector<double> c(N),p(sim?N:0),d(sim?N:0);vector<int> cl(N),cs(N),pl(sim?N:0),ps(sim?N:0);
 if(N>0)pfor(N,nth,[&](long k){Tape a=fresh_tape(sched,fresh_seed(f,index,k));ostream nul(nullptr);Tot x=run(a,f,index,false,nul);cl[k]=x.loss;cs[k]=x.spent;c[k]=(x.loss+x.spent)/80.0;if(sim){Tot y=S.simulate(a);pl[k]=y.loss;ps[k]=y.spent;p[k]=(y.loss+y.spent)/80.0;d[k]=c[k]-p[k];}});
 if(N>0){ofstream e(out+"/episodes.tsv");e<<"k\tcontrol_loss\tcontrol_spent"<<(sim?"\tpolicy_loss\tpolicy_spent":"")<<'\n';for(long k=0;k<N;k++){e<<k<<'\t'<<cl[k]<<'\t'<<cs[k];if(sim)e<<'\t'<<pl[k]<<'\t'<<ps[k];e<<'\n';}}
 const double zq=1.959963984540054;ofstream js(out+"/summary.json");js<<setprecision(17);
 js<<"{\n \"family\": "<<f<<",\n \"layout\": "<<index<<",\n \"schedule\": [";for(int t=0;t<T;t++)js<<(t?", ":"")<<"{\"mask\": "<<sched.fs[t].mask<<", \"conj\": "<<(sched.fs[t].conj?1:0)<<"}";js<<"],\n \"touched_blocks\": "<<S.nblk<<",\n \"passive_cap\": "<<M<<",\n \"truncated\": "<<(truncated?"true":"false")<<",\n \"passive_states\": "<<S.mb.N<<",\n \"paid_states\": "<<S.nbll.N<<",\n \"split_law_regenerates_saved_tapes\": "<<same<<",\n \"solve_seconds\": "<<secs<<",\n";
 js<<" \"bound_raw_by_reveal_tick\": {";bool first=true;for(int R=1;R<=T;R++)if(allR||R==T){js<<(first?"":", ")<<"\""<<R<<"\": "<<L[R];first=false;}js<<"},\n \"bound_normalized_by_reveal_tick\": {";first=true;for(int R=1;R<=T;R++)if(allR||R==T){js<<(first?"":", ")<<"\""<<R<<"\": "<<L[R]/80;first=false;}js<<"},\n \"L\": "<<L[T]/80<<",\n \"n_fresh\": "<<N;
 if(N>0){Stat sc=stat(c);js<<",\n \"control_mean\": "<<sc.mean<<",\n \"control_se\": "<<sc.se<<",\n \"control_upper975\": "<<sc.mean+zq*sc.se<<",\n \"control_lower975\": "<<sc.mean-zq*sc.se<<",\n \"U_minus_L\": "<<sc.mean+zq*sc.se-L[T]/80<<",\n \"B_minus_L\": "<<sc.mean-L[T]/80;
  double paid=0;for(int x:cs)paid+=x;js<<",\n \"control_mean_paid_attempts\": "<<paid/2/N;
  if(sim){Stat sp=stat(p),sd=stat(d);double pp=0;for(int x:ps)pp+=x;js<<",\n \"policy_mean\": "<<sp.mean<<",\n \"policy_se\": "<<sp.se<<",\n \"policy_minus_L\": "<<sp.mean-L[T]/80<<",\n \"policy_mean_paid_attempts\": "<<pp/2/N<<",\n \"control_minus_policy_mean\": "<<sd.mean<<",\n \"control_minus_policy_se\": "<<sd.se<<",\n \"control_minus_policy_lower975\": "<<sd.mean-zq*sd.se<<",\n \"control_minus_policy_upper975\": "<<sd.mean+zq*sd.se;}}
 js<<"\n}\n";js.close();
 ifstream back(out+"/summary.json");cout<<back.rdbuf();return 0;}
