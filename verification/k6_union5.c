#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
static int n=5,N=25;
static uint32_t *S6, *T6; static int n6=0;
static void gen6(uint32_t *out){ int c=0; for(int a=0;a<20;a++)for(int b=a+1;b<21;b++)for(int c2=b+1;c2<22;c2++)
  for(int d=c2+1;d<23;d++)for(int e=d+1;e<24;e++)for(int f=e+1;f<25;f++) out[c++]=(1u<<a)|(1u<<b)|(1u<<c2)|(1u<<d)|(1u<<e)|(1u<<f); }
int main(){
  S6=malloc(200000*4); gen6(S6); n6=177100;
  uint32_t *Aarr=malloc(400*4); int nA=0; FILE*f=fopen("k6_min_n5.txt","r"); uint32_t m;
  while(fscanf(f,"%u",&m)==1) Aarr[nA++]=m;
  printf("minimal sets: %d\n",nA);
  size_t cap=400000000; uint64_t*arr=malloc(cap*8); size_t tot=0;
  uint32_t *Ls[7], *Lt[7]; int cs[7], ct[7];
  for(int i=0;i<7;i++){ Ls[i]=malloc(200000*4); Lt[i]=malloc(200000*4); }
  for(int ai=0;ai<nA;ai++){
    uint32_t A=Aarr[ai];
    int a=__builtin_popcount(A);
    int deg[25]={0};
    for(int i=0;i<N;i++) if((A>>i)&1){int x=i/n,y=i%n; deg[x*n+y]++; deg[((x+1)%n)*n+y]++; deg[x*n+((y+1)%n)]++;}
    uint32_t B=0; int d=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2) B|=1u<<i; }
    int q=a-d;
    for(int i=0;i<7;i++){ cs[i]=0; ct[i]=0; }
    for(int i=0;i<n6;i++){ int k=__builtin_popcount(S6[i]&B); Ls[k][cs[k]++]=S6[i];
                            int j=__builtin_popcount(S6[i]&A); Lt[j][ct[j]++]=S6[i]; }
    for(int k=0;k<=6;k++) for(int j=0;j<=6;j++) if(k-j>q){
      for(int x=0;x<cs[k];x++) for(int y=0;y<ct[j];y++){
        arr[tot++]=((uint64_t)Ls[k][x]<<25)|Lt[j][y];
      }
    }
  }
  printf("pairs emitted: %zu\n",tot);
  int cmp(const void*x,const void*y){uint64_t a=*(uint64_t*)x,b=*(uint64_t*)y;return a<b?-1:a>b;}
  qsort(arr,tot,8,cmp);
  size_t u=1; for(size_t i=1;i<tot;i++) if(arr[i]!=arr[i-1]) u++;
  printf("Z(5,6) union size = %zu\n",u);
  return 0;
}
