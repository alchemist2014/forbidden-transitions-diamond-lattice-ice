#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
int main(){
  int N=16; int n6=0; uint32_t S6[20000];
  for(uint32_t m=0;m<(1u<<16);m++) if(__builtin_popcount(m)==6) S6[n6++]=m;
  int W=(n6+63)/64;
  printf("n6=%d W=%d\n",n6,W);
  // qualifying A at n=4
  int nA=0; uint32_t Am[70000]; int Qm[70000]; uint32_t Bm[70000];
  for(uint32_t m=0;m<(1u<<16);m++){
    int a=__builtin_popcount(m); int deg[16]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/4,y=i%4; deg[x*4+y]++; deg[((x+1)%4)*4+y]++; deg[x*4+((y+1)%4)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<6?b:6; int ov=6+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=m; Qm[nA]=q; Bm[nA]=B; nA++; }
  }
  printf("nA=%d\n",nA);
  long long total=0;
  uint64_t *acc=malloc((size_t)W*8);
  uint64_t *T=malloc((size_t)nA*7*W*8);
  printf("alloc %.2f GB\n",(double)nA*7*W*8/1e9);
  for(int i=0;i<nA;i++){
    uint64_t *base=T+(size_t)i*7*W; memset(base,0,(size_t)7*W*8);
    for(int k=0;k<n6;k++){ int c=__builtin_popcount(S6[k]&Am[i]); for(int j=c;j<7;j++) base[(size_t)j*W+(k>>6)]|=1ULL<<(k&63); }
  }
  for(int k=0;k<n6;k++){
    uint32_t s=S6[k]; memset(acc,0,(size_t)W*8); int all=0;
    for(int i=0;i<nA;i++){
      int j=__builtin_popcount(s&Bm[i])-Qm[i]-1;
      if(j<0) continue;
      if(j>=6){ all=1; break; }
      uint64_t *src=T+((size_t)i*7+j)*W;
      for(int w=0;w<W;w++) acc[w]|=src[w];
    }
    if(all){ total+=n6; continue; }
    long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(acc[w]);
    total+=c;
  }
  printf("Z(4,6) exact = %lld\n",total);
  return 0;
}
