#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
static int N=25;
static uint32_t *S6; static int n6=177100, W;
static void gen6(uint32_t *out){ int c=0; for(int a=0;a<20;a++)for(int b=a+1;b<21;b++)for(int c2=b+1;c2<22;c2++)
  for(int d=c2+1;d<23;d++)for(int e=d+1;e<24;e++)for(int f=e+1;f<25;f++) out[c++]=(1u<<a)|(1u<<b)|(1u<<c2)|(1u<<d)|(1u<<e)|(1u<<f); }
int main(){
  S6=malloc(200000*4); gen6(S6); W=(n6+63)/64;
  int cap=30000; uint32_t *Bm=malloc(cap*4), *Am=malloc(cap*4); int *Q=malloc(cap*4); int nA=0;
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
    int d=0,b=0; uint32_t Bx=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; Bx|=1u<<i;} }
    int q=a-d; int mn=b<6?b:6; int ov=6+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=Bx; Q[nA]=q; nA++; }
  }
  // dedupe B
  uint32_t *U=malloc(cap*4); int *Uq=malloc(cap*4); int nU=0;
  for(int i=0;i<nA;i++){
    int f=-1; for(int j=0;j<nU;j++) if(U[j]==Bm[i]){f=j;break;}
    if(f<0){ U[nU]=Bm[i]; Uq[nU]=Q[i]; nU++; } else if(Q[i]<Uq[f]) Uq[f]=Q[i];
  }
  printf("nA=%d distinct B=%d\n",nA,nU); fflush(stdout);
  size_t TB=(size_t)nU*7*W; uint64_t *T=malloc(TB*8);
  printf("alloc %.2f GB\n",(double)TB*8/1e9); fflush(stdout);
  double t0=omp_get_wtime();
  #pragma omp parallel for schedule(dynamic,8)
  for(int i=0;i<nU;i++){
    uint64_t *base=T+(size_t)i*7*W; memset(base,0,(size_t)7*W*8);
    uint32_t B=U[i];
    for(int k=0;k<n6;k++){ int c=__builtin_popcount(S6[k]&B); for(int m=1;m<=6;m++) if(c>=m) base[(size_t)m*W+(k>>6)] |= 1ULL<<(k&63); }
  }
  printf("built %.1f s\n",omp_get_wtime()-t0); fflush(stdout);
  // index of B for each A
  int *idx=malloc(nA*4);
  for(int i=0;i<nA;i++){ for(int j=0;j<nU;j++) if(U[j]==Bm[i]){ idx[i]=j; break; } }
  long long total=0; double t1=omp_get_wtime();
  #pragma omp parallel
  {
    uint64_t *acc=malloc((size_t)W*8); long long loc=0;
    #pragma omp for schedule(dynamic,32)
    for(int k=0;k<n6;k++){
      uint32_t t=S6[k]; memset(acc,0,(size_t)W*8);
      for(int i=0;i<nA;i++){
        int m=Q[i]+__builtin_popcount(t&Am[i])+1;
        if(m>6) continue;
        uint64_t *src=T+((size_t)idx[i]*7+m)*W;
        for(int w=0;w<W;w++) acc[w]|=src[w];
      }
      long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(acc[w]);
      loc+=c;
    }
    #pragma omp atomic
    total+=loc; free(acc);
  }
  printf("Z(5,6) via t-loop = %lld  (%.1f s)\n",total,omp_get_wtime()-t1);
  return 0;
}
