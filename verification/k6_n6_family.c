#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define N 36
#define K 6
static inline int bit(int x,int y){return (x%6)*6+(y%6);}
int main(){
  // enumerate subsets of box {0..4}x{0..4}
  uint32_t *As=malloc(200000*4); uint32_t *Bs=malloc(200000*4); int *Qs=malloc(200000*4); int nA=0;
  uint32_t boxmask=0; for(int x=0;x<5;x++)for(int y=0;y<5;y++) boxmask|=1u<<bit(x,y);
  int boxidx[25]; int bi=0; for(int x=0;x<5;x++)for(int y=0;y<5;y++) boxidx[bi++]=bit(x,y);
  for(uint32_t m=0;m<(1u<<25);m++){
    uint32_t full=0; for(int i=0;i<25;i++) if((m>>i)&1) full|=1u<<boxidx[i];
    int a=__builtin_popcount(full);
    int deg[N]; memset(deg,0,sizeof(deg));
    for(int i=0;i<N;i++) if((full>>i)&1){int x=i/6,y=i%6; deg[bit(x,y)]++; deg[bit(x+1,y)]++; deg[bit(x,y+1)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d;
    if(q<=5 && b>q && q>=0){ As[nA]=full; Bs[nA]=B; Qs[nA]=q; nA++; }
  }
  printf("box shapes: %d\n",nA);
  // translate and dedupe
  uint32_t *FA=malloc(4000000*4), *FB=malloc(4000000*4); int *FQ=malloc(4000000*4); int nF=0;
  for(int vx=0;vx<6;vx++) for(int vy=0;vy<6;vy++){
    for(int i=0;i<nA;i++){
      uint32_t A=0,B=0; uint32_t m=As[i], mb=Bs[i];
      for(int j=0;j<N;j++){ if((m>>j)&1){int x=j/6,y=j%6; A|=1u<<bit(x+vx,y+vy);} if((mb>>j)&1){int x=j/6,y=j%6; B|=1u<<bit(x+vx,y+vy);} }
      int dup=0; for(int t=0;t<nF;t++) if(FA[t]==A){ dup=1; break; }
      if(!dup){ FA[nF]=A; FB[nF]=B; FQ[nF]=Qs[i]; nF++; }
    }
  }
  printf("family after translate+dedupe: %d\n",nF);
  // sample active counts
  srand(1); long long sumact=0; int mx=0;
  for(int it=0; it<20; it++){
    uint32_t s=0; while(__builtin_popcount(s)<K) s|=1u<<(rand()%N);
    int na=0;
    for(int i=0;i<nF;i++){ int j=__builtin_popcount(s&FB[i])-FQ[i]-1; if(j>=0) na++; }
    sumact+=na; if(na>mx)mx=na;
  }
  printf("sample mean active %lld max %d\n", sumact/20, mx);
  FILE *f=fopen("k6_n6_family.txt","w");
  for(int i=0;i<nF;i++) fprintf(f,"%u %u %d\n",FA[i],FB[i],FQ[i]);
  fclose(f);
  return 0;
}
