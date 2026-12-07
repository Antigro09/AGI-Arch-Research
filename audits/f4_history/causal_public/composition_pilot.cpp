// F4 public F. Native source-trained compositional calibration screen, no holdout.
// C++17. Policy interface receives trained hypotheses, public schedule, reports and legal replies only.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;
constexpr int N=16,T=24,H=112,Q=8,B=8,REPS=6; constexpr double EPS=1e-11;
using Map=array<double,N>; using Bel=array<double,H>; using Hyp=array<Map,H>;
struct RNG {uint64_t s; uint64_t next(){uint64_t z=(s+=0x9e3779b97f4a7c15ULL);z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;z=(z^(z>>27))*0x94d049bb133111ebULL;return z^(z>>31);} double unit(){return double(next()>>11)/9007199254740992.;} int pick(int n){return next()%n;} double normal(){double u=max(unit(),1e-15);return sqrt(-2*log(u))*cos(6.2831853071795864769*unit());}};
using Primitive=array<array<Map,4>,3>;
double logistic(double x){return 1/(1+exp(-x/.20));}
int bit(double x){return x>=0;}
struct Training {Primitive clean{},learned{}; Hyp hyps{};};
Training train(ostream* out){Training z;RNG r{0xF4C0A57A1ULL};
 for(int p=0;p<3;p++)for(int k=0;k<4;k++){
  array<double,6> c{};for(double &a:c)a=r.normal(); Map a{};
  for(int x=0;x<N;x++){double u=(2.*(x%4)-3)/3.,v=(2.*(x/4)-3)/3.;array<double,6> g{u,v,u*v,sin(1.7*u),cos(2.1*v),tanh(1.8*(u+v))};for(int i=0;i<6;i++)a[x]+=c[i]*g[i];}
  double m=accumulate(a.begin(),a.end(),0.)/N,s=0;for(double &v:a){v-=m;s+=v*v;}s=sqrt(s/N);for(double &v:a)v/=s;z.clean[p][k]=a;
 }
 auto measure=[&](int p,int k,int q,int l,const Map& m){Map y{};for(int j=0;j<REPS;j++)for(int x=0;x<N;x++){double v=m[x]+.08*r.normal();y[x]+=v/REPS;if(out)*out<<p<<'\t'<<k<<'\t'<<q<<'\t'<<l<<'\t'<<j<<'\t'<<x<<'\t'<<setprecision(17)<<v<<'\n';}return y;};
 for(int p=0;p<3;p++)for(int k=0;k<4;k++)z.learned[p][k]=measure(p,k,-1,-1,z.clean[p][k]);
 int idx=0;for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++){for(int x=0;x<N;x++)z.hyps[idx][x]=z.learned[0][a][x]+z.learned[1][b][x]+z.learned[2][c][x];idx++;}
 for(int p=0;p<3;p++)for(int q=p+1;q<3;q++)for(int k=0;k<4;k++)for(int l=0;l<4;l++){Map m{};for(int x=0;x<N;x++)m[x]=z.clean[p][k][x]+z.clean[q][l][x];z.hyps[idx++]=measure(p,k,q,l,m);}
 assert(idx==H);return z;}
Map law(RNG&r,const Primitive&z){array<int,3> k{};array<double,3> a{},b{};for(int&v:k)v=r.pick(4);for(double&v:a)v=.75+.5*r.unit();for(double&v:b)v=-.2+.4*r.unit();Map y{};for(int x=0;x<N;x++){double u=z[0][k[0]][x],v=z[1][k[1]][x],w=z[2][k[2]][x];y[x]=a[0]*u+a[1]*v+a[2]*w+b[0]*u*v+b[1]*u*w+b[2]*v*w;}return y;}
struct Public {int f,c,bank;array<int,Q> menu{};array<array<int,2>,T> task{};array<int,T> flip{};};
struct Private {array<Map,T> laws{};array<double,T> common{},indep{},orient{};array<array<double,Q>,T> erase{};array<array<array<double,Q>,2>,T> reply{};int last;};
struct Fixture {Public pub;Private prv;};
uint64_t seed(int f,int c,int j){return 0xF4C0B91D7ULL+1000003ULL*f+1009ULL*c+17ULL*j;}
Fixture generate(int f,int c,int j,const Primitive&clean){RNG r{seed(f,c,j)};Fixture z;auto&p=z.pub;auto&v=z.prv;p.f=f;p.c=c;array<int,N> cat{};iota(cat.begin(),cat.end(),0);for(int k=N-1;k>0;k--)swap(cat[k],cat[r.pick(k+1)]);for(int k=0;k<Q;k++)p.menu[k]=cat[k];
 for(int k=N-1;k>0;k--)swap(cat[k],cat[r.pick(k+1)]);
 p.bank=r.pick(2);v.last=r.pick(2);Map y=law(r,clean);
 for(int t=0;t<T;t++){int off=(f==1&&t>=T/2)?8:0;for(int k=0;k<2;k++)p.task[t][k]=cat[off+r.pick(8)];p.flip[t]=r.pick(2);v.laws[t]=y;v.common[t]=r.unit();v.indep[t]=r.unit();v.orient[t]=r.unit();for(double &a:v.erase[t])a=r.unit();for(auto& row:v.reply[t])for(double&a:row)a=r.unit();int flip=r.pick(12);Map replace=law(r,clean);if(f==2&&flip==0)y=replace;}
 return z;}
struct Reports{int a,b,d;};
Reports observe(const Public&p,const Private&v,int t,int bank,int&last){int y=bit(v.laws[t][p.task[t][bank]]);if(p.c==3)return {-1,-1,-1};int d=v.indep[t]<.65?y:1-y;int a,b;
 if(p.c==0){double acc=(p.f==2&&t>=12)?.50:.70;a=b=v.common[t]<acc?y:1-y;last=a;}else if(p.c==1){a=b=last;}else{a=v.orient[t]<.5?0:1;b=1-a;last=a;}return {a,b,d};}
struct Model {Hyp maps;array<array<double,H>,N> sign{},probe{};Bel initial{},comp{};Model(const Hyp&h):maps(h){for(int k=0;k<H;k++){initial[k]=k<64?.8/64:.2/48;comp[k]=k<64?1./64:0;for(int x=0;x<N;x++){sign[x][k]=bit(h[k][x]);probe[x][k]=logistic(h[k][x]);}}}};
struct Count {uint64_t proposals=0,posterior=0,marginals=0;};
double sum(const Bel&b){return accumulate(b.begin(),b.end(),0.);}
void normalize(Bel&b){double s=sum(b);assert(s>0);for(double&w:b)w/=s;}
double confidence(const Model&m,const Bel&b,int x,Count* n=nullptr){if(n)n->marginals++;double z=0;for(int h=0;h<H;h++)z+=b[h]*m.sign[x][h];return min(1.,max(0.,z));}
Bel mix(const Bel&b,const Bel&prior,double survival){Bel z;for(int h=0;h<H;h++)z[h]=survival*b[h]+(1-survival)*prior[h];return z;}
void sensor(const Model&m,Bel&b,int x,Reports r,int cell,int mode){ // 0 joint, 1 common only, 2 independent only, 3 wrongly independent copies.
 for(int h=0;h<H;h++){int y=int(m.sign[x][h]);double w=1.;if(cell==0&&mode!=2){if(r.a>=0)w*=r.a==y?.70:.30;if(mode==3&&r.b>=0)w*=r.b==y?.70:.30;}if(mode!=1&&r.d>=0)w*=r.d==y?.65:.35;b[h]*=w;}normalize(b);}
struct Reply{double p;Bel b;};
Reply update(const Model&m,const Bel&b,int x,int y,Count&n){n.posterior++;Bel z{};double p=0;for(int h=0;h<H;h++){double w=b[h]*(y?m.probe[x][h]:1-m.probe[x][h]);z[h]=w;p+=w;}assert(p>0);for(double&w:z)w/=p;return {p,z};}
double risk(double p){return 10*min(p,1-p);}int action(double p){return p>=.5?1:2;}
// Exact marginal future-report loss, not a joint sequence of future reports.
array<array<double,2>,4> likelihood(int c){if(c==0)return {{{.3*.35,.7*.65},{.3*.65,.7*.35},{.7*.35,.3*.65},{.7*.65,.3*.35}}};if(c==3)return {{{1,1},{0,0},{0,0},{0,0}}};return {{{.35,.65},{.65,.35},{0,0},{0,0}}};}
double report_risk(double p,int c){double r=0;for(auto &z:likelihood(c))r+=10*min((1-p)*z[0],p*z[1]);return r;}
struct SensorBranch{double prob;Bel b;};
vector<SensorBranch> branches(const Model&m,const Bel&b,int x,int c,Count&n){vector<SensorBranch> res;for(auto&l:likelihood(c)){if(l[0]==0&&l[1]==0)continue;Bel z{};double prob=0;for(int h=0;h<H;h++){z[h]=b[h]*l[int(m.sign[x][h])];prob+=z[h];}if(prob>EPS){for(double&w:z)w/=prob;res.push_back({prob,z});n.posterior++;}}return res;}
struct Planner {
 const Model&m;const Public&p;const Bel&prior;Count&n;int horizon;bool future;
 double survive(int dt) const{return p.f==2?pow(11./12,dt):1.;}
 double stop(const Bel&b,int t,int bank){double r=0.;int end=min(T,t+horizon);array<double,N> pb{},pp{};array<bool,N> set{};for(int i=t;i<end;i++){int x=p.task[i][bank];if(!set[x]){pb[x]=confidence(m,b,x,&n);pp[x]=confidence(m,prior,x,&n);set[x]=true;}double s=survive(i-t),v=s*pb[x]+(1-s)*pp[x];r+=(i==t||!future)?risk(v):report_risk(v,p.c);bank^=p.flip[i];}return r;}
 double shadow(int t,int bal)const{return 2.+.35*(T-t-1)/double(T-1)*(1+(B-bal)/2.);}
 double onevalue(const Bel&b,int t,int bank,int q,int seen,int bal,bool surcharge){n.proposals++;double er=q==seen?0.:.25;int x=p.menu[q];double z=er*stop(b,t,bank^1);for(int y=0;y<2;y++){auto a=update(m,b,x,y,n);z+=(1-er)*a.p*stop(a.b,t,bank^1);}return (surcharge?shadow(t,bal):2.)+z;}
 pair<double,int> one(const Bel&b,int t,int bank,int seen,int bal,bool force,bool surcharge){pair<double,int> best{force?1e100:stop(b,t,bank),-1};if(bal<2)return best;for(int q=0;q<Q;q++){double v=onevalue(b,t,bank,q,seen,bal,surcharge);if(v<best.first-EPS)best={v,q};}return best;}
 pair<double,int> two(const Bel&b,int t,int bank,int seen,int bal,int attempts,bool surcharge){if(bal<4||attempts==1)return one(b,t,bank,seen,bal,false,surcharge);pair<double,int> best{stop(b,t,bank),-1};for(int q=0;q<Q;q++){n.proposals++;double z=.25*one(b,t,bank^1,q,bal-2,false,surcharge).first;for(int y=0;y<2;y++){auto a=update(m,b,p.menu[q],y,n);z+=.75*a.p*one(a.b,t,bank^1,q,bal-2,false,surcharge).first;}z+=surcharge?shadow(t,bal):2.;if(z<best.first-EPS)best={z,q};}return best;}
 // Candidate picks a next-tick contact before the report; the conventional
 // deferred control may adapt its contact to that report, a stronger menu.
 double defer(const Bel&b,int t,int bank,int bal,bool adaptive){if(t+1>=T||bal<2)return stop(b,t,bank);double now=risk(confidence(m,b,p.task[t][bank],&n));int nb=bank^p.flip[t];auto bm=mix(b,prior,survive(1));auto bb=branches(m,bm,p.task[t+1][nb],p.c,n);double expect=0;
  int old=horizon;horizon=max(1,horizon-1);
  if(adaptive){for(auto&v:bb)expect+=v.prob*one(v.b,t+1,nb,-1,bal,false,false).first;}
  else{expect=1e100;for(int q=-1;q<Q;q++){double ev=0;for(auto&v:bb)ev+=v.prob*(q<0?stop(v.b,t+1,nb):onevalue(v.b,t+1,nb,q,-1,bal,false));expect=min(expect,ev);}}
  horizon=old;return now+expect;
 }
};
const vector<string> names={"joint","single_common","single_independent","independent_copy","passive","always","composition_budget","mixture_budget","mixture_adaptive","deferred_control","candidate","no_probe"};
struct Outcome {double cost=0,quality=0,coverage=0;Count n{};int attempts=0,erasures=0;};
Outcome run(const Model&m,const Fixture&z,int arm,int f,int c,int j,ostream&trace){auto&p=z.pub;auto&v=z.prv;int bank=p.bank,bal=B,last=v.last;Bel prior=arm==6?m.comp:m.initial,b=prior;Outcome out;double sur=f==2?11./12:1.;for(int t=0;t<T;t++){
  if(t)b=mix(b,prior,sur);
  int start=bank,task=p.task[t][bank];auto r=observe(p,v,t,bank,last);int mode=arm==1?1:arm==2?2:arm==3?3:0;sensor(m,b,task,r,c,mode);int a=0;array<int,2> qs{-1,-1},rs{-1,-1};int attempts=0,seen=-1;
  for(;attempts<2&&bal>=2;){int q=-1;Planner plan{m,p,prior,out.n,(arm<=3||arm==5)?1:T,arm>=8&&arm<=10};
   if(arm<=3)q=plan.two(b,t,bank,seen,bal,attempts,false).second;
   else if(arm==5)q=plan.one(b,t,bank,seen,bal,true,false).second;
   else if(arm==6||arm==7)q=plan.one(b,t,bank,seen,bal,false,true).second;
   else if(arm>=8&&arm<=10){auto best=plan.two(b,t,bank,seen,bal,attempts,false);q=best.second;if(arm>=9&&q>=0&&attempts==0&&plan.defer(b,t,bank,bal,arm==9)<best.first-EPS)q=-1;}
   if(q<0)break;
   assert(q<Q);int x=p.menu[q];bool erased=seen!=q&&v.erase[t][q]<.25;int y=erased?-1:(v.reply[t][attempts][q]<logistic(v.laws[t][x]));qs[attempts]=q;rs[attempts]=y;attempts++;bal-=2;bank^=1;seen=q;if(erased)out.erasures++;else b=update(m,b,x,y,out.n).b;
  }
  int x=p.task[t][bank];double pr=confidence(m,b,x,&out.n);a=arm==4&&(pr>EPS&&pr<1-EPS)?0:action(pr);int truth=bit(v.laws[t][x]),loss=a==0?5:(a==1)==bool(truth)?0:10;
  int cost=2*attempts+loss,quality=loss==0,coverage=a!=0;out.cost+=cost;out.quality+=quality;out.coverage+=coverage;out.attempts+=attempts;
  trace<<f<<'\t'<<c<<'\t'<<j<<'\t'<<arm<<'\t'<<t<<'\t'<<start<<'\t'<<task<<'\t'<<r.a<<'\t'<<r.b<<'\t'<<r.d<<'\t'<<attempts<<'\t'<<qs[0]<<'\t'<<rs[0]<<'\t'<<qs[1]<<'\t'<<rs[1]<<'\t'<<bank<<'\t'<<a<<'\t'<<truth<<'\t'<<cost<<'\t'<<quality<<'\t'<<coverage<<'\t'<<bal<<'\n';bank^=p.flip[t];
 }out.cost/=10*T;out.quality/=T;out.coverage/=T;return out;}
int main(int argc,char**argv){assert(argc==3);string dir=argv[1];int f=stoi(argv[2]);assert(f>=0&&f<3);ofstream trn;if(f==0)trn.open(dir+"/source.tsv");auto training=train(f==0?&trn:nullptr);Model m(training.hyps);ofstream traces(dir+"/traces_"+to_string(f)+".tsv"),episodes(dir+"/episodes_"+to_string(f)+".tsv");episodes<<setprecision(17);for(int c=0;c<4;c++)for(int j=0;j<16;j++){auto z=generate(f,c,j,training.clean);for(int a=0;a<int(names.size());a++){auto o=run(m,z,a,f,c,j,traces);episodes<<f<<'\t'<<c<<'\t'<<j<<'\t'<<a<<'\t'<<o.cost<<'\t'<<o.quality<<'\t'<<o.coverage<<'\t'<<o.attempts<<'\t'<<o.erasures<<'\t'<<o.n.proposals<<'\t'<<o.n.posterior<<'\t'<<o.n.marginals<<'\n';}if(j==15)cerr<<"family "<<f<<" cell "<<c<<" complete\n";}return 0;}
