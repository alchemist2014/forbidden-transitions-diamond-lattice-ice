#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
int main(){
  int N=25,k=7; static uint32_t Am[300000],Bm[300000]; static int Qm[300000]; int nA=0;
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=B; Qm[nA]=q; nA++; }
  }
  srand(5);
  for(int it=0; it<3; it++){
    uint32_t s=0; while(__builtin_popcount(s)<k) s|=1u<<(rand()%25);
    if(__builtin_popcount(s)!=k) continue;
    static int act[300000]; int na=0;
    for(int i=0;i<nA;i++){ int j=__builtin_popcount(s&Bm[i])-Qm[i]-1; if(j>=0) act[na++]=i; }
    int und=0;
    for(int x=0;x<na;x++){
      int i=act[x]; int j=__builtin_popcount(s&Bm[i])-Qm[i]-1; int dom=0;
      for(int y=0;y<na;y++){ if(y==x) continue; int i2=act[y]; int j2=__builtin_popcount(s&Bm[i2])-Qm[i2]-1;
        if((Am[i2]&Am[i])==Am[i2] && j2>=j && (Am[i2]!=Am[i] || j2>j)){ dom=1; break; }
      }
      if(!dom) und++;
    }
    printf("it %d: active %d undominated %d\n",it,na,und);
  }
  return 0;}
