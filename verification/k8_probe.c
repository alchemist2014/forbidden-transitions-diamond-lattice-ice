#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(){int N=25,k=8; long long nA=0;
 static uint32_t Bm[2000000]; static int Qm[2000000];
 for(uint64_t m=0;m<(1ULL<<25);m++){
  int a=__builtin_popcountll(m); int deg[25]={0};
  for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
  int d=0,b=0; uint32_t B=0;
  for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
  int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
  if(mn-ov-q>0){ if(nA<2000000){Bm[nA]=B; Qm[nA]=q;} nA++; }
 }
 printf("nA(k=8)=%lld\n",nA);
 srand(3); long long tot=0; int cnt=0;
 for(int it=0; it<100; it++){
  uint32_t s=0; while(__builtin_popcount(s)<k){ int r=rand()%25; s|=1u<<r; }
  if(__builtin_popcount(s)!=k) continue;
  int act=0;
  for(long long i=0;i<nA && i<2000000;i++){ int j=__builtin_popcount(s&Bm[i])-Qm[i]-1; if(j>=0) act++; }
  tot+=act; cnt++;
 }
 printf("avg active (sampled over first 2M A): %.1f\n",(double)tot/cnt);
 return 0;}
