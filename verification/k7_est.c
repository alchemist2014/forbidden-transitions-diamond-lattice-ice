#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <omp.h>
static int N=25,k=7;
int main(){
  static uint32_t Am[300000], Bm[300000]; static int Qm[300000]; int nA=0;
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=B; Qm[nA]=q; nA++; }
  }
  printf("nA=%d\n",nA);
  long long hits=0; int M=20000;
  #pragma omp parallel
  {
    unsigned s1=12345, s2=67890;
    long long lh=0;
    #pragma omp for
    for(int it=0; it<M; it++){
      unsigned r1=s1+it*2654435761u, r2=s2+it*40503u;
      uint32_t s=0,t=0;
      while(__builtin_popcount(s)<k){ r1=r1*1664525u+1013904223u; s|=1u<<(r1>>27); }
      while(__builtin_popcount(t)<k){ r2=r2*1664525u+1013904223u; t|=1u<<(r2>>27); }
      int viol=0;
      for(int i=0;i<nA;i++){
        if(__builtin_popcount(s&Bm[i])-__builtin_popcount(t&Am[i])-Qm[i]>0){ viol=1; break; }
      }
      lh+=viol;
    }
    #pragma omp atomic
    hits+=lh;
  }
  printf("violated fraction %.4f (hits %lld of %d)\n",(double)hits/M,hits,M);
  printf("estimate Z(5,7) ~ %.3e (total pairs 2.31e11)\n",(double)hits/M*480700.0*480700.0);
  return 0;
}
