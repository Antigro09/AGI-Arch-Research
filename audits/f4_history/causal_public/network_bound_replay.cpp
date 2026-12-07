// Independent public C graph-bound verifier. C++17. No include from planner.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;using U=uint32_t;constexpr int N=18,T=24;using P=pair<int,int>;
uint64_t next(uint64_t &state){state+=0x9e3779b97f4a7c15ULL;uint64_t x=state;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
P pp(int a,int b){return minmax(a,b);}
struct Layout{vector<P> e;array<array<U,N>,N> mask{};};
Layout generate(int f,int c,int j){uint64_t s=0x13f4c3a05ULL+1000003ULL*f+1009ULL*c+17ULL*j;auto pick=[&](int n){return int(next(s)%n);};set<P> edges;for(int i=0;i<N;i++)edges.insert(pp(i,(i+1)%N));while(edges.size()<54){int a=pick(N),b=pick(N);if(a!=b)edges.insert(pp(a,b));}vector<P> cat;while(cat.size()<16){int a=pick(N),b=pick(N);P e=pp(a,b);if(a!=b&&find(cat.begin(),cat.end(),e)==cat.end())cat.push_back(e);}Layout l;l.e.assign(edges.begin(),edges.end());next(s);next(s);next(s);for(int t=0;t<T;t++){int off=f==1&&t>=12?8:0;for(int p=0;p<2;p++){auto [a,b]=cat[off+pick(8)];l.mask[a][b]|=1U<<t;l.mask[b][a]|=1U<<t;}for(int k=0;k<58;k++)next(s);}return l;}
// Rebuild graph closure FROM SCRATCH for every chosen subset (including cycles).
// Pair coverage derived by explicit component labels, not incremental cross-component masks.
void evaluate(const Layout&l,const array<int,4>&chosen,int k,int &mincost,int &maxcov){array<int,N> id;for(int v=0;v<N;v++)id[v]=v;array<int,8> touched;int m=0;for(int i=0;i<k;i++){auto[a,b]=l.e[chosen[i]];if(find(touched.begin(),touched.begin()+m,a)==touched.begin()+m)touched[m++]=a;if(find(touched.begin(),touched.begin()+m,b)==touched.begin()+m)touched[m++]=b;int u=id[a],v=id[b];for(int x=0;x<N;x++)if(id[x]==u)id[x]=v;}U mask=0;for(int i=0;i<m;i++)for(int j=0;j<i;j++)if(id[touched[i]]==id[touched[j]])mask|=l.mask[touched[i]][touched[j]];int cov=__builtin_popcount(mask);mincost=min(mincost,2*k+5*(T-cov));maxcov=max(maxcov,cov);}
void visit(const Layout&l,array<int,4>&chosen,int k,int start,int&cost,int&cov,uint64_t&n){evaluate(l,chosen,k,cost,cov);n++;if(k==4)return;for(int i=start;i<54;i++){chosen[k]=i;visit(l,chosen,k+1,i+1,cost,cov,n);}}
int main(int argc,char**argv){if(argc!=2)return 2;uint64_t count=0;int cases=0;for(int f=0;f<3;f++){ifstream in(string(argv[1])+"/bounds_"+to_string(f)+".tsv");int ff,c,j,expected,covered,unused;while(in>>ff>>c>>j>>expected>>covered>>unused){assert(ff==f);auto l=generate(f,c,j);int cost=120,cov=0;array<int,4> chosen{};visit(l,chosen,0,0,cost,cov,count);if(cost!=expected||cov!=covered){cerr<<f<<" "<<c<<" "<<j<<" "<<cost<<" "<<expected<<" "<<cov<<" "<<covered<<endl;return 1;}cases++;}}assert(cases==192);cout<<"{\"status\":\"PASS_INDEPENDENT_GRAPH_BOUND_ENUMERATION\",\"layouts\":"<<cases<<",\"subsets_including_cycles\":"<<count<<"}\n";}
