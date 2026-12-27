#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
static int N=25,k=10;
static uint32_t *Sk; static int nk=0;
static uint32_t *Am,*Bm; static int *Qm; static int nA=0;
int main(int argc,char**argv){
  int start=atoi(argv[1]), count=atoi(argv[2]);
  Sk=malloc(3300000*4);
  for(uint32_t m=0;m<(1u<<25);m++) if(__builtin_popcount(m)==k) Sk[nk++]=m;
  Am=malloc(11000000*4); Bm=malloc(11000000*4); Qm=malloc(11000000*4);
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=B; Qm[nA]=q; nA++; }
  }
  int W=(nk+63)/64;
  // phase 1: kept-list dominance
  uint32_t *UL=malloc((size_t)count*4000*4); int *UN=malloc(count*4);
  unsigned char *used=calloc(nA,1);
  #pragma omp parallel for schedule(dynamic,1)
  for(int si=0; si<count; si++){
    int q=start+si;
    if(q>=nk){ UN[si]=0; continue; }
    uint32_t s=Sk[q];
    int *act=malloc(2000000*4), *actj=malloc(2000000*4);
    int na=0;
    for(int i=0;i<nA;i++){ int j=__builtin_popcount(s&Bm[i])-Qm[i]-1; if(j>=0){ act[na]=i; actj[na]=j; na++; } }
    // sort by j desc (bucket)
    int *kept=malloc(400000*4), *keptj=malloc(400000*4); int nk2=0;
    for(int jj=k; jj>=0; jj--){
      for(int x=0;x<na;x++){ if(actj[x]!=jj) continue; int i=act[x]; int dom=0;
        for(int y=0;y<nk2;y++){ if((Am[kept[y]]&Am[i])==Am[kept[y]]){ dom=1; break; } }
        if(!dom){ kept[nk2]=i; keptj[nk2]=jj; nk2++; }
      }
    }
    uint32_t *out=UL+(size_t)si*4000; int nu=0;
    for(int y=0;y<nk2 && nu<4000;y++){ out[nu++]=(uint32_t)(kept[y]*16+keptj[y]); used[kept[y]]=1; }
    UN[si]=nu;
    free(act); free(actj); free(kept); free(keptj);
  }
  int BLK=1500;
  uint64_t *T=malloc((size_t)BLK*11*W*8);
  uint64_t *acc=malloc((size_t)count*W*8); memset(acc,0,(size_t)count*W*8);
  int *slotOf=malloc((size_t)nA*4);
  for(int b0=0;b0<nA;b0+=BLK){
    int bn=(nA-b0<BLK)?(nA-b0):BLK;
    int nu=0;
    for(int i=0;i<bn;i++){ if(used[b0+i]){ slotOf[b0+i]=nu++; } else slotOf[b0+i]=-1; }
    if(nu==0) continue;
    #pragma omp parallel for schedule(dynamic,4)
    for(int i=0;i<bn;i++){
      if(!used[b0+i]) continue;
      int sl=slotOf[b0+i];
      uint64_t *base=T+(size_t)sl*11*W; memset(base,0,(size_t)11*W*8);
      uint32_t A=Am[b0+i];
      for(int qq=0;qq<nk;qq++){ int c=__builtin_popcount(Sk[qq]&A); base[(size_t)c*W+(qq>>6)]|=1ULL<<(qq&63); }
      for(int j=1;j<=k;j++){ uint64_t *cur=base+(size_t)j*W, *prv=base+(size_t)(j-1)*W; for(int w=0;w<W;w++) cur[w]|=prv[w]; }
    }
    #pragma omp parallel for schedule(dynamic,4)
    for(int si=0; si<count; si++){
      int q=start+si; if(q>=nk) continue;
      uint32_t *out=UL+(size_t)si*4000; int nu2=UN[si];
      uint64_t *ac=acc+(size_t)si*W;
      for(int t=0;t<nu2;t++){ int i=out[t]>>4, j=out[t]&15;
        if(i<b0||i>=b0+bn) continue;
        int sl=slotOf[i]; if(sl<0) continue;
        uint64_t *src=T+((size_t)sl*11+j)*W;
        for(int w=0;w<W;w++) ac[w]|=src[w];
      }
    }
  }
  long long tot=0;
  for(int si=0;si<count;si++){ int q=start+si; if(q>=nk) continue;
    uint64_t *ac=acc+(size_t)si*W; long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(ac[w]); tot+=c; }
  printf("chunk %d..%d total %lld\n",start,start+count,tot);
  return 0;
}
