#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(){int n=5,N=25;
 long long cnt[7]={0};
 for(uint64_t m=0;m<(1ULL<<N);m++){
  int a=__builtin_popcountll(m);
  if(a>19) continue;
  int deg[25]={0};
  for(int i=0;i<N;i++) if((m>>i)&1){int x=i/n,y=i%n; deg[x*n+y]++; deg[((x+1)%n)*n+y]++; deg[x*n+((y+1)%n)]++;}
  int d=0,b=0; for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2)b++;}
  int q=a-d;
  if(q<=5 && b>q && b>=6) cnt[q]++;
 }
 for(int q=0;q<=5;q++) printf("q=%d %lld\n",q,cnt[q]);
 return 0;}
