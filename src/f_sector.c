#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int N,n;
static inline int pop(uint64_t x){return __builtin_popcountll(x);}
int main(int argc,char**argv){
  n=atoi(argv[1]); N=n*n;
  uint64_t total=1ULL<<N;
  long long bestq=100, countqual=0; int found=0;
  for(uint64_t m=0;m<total;m++){
    int a=pop(m);
    if (a==0) continue;
    // build rotX (x+1) and rotY (y+1) relative indexing: right vertex (u,v) has neighbours (u,v),(u-1,v),(u,v-1)
    uint64_t rx=0, ry=0;
    for(int x=0;x<n;x++)for(int y=0;y<n;y++){
      int i=x*n+y;
      if((m>>i)&1){
        int xu=(x+1)%n, yu=y;   // contributes to R(x,y)?? define rot: neighbours of R(u,v) are L(u,v),L(u-1,v),L(u,v-1)
        rx |= 1ULL<<(((x+1)%n)*n + y);  // (u-1,v)->(u,v) shift : L(x,y) is neighbour of R(x,y),R(x+1,y),R(x,y+1)
        ry |= 1ULL<<(x*n + ((y+1)%n));
      }
    }
    uint64_t full = m & rx & ry;
    int d=pop(full);
    int q=a-d;
    if(q>3) continue;
    uint64_t ge2 = (m&rx)|(m&ry)|(rx&ry);
    int b=pop(ge2);
    if(b>q && (N-a)>q){
      countqual++;
      if(q<bestq){bestq=q; found=1;}
    }
  }
  printf("n=%d bestq=%lld qualifying=%lld\n",n,bestq,countqual);
  return 0;
}
