// Falsifier N2: independent re-implementation of the open-loop feedback planners P3a / P3b,
// their work prediction, the exact expected cost, and the exact optimum.
// Written from cycle_n2/PROTOCOL.md. It shares no code with cycle_n2/n2_portfolio.cpp or cycle_n1/n1_capped.cpp:
// beliefs are 16-world joint posteriors, risks and outcome laws are direct sums over worlds,
// plan values are direct enumerations of outcome sequences, work is a closed-form count.
//
// usage: p3_indep run NEW_OUT_TSV THREADS LIST_TSV VARIANTS STRIDE WITH_OPT
//          VARIANTS: string of digits among 0,1,2 (second-slot reading of the protocol, see slot2)
//          STRIDE: evaluate rows 0, STRIDE, 2*STRIDE, ...   WITH_OPT: 1 = also compute the optimum by dynamic programming
//        p3_indep policy LIST_TSV SCAN_NAME      (describe the optimal policy of one environment)
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
using namespace std;

static void need(bool v,const char* what){if(!v){fprintf(stderr,"FAILED: %s\n",what);abort();}}
struct Tg{int mask=0;bool conj=false;bool operator==(const Tg& o)const{return mask==o.mask&&conj==o.conj;}};
struct Env{string name;int T=0;double price=0,rel=0,erase=0;vector<Tg> fs;};
typedef array<int,4> Net;                       // per bit: (readings of 1) minus (readings of 0)
static const double INF=numeric_limits<double>::infinity();
static inline int pc(int x){return __builtin_popcount((unsigned)x);}
static inline int lowbit(int x){return __builtin_ctz((unsigned)x);}
static inline int nkey(const Net& n){return ((n[0]+4)*9+(n[1]+4))*81+(n[2]+4)*9+(n[3]+4);}
static bool truth(const Tg& f,int w){return f.conj?((w&f.mask)==f.mask):((pc(w&f.mask)&1)!=0);}

// ---- work: N1's per-target charge (PROTOCOL: "the N1 per-target charge") and the P3 table of charges ----
static long charge(const Tg& f){int s0=f.mask&3,s1=(f.mask>>2)&3;
 if(!f.conj)return 24+32+30*((s0!=0)+(s1!=0))+12+32;
 if(pc(f.mask)!=2){int m=(s0?(s0==3?3:1):0)+(s1?(s1==3?3:1):0);return 24+62*m+12+32;}
 bool same=(s0==3||s1==3);return 24+96+30*(same?3:4)+12+32;}
static const long NST[5]={1,9,33,65,81};
static long pow3(int k){long r=1;while(k-->0)r*=3;return r;}
static long plans_count(int maxA,int n,bool hf){long c=0;for(int A=0;A<16;A++){if(pc(A)>min(maxA,n))continue;for(int B=0;B<16;B++){if(B&A)continue;if(pc(B)>min(2,n-pc(A)))continue;if(B&&!hf)continue;c++;}}return c;}
static long fixed_first(int n,bool hf){int m=min(4,n);long w=80+8;
 w+=18*300+16*160+54*3;                       // 18 block posteriors: moments, 16 built by an outcome, 3 entries each
 w+=2*(3*62+3*62+9*124)+32*3;                 // outcome laws of the two blocks
 for(int A=1;A<16;A++)if(pc(A)<=min(2,n))w+=186*pow3(pc(A))+3;                 // expected current loss
 if(hf){for(int pat=0;pat<9;pat++){int k=(pat/3!=1)+(pat%3!=1);for(int s1=0;s1<4;s1++)if(k+pc(s1)<=m)w+=124*pow3(pc(s1))+3;}   // inner sums
        for(int S=0;S<16;S++)if(pc(S)<=m)w+=124*pow3(pc(S&3))+3;}               // outer sums
 w+=204*plans_count(2,n,hf);return w;}
static long second_worst(int n,bool hf){int n1=n-1;if(n1<=0)return 0;long werased=204*plans_count(1,n1,hf);int cap=min(3,n1);
 long w=3*62+9;w+=3*(3*186)+9;
 if(hf){for(int so=0;so<4;so++)for(int zr=-1;zr<=1;zr++)if(pc(so)+(zr!=0)<=cap)w+=124*pow3(pc(so))+3;
        for(int sr=0;sr<2;sr++)for(int so=0;so<4;so++)if(sr+pc(so)<=cap)w+=124*(sr?3:1)+3;}
 long c=0;for(int B=0;B<16;B++){if(B&1)continue;if(pc(B)>min(2,n1))continue;if(B&&!hf)continue;c++;}
 for(int u=1;u<4;u++)for(int B=0;B<16;B++){if((B&1)||((B>>u)&1))continue;if(pc(B)>min(2,n1-1))continue;if(B&&!hf)continue;c++;}
 w+=204*c;return max(w,werased);}
static long predict(int n,bool hf,long over,long sum){return fixed_first(n,hf)+over+NST[min(4,n)]*(20+60+6+sum)+second_worst(n,hf);}

// ---- per-environment caches of posterior quantities, by net count vector ----
struct Ctx{
 const Env& e;vector<Tg> dts;double Lp[9];vector<char> have;vector<double> rk,p1;
 explicit Ctx(const Env& env):e(env){for(auto& f:e.fs){bool f0=false;for(auto& x:dts)if(x==f)f0=true;if(!f0)dts.push_back(f);}need(dts.size()<=16,"distinct targets");
  for(int k=-4;k<=4;k++)Lp[k+4]=pow(e.rel/(1-e.rel),k);have.assign(6561,0);rk.assign(6561*16,0);p1.assign(6561*4,0);}
 int tid(const Tg& f)const{for(size_t i=0;i<dts.size();i++)if(dts[i]==f)return int(i);need(false,"target");return -1;}
 void ensure(const Net& n){int k=nkey(n);if(have[size_t(k)])return;have[size_t(k)]=1;double p[16],s=0;
  for(int w=0;w<16;w++){double x=1;for(int q=0;q<4;q++)if((w>>q)&1)x*=Lp[n[size_t(q)]+4];p[w]=x;s+=x;}
  for(double& x:p)x/=s;
  for(size_t i=0;i<dts.size();i++){double P=0;for(int w=0;w<16;w++)if(truth(dts[i],w))P+=p[w];rk[size_t(k)*16+i]=10*min(P,1-P);}
  for(int q=0;q<4;q++){double P=0;for(int w=0;w<16;w++)if((w>>q)&1)P+=p[w];p1[size_t(k)*4+size_t(q)]=P;}}
 double R(const Net& n,int ti){ensure(n);return rk[size_t(nkey(n))*16+size_t(ti)];}
 double pz(const Net& n,int q,int z){if(z==0)return e.erase;ensure(n);double P=p1[size_t(nkey(n))*4+size_t(q)];double r1=P*e.rel+(1-P)*(1-e.rel);return (1-e.erase)*(z>0?r1:1-r1);}
};

struct Item{Tg f;int call=0,cfut=0;long ch=0;};
struct TList{vector<Item> v;long over=0;
 long sum()const{long s=0;for(auto& x:v)s+=x.ch;return s;}
 bool hf()const{for(auto& x:v)if(x.cfut>0)return true;return false;}};
static void tl_add(TList& L,const Tg& f,bool fut){for(auto& x:L.v){L.over+=10;if(x.f==f){x.call++;if(fut)x.cfut++;return;}}Item x;x.f=f;x.call=1;x.cfut=fut?1:0;x.ch=charge(f);L.v.push_back(x);L.over+=30;}

static const int ORD[16]={0,1,2,4,8,3,5,6,9,10,12,7,11,13,14,15};
struct Dec{int q1=-1;int q2[3]={-1,-1,-1};long work=0;int aux=0;};

struct P3x{
 const Env& e;Ctx& c;bool prune;double limit;int variant;
 P3x(const Env& env,Ctx& cx,bool pr,double lim,int var):e(env),c(cx),prune(pr),limit(lim),variant(var){}
 bool choose(const Net& net,int t,int n,TList& out,int& aux,long& pred){
  if(!prune){for(int Lw=e.T-t;Lw>=1;Lw--){TList L;for(int u=t;u<t+Lw;u++)tl_add(L,e.fs[size_t(u)],u>t);long p=predict(n,L.hf(),L.over,L.sum());if(double(p)<=limit){out=L;aux=Lw;pred=p;return true;}}return false;}
  TList F;for(int u=t;u<e.T;u++)tl_add(F,e.fs[size_t(u)],u>t);int D=int(F.v.size());long over=F.over+10L*D*(D-1)/2;vector<double> stake(static_cast<size_t>(D),0);
  for(int i=0;i<D;i++){stake[size_t(i)]=F.v[size_t(i)].call*c.R(net,c.tid(F.v[size_t(i)].f));over+=F.v[size_t(i)].ch+62;}
  vector<int> ord;for(int i=1;i<D;i++)ord.push_back(i);
  stable_sort(ord.begin(),ord.end(),[&](int a,int b){return stake[size_t(a)]>stake[size_t(b)]+1e-9;});
  TList L;L.v.push_back(F.v[0]);L.over=over;long p=predict(n,L.hf(),L.over,L.sum());if(double(p)>limit)return false;
  for(int i:ord){TList L2=L;L2.v.push_back(F.v[size_t(i)]);long p2=predict(n,L2.hf(),L2.over,L2.sum());if(double(p2)<=limit){L=L2;p=p2;}else break;}
  out=L;aux=int(L.v.size());pred=p;return true;}
 // expected (current loss, later loss) after one reading of each bit of S, from the count vector cur
 pair<double,double> expect(Net cur,int S,const TList& L){
  if(!S){double a=c.R(cur,c.tid(L.v[0].f)),b=0;for(auto& x:L.v)if(x.cfut)b+=x.cfut*c.R(cur,c.tid(x.f));return {a,b};}
  int q=lowbit(S);double a=0,b=0;for(int z=-1;z<=1;z++){double pr=c.pz(cur,q,z);Net nx=cur;nx[size_t(q)]+=z;auto r=expect(nx,S&~(1<<q),L);a+=pr*r.first;b+=pr*r.second;}return {a,b};}
 int slot1(const Net& net,int n,const TList& L){bool hf=L.hf();double En[16],Ef[16];for(int S=0;S<16;S++){auto r=expect(net,S,L);En[S]=r.first;Ef[S]=r.second;}
  double bw=INF,bb=INF;int arg=-1;
  for(int ia=0;ia<16;ia++){int A=ORD[ia];if(pc(A)>min(2,n))continue;
   for(int ib=0;ib<16;ib++){int B=ORD[ib];if(B&A)continue;if(pc(B)>min(2,n-pc(A)))continue;if(B&&!hf)continue;
    double v=e.price*(pc(A)+pc(B))+En[A]+(hf?Ef[A|B]:0);
    if(A==0){if(v<bw-1e-12)bw=v;}else if(v<bb-1e-12){bb=v;arg=A;}}}
  return (arg>=0&&bb<bw-1e-12)?lowbit(arg):-1;}
 // second purchase of the tick. variant 0: after an erased reading every bit is again available (now and next tick),
 // after a reading the bit just read is excluded now and next tick.  variant 1: the bit just read is always excluded,
 // now and next tick.  variant 2: excluded now only.
 int slot2(const Net& net,int q1,int z1,int n1,const TList& L){if(n1<=0)return -1;bool hf=L.hf();Net m=net;m[size_t(q1)]+=z1;
  double En[16],Ef[16];for(int S=0;S<16;S++){auto r=expect(m,S,L);En[S]=r.first;Ef[S]=r.second;}
  bool exA=variant==0?(z1!=0):true,exB=variant==0?(z1!=0):(variant==1);
  double bw=INF,bb=INF;int arg=-1;
  for(int ib=0;ib<16;ib++){int B=ORD[ib];if(exB&&((B>>q1)&1))continue;if(pc(B)>min(2,n1))continue;if(B&&!hf)continue;double v=e.price*pc(B)+En[0]+(hf?Ef[B]:0);if(v<bw-1e-12)bw=v;}
  for(int u=0;u<4;u++){if(exA&&u==q1)continue;for(int ib=0;ib<16;ib++){int B=ORD[ib];if((B>>u)&1)continue;if(exB&&((B>>q1)&1))continue;if(pc(B)>min(2,n1-1))continue;if(B&&!hf)continue;
    double v=e.price*(1+pc(B))+En[1<<u]+(hf?Ef[B|(1<<u)]:0);if(v<bb-1e-12){bb=v;arg=u;}}}
  return (arg>=0&&bb<bw-1e-12)?arg:-1;}
 Dec decide(const Net& net,int t,int n){Dec d;TList L;long pred=0;if(!choose(net,t,n,L,d.aux,pred)){d.aux=0;return d;}
  d.work=pred;d.q1=slot1(net,n,L);if(d.q1>=0&&n>=2)for(int z=-1;z<=1;z++)d.q2[z+1]=slot2(net,d.q1,z,n-1,L);return d;}
};

struct EvalP{
 const Env& e;Ctx& c;P3x& pol;unordered_map<long,double> memo;long maxwork=0;int aux0=-1;
 EvalP(const Env& env,Ctx& cx,P3x& p):e(env),c(cx),pol(p){}
 double go(int t,Net net,int n){if(t==e.T)return 0;long key=(long(t)*6561+nkey(net))*5+n;auto it=memo.find(key);if(it!=memo.end())return it->second;
  int ti=c.tid(e.fs[size_t(t)]);double v;
  if(n==0)v=c.R(net,ti)+go(t+1,net,0);
  else{Dec d=pol.decide(net,t,n);maxwork=max(maxwork,d.work);if(aux0<0)aux0=d.aux;
   if(d.q1<0)v=c.R(net,ti)+go(t+1,net,n);
   else{v=0;for(int z1=-1;z1<=1;z1++){double pr1=c.pz(net,d.q1,z1);Net a=net;a[size_t(d.q1)]+=z1;int q2=n>=2?d.q2[z1+1]:-1;double inner;
     if(q2<0)inner=c.R(a,ti)+go(t+1,a,n-1);
     else{inner=0;for(int z2=-1;z2<=1;z2++){double pr2=c.pz(a,q2,z2);Net b=a;b[size_t(q2)]+=z2;inner+=pr2*(e.price+c.R(b,ti)+go(t+1,b,n-2));}}
     v+=pr1*(e.price+inner);}}}
  memo[key]=v;return v;}
};

// Exact optimum: any bit (also one read before) at each of two purchase slots per tick, then act.
struct Opt{
 const Env& e;Ctx& c;unordered_map<long,double> memo;unordered_map<long,double> memoN;
 Opt(const Env& env,Ctx& cx):e(env),c(cx){}
 long key(int t,const Net& net,int n,int k)const{return ((long(t)*6561+nkey(net))*5+n)*3+k;}
 double W(int t,const Net& net,int n,int k){if(t==e.T)return 0;long ky=key(t,net,n,k);auto it=memo.find(ky);if(it!=memo.end())return it->second;
  double best=c.R(net,c.tid(e.fs[size_t(t)]))+W(t+1,net,n,2);
  if(n>0&&k>0)for(int q=0;q<4;q++){double v=e.price;for(int z=-1;z<=1;z++){Net a=net;a[size_t(q)]+=z;v+=c.pz(net,q,z)*W(t,a,n-1,k-1);}if(v<best-1e-13)best=v;}
  memo[ky]=best;return best;}
 int act(int t,const Net& net,int n,int k){double best=c.R(net,c.tid(e.fs[size_t(t)]))+W(t+1,net,n,2);int arg=-1;
  if(n>0&&k>0)for(int q=0;q<4;q++){double v=e.price;for(int z=-1;z<=1;z++){Net a=net;a[size_t(q)]+=z;v+=c.pz(net,q,z)*W(t,a,n-1,k-1);}if(v<best-1e-13){best=v;arg=q;}}
  return arg;}
 // expected number of purchases from this state on, under the optimal policy (ties: do not buy; lowest bit)
 double NP(int t,const Net& net,int n,int k){if(t==e.T||n==0)return 0;long ky=key(t,net,n,k);auto it=memoN.find(ky);if(it!=memoN.end())return it->second;
  int q=act(t,net,n,k);double v;if(q<0)v=NP(t+1,net,n,2);else{v=1;for(int z=-1;z<=1;z++){Net a=net;a[size_t(q)]+=z;v+=c.pz(net,q,z)*NP(t,a,n-1,k-1);}}
  memoN[ky]=v;return v;}
};

static vector<Env> read_list(const string& p){ifstream in(p);need(in.good(),"cannot read list");string line;getline(in,line);vector<Env> v;
 while(getline(in,line)){if(line.empty())continue;vector<string> col;{string x;istringstream ss(line);while(getline(ss,x,'\t'))col.push_back(x);}need(col.size()==16,"columns");
  if(stoi(col[6])!=0)continue;Env e;e.name=col[0];e.T=stoi(col[1]);need(stoi(col[2])==4,"attempts");e.price=stod(col[3]);e.rel=stod(col[4]);e.erase=stod(col[5]);
  for(int j=0;j<4;j++)need(fabs(stod(col[size_t(7+j)])-0.25)<1e-15,"uniform prior only");
  vector<Tg> cyc;{string x;istringstream ss(col[11]);while(getline(ss,x,',')){size_t k=x.find(':');need(k!=string::npos,"item");Tg f;f.mask=stoi(x.substr(0,k));f.conj=stoi(x.substr(k+1))!=0;cyc.push_back(f);}}
  for(int t=0;t<e.T;t++)e.fs.push_back(cyc[size_t(t)%cyc.size()]);v.push_back(e);}
 return v;}

static const char* BIT="abcd";
static void describe(Opt& o,Ctx& c,const Env& e,int t,Net net,int n,int k,int depth,const string& ind,double pr){
 if(t>=e.T||depth>3)return;int q=o.act(t,net,n,k);
 cout<<ind<<"tick "<<t<<" slot "<<(3-k)<<" reach "<<setprecision(4)<<pr<<" counts ["<<net[0]<<","<<net[1]<<","<<net[2]<<","<<net[3]<<"] attempts "<<n<<": ";
 if(q<0){cout<<"no purchase; expected purchases after this point "<<setprecision(6)<<o.NP(t,net,n,k)<<"\n";return;}
 cout<<"buy "<<BIT[q]<<"\n";
 for(int z=1;z>=-1;z--){Net a=net;a[size_t(q)]+=z;double p=c.pz(net,q,z);if(p<=0)continue;
  cout<<ind<<"  reads "<<(z>0?"1":z<0?"0":"erased")<<" (prob "<<setprecision(4)<<p<<"): expected further purchases "<<setprecision(6)<<o.NP(t,a,n-1,k-1)<<"\n";
  describe(o,c,e,t,a,n-1,k-1,depth+1,ind+"    ",pr*p);}}

int main(int argc,char** argv){
 if(argc==4&&string(argv[1])=="policy"){vector<Env> envs=read_list(argv[2]);for(auto& e:envs)if(e.name==argv[3]){Ctx c(e);Opt o(e,c);Net z{{0,0,0,0}};
   double never=0;for(auto& f:e.fs)never+=c.R(z,c.tid(f));
   cout<<setprecision(12)<<e.name<<" optimum "<<o.W(0,z,4,2)/(10.0*e.T)<<" never "<<never/(10.0*e.T)<<" expected purchases under the optimal policy "<<o.NP(0,z,4,2)<<"\n";
   describe(o,c,e,0,z,4,2,0,"",1.0);return 0;}
  cerr<<"not found\n";return 1;}
 if(argc!=8||string(argv[1])!="run"){cerr<<"usage: p3_indep run NEW_OUT_TSV THREADS LIST_TSV VARIANTS STRIDE WITH_OPT | p3_indep policy LIST_TSV SCAN\n";return 2;}
 {ifstream probe(argv[2]);need(!probe.good(),"output already exists");}
 int threads=atoi(argv[3]);vector<Env> envs=read_list(argv[4]);string vars=argv[5];int stride=atoi(argv[6]);bool withopt=atoi(argv[7])!=0;need(stride>=1&&threads>=1,"arguments");
 const double LIM[3]={295000.0,295000.0/1.25,295000.0/1.5};
 vector<size_t> idx;for(size_t i=0;i<envs.size();i+=size_t(stride))idx.push_back(i);vector<string> out(idx.size());atomic<size_t> next{0};vector<thread> th;
 for(int i=0;i<threads;i++)th.emplace_back([&]{for(;;){size_t k=next++;if(k>=idx.size())return;const Env& e=envs[idx[k]];Ctx c(e);Net z{{0,0,0,0}};double den=10.0*e.T;ostringstream os;os<<setprecision(17);
   double never=0;for(auto& f:e.fs)never+=c.R(z,c.tid(f));double opt=-1;if(withopt){Opt o(e,c);opt=o.W(0,z,4,2)/den;}
   os<<idx[k]<<"\t"<<e.name<<"\t"<<never/den<<"\t"<<opt;long w0[2]={0,0};int a0[2]={0,0};
   for(size_t vi=0;vi<vars.size();vi++){int var=vars[vi]-'0';for(int pr=0;pr<2;pr++)for(int li=0;li<3;li++){P3x p(e,c,pr!=0,LIM[li],var);EvalP ev(e,c,p);double v=ev.go(0,z,4)/den;os<<"\t"<<v;if(vi==0&&li==0){w0[pr]=ev.maxwork;a0[pr]=ev.aux0;}}}
   os<<"\t"<<w0[0]<<"\t"<<w0[1]<<"\t"<<a0[0]<<"\t"<<a0[1]<<"\n";out[k]=os.str();}});
 for(auto& t:th)t.join();
 ofstream f(argv[2]);f<<"row\tscan\tnever\toptimum";for(char v:vars)for(const char* pn:{"P3a","P3b"})for(const char* ln:{"x1","p125","p150"})f<<"\tv"<<v<<"_"<<pn<<"_"<<ln;f<<"\twork_P3a\twork_P3b\twindow_first\ttargets_first\n";
 for(auto& s:out)f<<s;f.close();cout<<"rows "<<idx.size()<<"\n";return 0;}
