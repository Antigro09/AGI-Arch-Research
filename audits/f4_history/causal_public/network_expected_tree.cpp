// Expected-branch receipts for stable-law public beam, greedy, and candidate policies.
#define main original_network_main
#include "network_pilot.cpp"
#undef main
#include <iomanip>
struct TraceTree {
 const Public&z;int f,c,j,ai;string arm;ostream&out;int id=0;
 TraceTree(const Public&p,int ff,int cc,int jj,int aa,string a,ostream&o):z(p),f(ff),c(cc),j(jj),ai(aa),arm(move(a)),out(o){}
 double go(int t,int p,int bal,int n,int seen,const Bel&b,int parent=-1,int edge=-1){
  if(t==T)return 0;
  int here=id++,q=-1;
  if(bal>=2&&n<2){Planner plan(z,b,0,t,p,bal,n,seen,arm=="beam"?1800:arm=="greedy"?600:1200);q=plan.choose(arm);}
  double r=risk(b,z.tasks[t][p]);
  out<<f<<'\t'<<c<<'\t'<<j<<'\t'<<ai<<'\t'<<here<<'\t'<<parent<<'\t'<<edge<<'\t'<<t<<'\t'<<p<<'\t'<<bal<<'\t'<<n<<'\t'<<seen<<'\t'<<q<<'\t'<<r<<'\n';
  if(q<0)return r+go(t+1,p^z.flip[t],bal,0,-1,b,here,2);
  double er=q==seen?0:.25;auto [prob,post]=update(b,z.edges[q],0);assert(prob>0);
  double a=er>0?go(t,p^1,bal-2,n+1,q,b,here,0):0,bv=go(t,p^1,bal-2,n+1,q,post,here,1);
  return 2+er*a+(1-er)*bv;
 }
};
int main(int argc,char**argv){if(argc!=3)return 2;int f=stoi(argv[1]);assert(f==0||f==1);ofstream out(argv[2]);out<<setprecision(16);for(int c=0;c<4;c++)for(int j=0;j<16;j++){auto z=generate(f,c,j);for(int i=0;i<3;i++){TraceTree tree(z.pub,f,c,j,i,vector<string>{"beam","greedy","candidate"}[i],out);tree.go(0,z.pub.bank,8,0,-1,initial());}}return 0;}
