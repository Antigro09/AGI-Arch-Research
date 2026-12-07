// Public pilot C, exact stable-law finite-horizon Bellman value.
// Reuses only the public fixture generator and common forecast baseline for comparison.
// No holdout. All successful queries add parity connectivity; labels cannot affect
// optimal future information value in the uniform stationary parity class.
#define main original_network_main
#include "network_pilot.cpp"
#undef main
#include <unordered_map>
#include <memory>
#include <iomanip>
struct Node{array<double,T+1> v{},w{};};
struct Exact{
 const Public&z;Masks mask[2]{};unordered_map<uint64_t,unique_ptr<Node>> memo;uint64_t evaluations=0;
 Exact(const Public& p):z(p){int bank=z.bank;for(int t=0;t<T;t++){for(int k=0;k<2;k++){auto e=z.tasks[t][bank^k];mask[k][e.first][e.second]|=1U<<t;mask[k][e.second][e.first]|=1U<<t;}bank^=z.flip[t];}}
 using Key=uint32_t;
 static vector<int> decode(Key s){vector<int> e;while(s){e.push_back((s&63)-1);s>>=6;}return e;}
 static Key encode(vector<int> e){sort(e.begin(),e.end());Key s=0;for(auto it=e.rbegin();it!=e.rend();it++)s=(s<<6)|(*it+1);return s;}
 Groups groups(Key s){Groups g;for(int q:decode(s))g.join(z.edges[q]);return g;}
 Key add(Key s,int q,const Groups&g){if(g.connected(z.edges[q]))return s;auto e=decode(s);e.push_back(q);return encode(e);}
 double rem(U m,int t){return 5*(T-t-__builtin_popcount(m>>t));}
 double r(U m,int t){return (m>>t)&1?0:5;}
 const Node& solve(int k,Key s){
  uint64_t key=(uint64_t(k)<<32)|s;auto it=memo.find(key);if(it!=memo.end())return *it->second;
  assert(k>=1&&k<=4);evaluations++;auto node=make_unique<Node>();auto g=groups(s);U cov[2]={existing(g,mask[0]),existing(g,mask[1])};
  if(k==1){ // only one attempt left; n=0/1 distinction matters solely for retry.
   array<int,T> best{};for(int q=0;q<E;q++){Groups h=g;U m=cov[0]|newly(h,z.edges[q],mask[0]);for(int t=0;t<T;t++)best[t]=max(best[t],__builtin_popcount(m>>t));}
   for(int t=T-1;t>=0;t--){double term=r(cov[1],t)+node->v[t+1];double probe=2+.25*rem(cov[0],t)+.75*5*(T-t-best[t]);node->v[t]=node->w[t]=min(term,probe);}
  }else{
   const Node&same=solve(k-1,s);array<const Node*,E> child{},retry{};array<U,E> childcover{},retrycover{};
   for(int q=0;q<E;q++){
    Key sk=add(s,q,g);child[q]=&solve(k-1,sk);Groups h=g;childcover[q]=cov[(k-1)&1]|newly(h,z.edges[q],mask[(k-1)&1]);
    if(k>=3){retry[q]=&solve(k-2,sk);retrycover[q]=existing(h,mask[(k-2)&1]);}
    else retrycover[q]=existing(h,mask[0]);
   }
   for(int t=T-1;t>=0;t--){
    double term=r(cov[k&1],t)+node->v[t+1];double ordinary=term,full=term;
    double failterm=r(cov[(k-1)&1],t)+same.v[t+1];
    for(int q=0;q<E;q++){
     const auto&c=*child[q];double succterm=r(childcover[q],t)+c.v[t+1];
     ordinary=min(ordinary,2+.25*failterm+.75*succterm);
     // Second attempt repeats q and thus has guaranteed delivery; both outcome
     // branches have identical joined partition if the retry is taken.
     double retry_cost=2+(k==2?rem(retrycover[q],t):r(retrycover[q],t)+retry[q]->v[t+1]);
     full=min(full,2+.25*min(same.w[t],retry_cost)+.75*min(c.w[t],retry_cost));
    }
    node->v[t]=full;node->w[t]=ordinary;
   }
  }
  auto *ptr=node.get();memo.emplace(key,move(node));return *ptr;
 }
 double optimum(){return solve(4,0).v[0];}
 // Reproduce exact solver as a policy on an actual public episode, using observed
 // erasures only, no hidden signs or future channel outcomes. Verify value recursion.
 int select(int k,Key s,int t,int n,int seen){if(k==0||n>=2)return -1;auto g=groups(s);U cov=existing(g,mask[k&1]);const auto&node=solve(k,s);double best=r(cov,t)+node.v[t+1];int pick=-1;
  for(int q=0;q<E;q++){
   Key sk=add(s,q,g);auto h=groups(sk);int kk=k-1;
   double v=0;
   if(kk==0){double a=rem(existing(g,mask[0]),t),b=rem(existing(h,mask[0]),t);double er=(n==1&&q==seen)?0:.25;v=2+er*a+(1-er)*b;}
   else if(n==1){auto a=existing(g,mask[kk&1]),b=existing(h,mask[kk&1]);double er=q==seen?0:.25;v=2+er*(r(a,t)+solve(kk,s).v[t+1])+(1-er)*(r(b,t)+solve(kk,sk).v[t+1]);}
   else{const auto&no=solve(kk,s);const auto&yes=solve(kk,sk);int k2=k-2;auto m=existing(h,mask[k2&1]);double retry=2+(k2==0?rem(m,t):r(m,t)+solve(k2,sk).v[t+1]);v=2+.25*min(no.w[t],retry)+.75*min(yes.w[t],retry);}
   if(v<best-EPS){best=v;pick=q;}
  }
  if(n==0)assert(abs(best-node.v[t])<1e-9);else{auto h=groups(add(s,seen,g));int kk=k-1;auto m=existing(h,mask[kk&1]);double retry=2+(kk==0?rem(m,t):r(m,t)+solve(kk,add(s,seen,g)).v[t+1]);assert(abs(best-min(node.w[t],retry))<1e-9);}return pick;
 }
};
// Exact expected value of a stationary forecast policy; its query choices depend
// on connectivity, not sign. Enumerate every legal erasure branch. Zero-label
// representative worlds have the same query decisions and terminal expected regret.
struct ExpectedPolicy{
 const Public&z;string arm;uint64_t calls=0,proposals=0;ExpectedPolicy(const Public&p,string a):z(p),arm(move(a)){}
 double go(int t,int p,int bal,int n,int seen,const Bel&b){calls++;if(t==T)return 0;int q=-1;if(bal>=2&&n<2){int cap=arm=="beam"?1800:arm=="greedy"?600:1200;Planner pp(z,b,0,t,p,bal,n,seen,cap);q=pp.choose(arm);proposals+=pp.used;}
  if(q<0)return risk(b,z.tasks[t][p])+go(t+1,p^z.flip[t],bal,0,-1,b);
  double er=q==seen?0:.25;auto [prob,post]=update(b,z.edges[q],0);assert(prob>0);
  return 2+(er>0?er*go(t,p^1,bal-2,n+1,q,b):0)+(1-er)*go(t,p^1,bal-2,n+1,q,post);
 }
};
int main(int argc,char**argv){if(argc!=4){cerr<<"usage: network_exact OUTPUT FAMILY MAX_LAYOUTS\n";return 2;}int f=stoi(argv[2]),limit=stoi(argv[3]);assert(f==0||f==1);ofstream out(argv[1]);out<<setprecision(16);int done=0;for(int c=0;c<4;c++)for(int j=0;j<16;j++){
 if(done>=limit)return 0;
 auto z=generate(f,c,j);Exact ex(z.pub);double opt=ex.optimum();ExpectedPolicy beam(z.pub,"beam"),greedy(z.pub,"greedy"),candidate(z.pub,"candidate");double vb=beam.go(0,z.pub.bank,B,0,-1,initial()),vg=greedy.go(0,z.pub.bank,B,0,-1,initial()),vc=candidate.go(0,z.pub.bank,B,0,-1,initial());assert(opt<=min({vb,vg,vc})+EPS);
 // Execute exact policy on the original public channel and score its own trajectory.
 int k=4,p=z.pub.bank,paid=0,loss=0,wrong=0;Exact::Key s=0;Bel b=initial();double cond=0;for(int t=0;t<T;t++){
  int n=0,seen=-1;while(k>0&&n<2){int q=ex.select(k,s,t,n,seen);if(q<0)break;bool er=seen!=q&&z.priv.erase[t][q];if(!er){auto g=ex.groups(s);s=ex.add(s,q,g);auto [mass,post]=update(b,z.pub.edges[q],truth(z.priv.law[t],z.pub.edges[q]));assert(mass>0);b=move(post);}k--;paid+=2;cond+=2;p^=1;n++;seen=q;}
  int a=act(b,z.pub.tasks[t][p]),truebit=truth(z.priv.law[t],z.pub.tasks[t][p]);int r=a==1+truebit?0:10;loss+=r;wrong+=r>0;cond+=risk(b,z.pub.tasks[t][p]);p^=z.pub.flip[t];}
 out<<f<<'\t'<<c<<'\t'<<j<<'\t'<<opt<<'\t'<<vb<<'\t'<<vg<<'\t'<<vc<<'\t'<<paid<<'\t'<<loss<<'\t'<<wrong<<'\t'<<cond<<'\t'<<ex.evaluations<<'\t'<<beam.calls<<'\t'<<beam.proposals<<'\n';out.flush();done++;if(done%4==0)cerr<<"family "<<f<<" done "<<done<<"/"<<limit<<"\n";
 }return 0;}
