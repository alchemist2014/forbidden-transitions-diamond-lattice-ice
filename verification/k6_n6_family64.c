#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define N 36
#define K 6
static inline int bit(int x,int y){return (x%6)*6+(y%6);}
int main(){
  uint64_t *As=malloc(200000*8), *Bs=malloc(200000*8); int *Qs=malloc(200000*4); int nA=0;
  int boxidx[25]; int bi=0; for(int x=0;x<5;x++)for(int y=0;y<5;y++) boxidx[bi++]=bit(x,y);
  for(uint32_t m=0;m<(1u<<25);m++){
    uint64_t full=0; for(int i=0;i<25;i++) if((m>>i)&1) full|=1ULL<<boxidx[i];
    int a=__builtin_popcountll(full);
    int deg[N]; memset(deg,0,sizeof(deg));
    for(int i=0;i<N;i++) if((full>>i)&1){int x=i/6,y=i%6; deg[bit(x,y)]++; deg[bit(x+1,y)]++; deg[bit(x,y+1)]++;}
    int d=0,b=0; uint64_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1ULL<<i;} }
    int q=a-d;
    if(q<=5 && b>q && q>=0){ As[nA]=full; Bs[nA]=B; Qs[nA]=q; nA++; }
  }
  printf("box shapes: %d\n",nA);
  uint64_t *FA=malloc(4000000*8), *FB=malloc(4000000*8); int *FQ=malloc(4000000*4); int nF=0;
  for(int vx=0;vx<6;vx++) for(int vy=0;vy<6;vy++){
    for(int i=0;i<nA;i++){
      uint64_t A=0,B=0; uint64_t m=As[i], mb=Bs[i];
      for(int j=0;j<N;j++){ if((m>>j)&1){int x=j/6,y=j%6; A|=1ULL<<bit(x+vx,y+vy);} if((mb>>j)&1){int x=j/6,y=j%6; B|=1ULL<<bit(x+vx,y+vy);} }
      int dup=0; for(int t=0;t<nF;t++) if(FA[t]==A){ dup=1; break; }
      if(!dup){ FA[nF]=A; FB[nF]=B; FQ[nF]=Qs[i]; nF++; }
    }
  }
  printf("family after translate+dedupe: %d\n",nF);
  FILE *f=fopen("k6_n6_family64.txt","w");
  for(int i=0;i<nF;i++) fprintf(f,"%llu %llu %d\n",(unsigned long long)FA[i],(unsigned long long)FB[i],FQ[i]);
  fclose(f);
  return 0;
}
