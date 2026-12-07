// Independent stable-law finite-horizon exact-value verification.
// No inclusion of the policy or primary exact solver. Integer Bellman arithmetic.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;using U=uint32_t;constexpr int N=18,T=24,E=54;using P=pair<int,int>;
uint64_t draw(uint64_t &state){state+=0x9e3779b97f4a7c15ULL;uint64_t x=state;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
P canonical(int a,int b){return minmax(a,b);}
struct Layout{vector<P> edges;array<array<P,T>,2> tasks;};
Layout generate(int f,int c,int j){uint64_t s=0x13f4c3a05ULL+1000003ULL*f+1009ULL*c+17ULL*j;auto pick=[&](int n){return int(draw(s)%n);};set<P> edges;for(int i=0;i<N;i++)edges.insert(canonical(i,(i+1)%N));while(edges.size()<54){int a=pick(N),b=pick(N);if(a!=b)edges.insert(canonical(a,b));}vector<P> cat;while(cat.size()<16){int a=pick(N),b=pick(N);P e=canonical(a,b);if(a!=b&&find(cat.begin(),cat.end(),e)==cat.end())cat.push_back(e);}Layout l;l.edges.assign(edges.begin(),edges.end());int bank=pick(2);draw(s);draw(s);for(int t=0;t<T;t++){int off=f==1&&t>=12?8:0;P a=cat[off+pick(8)],b=cat[off+pick(8)];l.tasks[0][t]=bank==0?a:b;l.tasks[1][t]=bank==0?b:a;bank^=pick(2);for(int k=0;k<57;k++)draw(s);}return l;}
using Partition=array<unsigned char,N>;
Partition joined(Partition a,P e){int x=a[e.first],y=a[e.second];if(x>y)swap(x,y);for(auto &v:a)if(v==y)v=x;return a;}
struct Cost{array<int,T+1> begin{},one{};array<U,2> mask{};};
struct Solver{
 const Layout&l;unordered_map<string,unique_ptr<Cost>> cache;uint64_t states=0;
 Solver(const Layout&a):l(a){}
 U covered(const Partition&p,int bank){U m=0;for(int t=0;t<T;t++){auto e=l.tasks[bank][t];if(p[e.first]==p[e.second])m|=1U<<t;}return m;}
 int risk(U m,int t){return (m>>t)&1?0:5;}
 int free_cost(U m,int t){return 5*(T-t-__builtin_popcount(m>>t));}
 int scale(int k){return 1<<(2*k);}
 const Cost& solve(Partition p,int k){string key(p.begin(),p.end());key+=char(k);auto it=cache.find(key);if(it!=cache.end())return *it->second;assert(k>=1);states++;auto node=make_unique<Cost>();for(int a=0;a<2;a++)node->mask[a]=covered(p,a);
  if(k==1){array<int,T> best;best.fill(1<<30);for(P e:l.edges){auto q=joined(p,e);U m=covered(q,0);for(int t=0;t<T;t++)best[t]=min(best[t],free_cost(m,t));}for(int t=T-1;t>=0;t--){int stop=4*risk(node->mask[1],t)+node->begin[t+1];int query=8+free_cost(node->mask[0],t)+3*best[t];node->begin[t]=node->one[t]=min(stop,query);}}
  else{
   // Cost for ordinary attempts, or an immediate repeat of the previous query.
   // Child values scaled by 4^(remaining attempts); use integer arithmetic only.
   const auto&fail=solve(p,k-1);array<const Cost*,E> yes{},after_retry{};array<U,E> retry_mask{};int d=scale(k),d1=scale(k-1),d2=scale(k-2);
   for(int e=0;e<E;e++){auto q=joined(p,l.edges[e]);yes[e]=&solve(q,k-1);if(k>2)after_retry[e]=&solve(q,k-2);retry_mask[e]=covered(q,(k-2)%2);}
   for(int t=T-1;t>=0;t--){int stop=d*risk(node->mask[k%2],t)+node->begin[t+1];int best1=stop,best2=stop;int stopfail=d1*risk(fail.mask[(k-1)%2],t)+fail.begin[t+1];for(int e=0;e<E;e++){const auto&success=*yes[e];int stopsuccess=d1*risk(success.mask[(k-1)%2],t)+success.begin[t+1];int direct=2*d+stopfail+3*stopsuccess;best1=min(best1,direct);int r=k==2?free_cost(retry_mask[e],t):d2*risk(retry_mask[e],t)+after_retry[e]->begin[t+1];int guaranteed=2*d1+4*r;int two=2*d+min(guaranteed,fail.one[t])+3*min(guaranteed,success.one[t]);best2=min(best2,two);}node->one[t]=best1;node->begin[t]=best2;}
  }
  auto ptr=node.get();cache.emplace(key,move(node));return *ptr;
 }
 double run(){Partition p;for(int a=0;a<N;a++)p[a]=a;return solve(p,4).begin[0]/256.;}
};
int main(int argc,char**argv){if(argc!=3)return 2;int f=stoi(argv[1]);ifstream in(argv[2]);int ff,c,j;double a,b,d,e,paid,loss,wrong,conditional,states,calls,proposals;uint64_t count=0;int cases=0;while(in>>ff>>c>>j>>a>>b>>d>>e>>paid>>loss>>wrong>>conditional>>states>>calls>>proposals){assert(f==ff);auto l=generate(f,c,j);Solver s(l);double opt=s.run();if(opt!=a){cerr<<"mismatch "<<f<<' '<<c<<' '<<j<<' '<<opt<<' '<<a<<endl;return 1;}count+=s.states;cases++;if(cases%8==0)cerr<<"independent family "<<f<<" "<<cases<<"/64\n";}assert(cases==64);cout<<"{\"status\":\"PASS_INDEPENDENT_EXACT_BELLMAN\",\"family\":"<<f<<",\"layouts\":"<<cases<<",\"integer_dp_states\":"<<count<<"}\n";}
