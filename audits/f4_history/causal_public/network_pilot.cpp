// F4 CG1/CG2 delayed-feedback network calibration. Public only. C++17.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;
constexpr int N=18,T=24,E=54,B=8; constexpr double EPS=1e-10;
using Pair=pair<int,int>; using U=uint32_t;
struct RNG { uint64_t s; uint64_t next(){ uint64_t z=(s+=0x9e3779b97f4a7c15ULL); z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL; z=(z^(z>>27))*0x94d049bb133111ebULL; return z^(z>>31); } int pick(int n){return next()%n;} };
uint64_t seed(int f,int c,int j){return 0x13f4c3a05ULL+1000003ULL*f+1009ULL*c+17ULL*j;}
Pair sortedpair(int a,int b){return {min(a,b),max(a,b)};}
struct Public { vector<Pair> edges; array<array<Pair,2>,T> tasks; array<int,T> flip; int bank; };
struct Private { array<U,T> law; array<array<int,E>,T> erase; array<int,T> nu; int last; };
struct Fixture {Public pub; Private priv;};
Fixture generate(int f,int c,int j){
 RNG r{seed(f,c,j)}; Fixture z; set<Pair> es; for(int a=0;a<N;a++)es.insert(sortedpair(a,(a+1)%N)); while(es.size()<E){int a=r.pick(N),b=r.pick(N);if(a!=b)es.insert(sortedpair(a,b));}z.pub.edges.assign(es.begin(),es.end());
 vector<Pair> cat; set<Pair> seen; while(cat.size()<16){int a=r.pick(N),b=r.pick(N);if(a!=b&&seen.insert(sortedpair(a,b)).second)cat.push_back(sortedpair(a,b));}
 z.pub.bank=r.pick(2);z.priv.last=r.pick(2); U law=r.next()&((1U<<N)-1);
 for(int t=0;t<T;t++){
  int off=(f==1&&t>=T/2)?8:0;for(int p=0;p<2;p++)z.pub.tasks[t][p]=cat[off+r.pick(8)];z.pub.flip[t]=r.pick(2);
  z.priv.law[t]=law;z.priv.nu[t]=r.pick(4);for(int q=0;q<E;q++)z.priv.erase[t][q]=r.pick(4)==0;
  int flip=r.pick(12);U replace=r.next()&((1U<<N)-1);if(f==2&&flip==0)law=replace;
 }return z;
}
int truth(U law,Pair e){return ((law>>e.first)^(law>>e.second))&1;}
struct UF{array<int,N> parent,bit;UF(){iota(parent.begin(),parent.end(),0);bit.fill(0);}pair<int,int> find(int a)const{int v=0;while(parent[a]!=a){v^=bit[a];a=parent[a];}return {a,v};}int val(Pair e)const{auto [a,x]=find(e.first);auto[b,y]=find(e.second);return a==b?x^y:-1;}bool add(Pair e,int y){auto [a,x]=find(e.first);auto[b,z]=find(e.second);if(a==b)return (x^z)==y;parent[a]=b;bit[a]=x^z^y;return true;}};
struct Comp{UF uf;double w;};using Bel=vector<Comp>;
Bel initial(){return {{UF(),1.}};}
// Exact posterior, represented as mixture over the last possible law-reset epoch.
// Merge equivalent components by canonical pair-parity signature.
array<int,N> signature(const UF&u){array<int,N> v{},root{};root.fill(-1);for(int i=0;i<N;i++){auto [a,b]=u.find(i);if(root[a]<0)root[a]=i;v[i]=2*root[a]+u.val({i,root[a]});}return v;}
Bel merge(Bel b){map<array<int,N>,Comp> out;for(auto &c:b){auto k=signature(c.uf);auto it=out.find(k);if(it==out.end())out.emplace(k,c);else it->second.w+=c.w;}Bel v;for(auto&x:out)if(x.second.w>0)v.push_back(x.second);return v;}
pair<double,Bel> update(const Bel&b,Pair e,int y){Bel out;double mass=0;for(auto c:b){int v=c.uf.val(e);if(v>=0&&v!=y)continue;if(v<0){c.w*=.5;bool ok=c.uf.add(e,y);assert(ok);}mass+=c.w;out.push_back(c);}if(mass>0)for(auto&c:out)c.w/=mass;return {mass,merge(out)};}
void reset_mix(Bel&b,int f){if(f!=2)return;for(auto &c:b)c.w*=11./12;b.push_back({UF(),1./12});b=merge(b);}
double confidence(const Bel&b,Pair e){double s=0;for(auto&c:b){int v=c.uf.val(e);if(v>=0)s+=c.w*(v==0?1:-1);}return s;}
double risk(const Bel&b,Pair e){return 5*(1-abs(confidence(b,e)));}
int act(const Bel&b,Pair e,bool robust=false){double v=confidence(b,e);if(robust&&abs(v)<1-EPS)return 0;return v>=0?1:2;}
// Exact expected posterior risk after one successful parity reply. Joint law of two linear forms.
double risk_after(const Bel&b,Pair q,Pair target){double mass[2][2]{};for(const auto&c:b){int a=c.uf.val(q),d=c.uf.val(target);if(a>=0&&d>=0)mass[a][d]+=c.w;else if(a>=0)for(int k=0;k<2;k++)mass[a][k]+=c.w*.5;else if(d>=0)for(int k=0;k<2;k++)mass[k][d]+=c.w*.5;else {UF u=c.uf;bool ok=u.add(q,0);assert(ok);int v=u.val(target);if(v<0)for(int x=0;x<2;x++)for(int y=0;y<2;y++)mass[x][y]+=c.w*.25;else {mass[0][v]+=c.w*.5;mass[1][1-v]+=c.w*.5;}}}return 10*(min(mass[0][0],mass[0][1])+min(mass[1][0],mass[1][1]));}
struct Choice{double v;int q;};
Choice last_query(const Public&z,int t,int p,int bal,int seen,const Bel&b){Choice best{risk(b,z.tasks[t][p]),-1};if(bal<2)return best;for(int q=0;q<E;q++){double e=q==seen?0:.25;double v=2+e*risk(b,z.tasks[t][p^1])+(1-e)*risk_after(b,z.edges[q],z.tasks[t][p^1]);if(v<best.v-EPS)best={v,q};}return best;}
Choice joint(const Public&z,int t,int p,int bal,int n,int seen,const Bel&b){if(n>=2||bal<2)return {risk(b,z.tasks[t][p]),-1};if(n==1||bal==2)return last_query(z,t,p,bal,seen,b);Choice best{risk(b,z.tasks[t][p]),-1};double er=last_query(z,t,p^1,bal-2,-1,b).v;for(int q=0;q<E;q++){// Erasure: q may be retried for free of erasure, not free of price.
 double v=2+.25*min(er,2+risk_after(b,z.edges[q],z.tasks[t][p]));
 for(int y=0;y<2;y++){auto [prob,post]=update(b,z.edges[q],y);if(prob>0)v+=.75*prob*last_query(z,t,p^1,bal-2,q,post).v;}
 if(v<best.v-EPS)best={v,q};}return best;}
// Exact worst-case support terminal/query cost for always-check control.
double robust_risk(const Bel&b,Pair e){return abs(confidence(b,e))>=1-EPS?0:5;}
Choice robust_last(const Public&z,int t,int p,int bal,int seen,const Bel&b){Choice best{robust_risk(b,z.tasks[t][p]),-1};if(bal<2)return best;for(int q=0;q<E;q++){double worst=q==seen?0:robust_risk(b,z.tasks[t][p^1]);for(int y=0;y<2;y++){auto [prob,post]=update(b,z.edges[q],y);if(prob>0)worst=max(worst,robust_risk(post,z.tasks[t][p^1]));}double v=2+worst;if(v<best.v-EPS)best={v,q};}return best;}
Choice always(const Public&z,int t,int p,int bal,int n,int seen,const Bel&b){if(n>=2||bal<2)return {robust_risk(b,z.tasks[t][p]),-1};if(n==1)return robust_last(z,t,p,bal,seen,b);Choice best{1e99,-1};for(int q=0;q<E;q++){double worst=robust_last(z,t,p^1,bal-2,q,b).v;for(int y=0;y<2;y++){auto [prob,post]=update(b,z.edges[q],y);if(prob>0)worst=max(worst,robust_last(z,t,p^1,bal-2,q,post).v);}if(2+worst<best.v-EPS)best={2+worst,q};}return best;}
// Group bitsets make relaxed coverage and forecast computation independent of hidden labels.
struct Groups{array<U,N> g;Groups(){for(int i=0;i<N;i++)g[i]=1U<<i;}Groups(const UF&u):Groups(){for(int i=0;i<N;i++)for(int j=0;j<i;j++)if(u.val({i,j})>=0)join({i,j});}bool connected(Pair e)const{return (g[e.first]>>e.second)&1;}bool join(Pair e){U a=g[e.first],b=g[e.second];if(a==b)return false;U ab=a|b;for(U m=ab;m;m&=m-1)g[__builtin_ctz(m)]=ab;return true;}};
using Masks=array<array<U,N>,N>;
U newly(Groups&g,Pair e,const Masks&m){U a=g.g[e.first],b=g.g[e.second];if(a==b)return 0;U covered=0;for(U x=a;x;x&=x-1)for(U y=b;y;y&=y-1)covered|=m[__builtin_ctz(x)][__builtin_ctz(y)];g.join(e);return covered;}
U existing(const Groups&g,const Masks&m){U covered=0;for(int i=0;i<N;i++)for(int j=0;j<i;j++)if(g.connected({i,j}))covered|=m[i][j];return covered;}
// Exact graph-constrained expected lower bound: oracle free bank choice and all selected
// contacts delivered before tick zero, no erasure, pay for each distinct learned edge.
void relaxed_rec(const Public&z,const Masks&m,int at,int k,const Groups&g,U covered,int&best,int&coverBest){int count=__builtin_popcount(covered);best=min(best,2*k+5*(T-count));coverBest=max(coverBest,count);if(k==4)return;for(int q=at;q<E;q++){if(g.connected(z.edges[q]))continue;Groups next=g;U add=newly(next,z.edges[q],m);relaxed_rec(z,m,q+1,k+1,next,covered|add,best,coverBest);}}
pair<int,int> relaxed(const Public&z){Masks m{};for(int t=0;t<T;t++)for(Pair e:z.tasks[t])m[e.first][e.second]|=1U<<t,m[e.second][e.first]|=1U<<t;int best=5*T,cov=0;relaxed_rec(z,m,0,0,Groups(),0,best,cov);return {best,cov};}
int pairfreq_floor(const Public&z){map<Pair,int> freq;for(int t=0;t<T;t++){freq[z.tasks[t][0]]++;if(z.tasks[t][1]!=z.tasks[t][0])freq[z.tasks[t][1]]++;}vector<int> v;for(auto x:freq)v.push_back(x.second);sort(v.rbegin(),v.rend());int a=0;for(int i=0;i<min(10,(int)v.size());i++)a+=v[i];return 5*max(0,T-a);}
struct Plan{vector<int> q;int delay=0;double score=0;};
struct Schedule{Masks m{};array<int,4> when{};array<U,4> suffix{};vector<U> initial;};
struct Planner{
 const Public&z;const Bel&b;int f,t,p,bal,n,seen,maxq,used=0,limit;array<double,4096> lo{},hi{};vector<Groups> gs;map<pair<int,int>,Schedule> schedules;vector<Plan> pool;set<pair<int,vector<int>>> visited;double base=0;
 Planner(const Public&zz,const Bel&bb,int ff,int tt,int pp,int ba,int nn,int ss,int cap):z(zz),b(bb),f(ff),t(tt),p(pp),bal(ba),n(nn),seen(ss),maxq(min(4,ba/2)),limit(cap){
  for(auto&c:b)gs.emplace_back(c.uf);
  for(int x=1;x<4096;x++){int j=__builtin_ctz((U)x);lo[x]=lo[x&(x-1)]+(f==2?pow(11./12,j-t):1);hi[x]=hi[x&(x-1)]+(f==2?pow(11./12,j+12-t):1);}
  base=evaluate({},0);
 }
 double weight(U m)const{return lo[m&4095]+hi[m>>12];}
 const Schedule& schedule(int k,int delay){auto key=make_pair(k,delay);auto it=schedules.find(key);if(it!=schedules.end())return it->second;Schedule s;int ix=0,bank=p;for(int u=t;u<T;u++){int cap=u==t?2-n:2;if(u<t+delay)cap=0;for(int a=0;a<cap&&ix<k;a++,ix++){s.when[ix]=u;s.suffix[ix]=((1U<<T)-1)&~((1U<<u)-1);bank^=1;}Pair e=z.tasks[u][bank];s.m[e.first][e.second]|=1U<<u;s.m[e.second][e.first]|=1U<<u;bank^=z.flip[u];}if(ix!=k)throw runtime_error("schedule exceeds horizon");for(auto&g:gs)s.initial.push_back(existing(g,s.m));return schedules.emplace(key,move(s)).first->second;}
 bool fits(int k,int delay)const{return k<=maxq&&k<=2*(T-t-delay)-(delay==0?n:0);}
 double evaluate(const vector<int>&qs,int delay){int k=qs.size();if(!fits(k,delay))return 1e99;const auto&s=schedule(k,delay);double sum=0;
  // Erasure branches; all arms use this exact stable-law open-loop forecast.
  // Switch forecast conservatively discounts every component to the current epoch;
  // ignores newly learned post-switch components and treats connected mass as confidence.
  for(int mask=0;mask<(1<<k);mask++){double prob=1;for(int j=0;j<k;j++){bool repeat=(s.when[j]==t&&qs[j]==seen);for(int i=0;i<j;i++)repeat|=(s.when[i]==s.when[j]&&qs[i]==qs[j]);double e=repeat?0:.25;prob*=((mask>>j)&1)?1-e:e;}if(prob==0)continue;
   for(size_t i=0;i<gs.size();i++){auto g=gs[i];U cov=s.initial[i];for(int j=0;j<k;j++)if((mask>>j)&1)cov|=newly(g,z.edges[qs[j]],s.m)&s.suffix[j];sum+=prob*b[i].w*weight(cov);}
  }return 2*k+5*(T-t-sum);
 }
 void add(vector<int> q,int delay){if(q.empty()||!fits(q.size(),delay)||used>=limit||!visited.insert({delay,q}).second)return;used++;double score=evaluate(q,delay);pool.push_back({move(q),delay,score});}
 vector<vector<int>> paths(Pair task){
  // Enumerate every shortest path up to four edges, including zero-cost known connectivity
  // via the most likely epoch component. Positive-length paths use original legal edge IDs.
  const Groups&g=gs[max_element(b.begin(),b.end(),[](const Comp&a,const Comp&b){return a.w<b.w;})-b.begin()];
  if(g.connected(task))return {};
  array<int,N> root;for(int i=0;i<N;i++)root[i]=__builtin_ctz(g.g[i]);int a=root[task.first],dest=root[task.second];
  vector<vector<pair<int,int>>> adj(N);for(int q=0;q<E;q++){int u=root[z.edges[q].first],v=root[z.edges[q].second];if(u!=v){adj[u].push_back({v,q});adj[v].push_back({u,q});}}
  array<int,N> dist;dist.fill(99);dist[dest]=0;queue<int> Q;Q.push(dest);while(!Q.empty()){int v=Q.front();Q.pop();for(auto [u,q]:adj[v])if(dist[u]>dist[v]+1){dist[u]=dist[v]+1;Q.push(u);}}
  vector<vector<int>> out;vector<int> path;auto rec=[&](auto&&self,int u)->void{if(u==dest){out.push_back(path);return;}for(auto [v,q]:adj[u])if(dist[v]+1==dist[u]){path.push_back(q);self(self,v);path.pop_back();}};if(dist[a]<=maxq)rec(rec,a);return out;
 }
 void seeds(){for(int q=0;q<E;q++)for(int d=0;d<2;d++)add({q},d);set<Pair> tasks;for(int u=t;u<T;u++)for(Pair e:z.tasks[u])tasks.insert(e);for(Pair e:tasks)for(auto path:paths(e)){for(int d=0;d<2;d++){add(path,d);reverse(path.begin(),path.end());add(path,d);reverse(path.begin(),path.end());}}}
 static bool cmp(const Plan&a,const Plan&b){if(abs(a.score-b.score)>EPS)return a.score<b.score;if(a.q.size()!=b.q.size())return a.q.size()<b.q.size();if(a.delay!=b.delay)return a.delay>b.delay;return a.q<b.q;}
 int choose(string arm){if(maxq==0||n>=2)return -1;seeds();sort(pool.begin(),pool.end(),cmp);
  if(arm=="greedy"){
   // Path bundle plus best one-edge append at each length.
   for(int k=1;k<maxq&&used<limit;k++){auto best=pool.front();for(auto&x:pool)if(x.q.size()==(size_t)k){best=x;break;}if(best.q.size()!=(size_t)k)continue;for(int q=0;q<E;q++){auto v=best.q;v.push_back(q);add(v,best.delay);}sort(pool.begin(),pool.end(),cmp);}
  }else if(arm=="beam"){
   // Stronger control: every seeded short path and all one-edge expansions of
   // top per-length prefixes (including repetitions), both banks and delay options.
   for(int k=1;k<maxq&&used<limit;k++){vector<Plan> top;for(auto&x:pool)if(x.q.size()==(size_t)k){top.push_back(x);if(top.size()==8)break;}for(auto&x:top)for(int q=0;q<E;q++){auto v=x.q;v.push_back(q);add(v,x.delay);}sort(pool.begin(),pool.end(),cmp);}
  }else{
   // Candidate: unions of promising target paths, with alternate orderings and
   // a retry variant; same forecast objective, no additional evidence.
   auto top=pool;if(top.size()>24)top.resize(24);
   for(auto &a:top){for(auto &d:top){auto v=a.q;for(int q:d.q)if(find(v.begin(),v.end(),q)==v.end())v.push_back(q);if(v.size()<=size_t(maxq)){add(v,a.delay);sort(v.begin(),v.end());do{add(v,a.delay);}while(next_permutation(v.begin(),v.end())&&used<limit);}if(used>=limit)break;}if(used>=limit)break;}
   for(auto&a:top)for(int j=0;j<(int)a.q.size();j++){auto v=a.q;v.insert(v.begin()+j,a.q[j]);add(v,a.delay);}
   sort(pool.begin(),pool.end(),cmp);
  }
  if(pool.empty()||pool.front().score>=base-EPS||pool.front().delay) return -1;
  return pool.front().q.front();
 }
};
const vector<string> ARMS={"joint","single","independent","passive","always","greedy","beam","candidate","no_probe","masked"};
struct Result{double conditional=0;int paid=0,loss=0,wrong=0,coverage=0,proposals=0,attempts=0,erasures=0;vector<vector<int>> probes;};
Result run(const Fixture&z,int f,int c,int j,int ai,ostream&out,const Result*maskSource=nullptr){const auto&p=z.pub;const auto&priv=z.priv;string arm=ARMS[ai];int bank=p.bank,bal=B,last=priv.last;Bel b=initial();Result result;
 for(int t=0;t<T;t++){int start=bank,n=0,seen=-1;vector<int> codes,qs;int sensor=(c+t)%4;int g=-1,h=-1;if(sensor==0){g=(priv.nu[t]<3?bank:1-bank)^(t>=12&&c==3);h=g;}else if(sensor==1){g=h=last;}else if(sensor==2){g=priv.nu[t]&1;h=1-g;}if(g>=0)last=g;int queryCount=0;double beforeCost=result.paid;
  while(n<2&&bal>=2){int q=-1;if(arm=="joint"||arm=="single"||arm=="independent")q=joint(p,t,bank,bal,n,seen,b).q;else if(arm=="always")q=always(p,t,bank,bal,n,seen,b).q;else if(arm=="greedy"||arm=="beam"||arm=="candidate"){int cap=arm=="greedy"?600:arm=="beam"?1800:1200;Planner plan(p,b,f,t,bank,bal,n,seen,cap);q=plan.choose(arm);result.proposals+=plan.used;queryCount+=plan.used;}else if(arm=="masked"&&n<(int)maskSource->probes[t].size())q=maskSource->probes[t][n];if(q<0)break;assert(q<E);bool erase=seen!=q&&priv.erase[t][q];int y=erase?-1:truth(priv.law[t],p.edges[q]);bal-=2;result.paid+=2;result.attempts++;result.erasures+=erase;bank^=1;n++;seen=q;codes.push_back(3*q+(y<0?2:y));qs.push_back(q);if(y>=0&&arm!="masked"){auto [prob,post]=update(b,p.edges[q],y);assert(prob>0);b=move(post);}}
  int a=act(b,p.tasks[t][bank],arm=="passive"||arm=="always"),y=truth(priv.law[t],p.tasks[t][bank]);int loss=a==0?5:a==1+y?0:10;double expected=a==0?5:5*(1+(a==1?-1:1)*confidence(b,p.tasks[t][bank]));result.conditional+=expected+result.paid-beforeCost;result.loss+=loss;result.wrong+=loss>0;result.coverage+=a!=0;bank^=p.flip[t];result.probes.push_back(qs);
  out<<f<<'\t'<<c<<'\t'<<j<<'\t'<<ai<<'\t'<<t<<'\t'<<start<<'\t'<<g<<'\t'<<h<<'\t'<<(codes.size()>0?codes[0]:-1)<<'\t'<<(codes.size()>1?codes[1]:-1)<<'\t'<<a<<'\t'<<bank<<'\t'<<bal<<'\t'<<loss<<'\t'<<expected<<'\t'<<queryCount<<'\n';reset_mix(b,f);
 }return result;}
int main(int argc,char**argv){if(argc!=3){cerr<<"usage: network_pilot OUTPUT_DIRECTORY FAMILY_INDEX\n";return 2;}string dir=argv[1];int f=stoi(argv[2]);assert(0<=f&&f<3);ofstream traces(dir+"/traces_"+to_string(f)+".tsv"),summary(dir+"/episodes_"+to_string(f)+".tsv"),bounds(dir+"/bounds_"+to_string(f)+".tsv");if(!traces||!summary||!bounds)return 3;traces.precision(16);summary.precision(16);for(int c=0;c<4;c++)for(int j=0;j<16;j++){auto z=generate(f,c,j);auto [floor,cov]=relaxed(z.pub);bounds<<f<<'\t'<<c<<'\t'<<j<<'\t'<<floor<<'\t'<<cov<<'\t'<<pairfreq_floor(z.pub)<<'\n';vector<Result> results;for(int ai=0;ai<(int)ARMS.size();ai++){auto r=run(z,f,c,j,ai,traces,ai==9?&results[7]:nullptr);summary<<f<<'\t'<<c<<'\t'<<j<<'\t'<<ai<<'\t'<<r.paid<<'\t'<<r.loss<<'\t'<<r.wrong<<'\t'<<r.coverage<<'\t'<<r.conditional<<'\t'<<r.proposals<<'\t'<<r.attempts<<'\t'<<r.erasures<<'\n';results.push_back(move(r));}if(j%4==3)cerr<<"family "<<f<<" cell "<<c<<" episodes "<<j+1<<"/16\n";}return 0;}
