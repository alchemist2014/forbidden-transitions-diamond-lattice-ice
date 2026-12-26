#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(){int N=25,k=9; static uint32_t *Am,*Bm; static int *Qm;
 Am=malloc(6000000*4); Bm=malloc(6000000*4); Qm=malloc(6000000*4); int nA=0;
 for(uint64_t m=0;m<(1ULL<<25);m++){
  int a=__builtin_popcountll(m); int deg[25]={0};
  for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
  int d=0,b=0; uint32_t B=0;
  for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
  int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
  if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=B; Qm[nA]=q; nA++; }
 }
 printf("nA=%d\n",nA);
 unsigned long long st=98765; int Ns=5000, viol=0;
 for(int it=0; it<Ns; it++){
  uint32_t s=0,t=0;
  while(__builtin_popcount(s)<k){ st=st*6364136223846793005ULL+1442695040888963407ULL; int ix=(st>>33)%25; s|=1u<<ix; }
  while(__builtin_popcount(t)<k){ st=st*6364136223846793005ULL+1442695040888963407ULL; int ix=(st>>33)%25; t|=1u<<ix; }
  int v=0;
  for(int i=0;i<nA;i++){ if(__builtin_popcount(s&Bm[i])-__builtin_popcount(t&Am[i])-Qm[i]>0){v=1;break;} }
  viol+=v;
 }
 printf("violated %d / %d = %.4f (exact %.4f)\n",viol,Ns,(double)viol/Ns,303651970900.0/(2042975.0*2042975.0));
 return 0;}
