#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
// generic exact Z(n,k) by bitset union; args n k
int main(int argc,char**argv){
  int n=atoi(argv[1]), k=atoi(argv[2]);
  int N=n*n; int nk=0; uint32_t *Sk=malloc(300000*4);
  for(uint32_t m=0;m<(1u<<N);m++) if(__builtin_popcount(m)==k) Sk[nk++]=(uint32_t)m;
  int W=(nk+63)/64;
  int nA=0; uint32_t *Am=malloc(40000*4), *Bm=malloc(40000*4); int *Qm=malloc(40000*4);
  for(uint32_t m=0;m<(1u<<N);m++){
    int a=__builtin_popcount(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/n,y=i%n; deg[x*n+y]++; deg[((x+1)%n)*n+y]++; deg[x*n+((y+1)%n)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=m; Qm[nA]=q; Bm[nA]=B; nA++; }
  }
  printf("n=%d k=%d nk=%d nA=%d\n",n,k,nk,nA);
  uint64_t *T=malloc((size_t)nA*(k+2)*W*8);
  uint64_t *acc=malloc((size_t)W*8);
  for(int i=0;i<nA;i++){
    uint64_t *base=T+(size_t)i*(k+2)*W; memset(base,0,(size_t)(k+2)*W*8);
    for(int j2=0;j2<nk;j2++){ int c=__builtin_popcount(Sk[j2]&Am[i]); for(int j=c;j<=k;j++) base[(size_t)j*W+(j2>>6)]|=1ULL<<(j2&63); }
  }
  long long total=0;
  for(int j2=0;j2<nk;j2++){
    uint32_t s=Sk[j2]; memset(acc,0,(size_t)W*8); int all=0;
    for(int i=0;i<nA;i++){
      int j=__builtin_popcount(s&Bm[i])-Qm[i]-1;
      if(j<0) continue;
      if(j>=k){ all=1; break; }
      uint64_t *src=T+((size_t)i*(k+2)+j)*W;
      for(int w=0;w<W;w++) acc[w]|=src[w];
    }
    if(all){ total+=nk; continue; }
    long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(acc[w]);
    total+=c;
  }
  printf("Z(%d,%d) = %lld\n",n,k,total);
  return 0;
}
