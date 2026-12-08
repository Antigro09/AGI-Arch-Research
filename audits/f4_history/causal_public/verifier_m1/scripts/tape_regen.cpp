// EXTRA (verifier-authored): print every tape that the archived generate() produces
// on this machine, in the archived tapes.tsv column format, for comparison with the
// saved tapes files. The archived source is included unmodified; its main() is renamed.
#define main archived_main
#include "planner_scaled.hpp"
#undef main
int main(){cout<<setprecision(17);cout<<"family\tlayout\tt\tmask\tconj\tworld\th\tnpack";for(int k=0;k<PK;k++)cout<<"\tp"<<k;for(int k=0;k<2;k++)for(int q=0;q<Q;q++)cout<<"\tz"<<k<<"_"<<q;cout<<'\n';
 for(int f=0;f<3;f++)for(int i=0;i<12;i++)tapelog(generate(f,i),f,i,cout);
 for(int f=0;f<3;f++)for(int i=12;i<64;i++)tapelog(generate(f,i),f,i,cout);
 return 0;}
