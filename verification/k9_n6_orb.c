#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#define N 36
#define K 9
static uint64_t *Sk; static int nk=0;
static int *WT;
static uint64_t *RSk; static int NR=0;
static uint64_t *FA,*FB; static int *FQ; static int nF=0;
int main(int argc,char**argv){
  int lo=atoi(argv[1]), hi=atoi(argv[2]);
  // enumerate 6-subsets of 36
  Sk=malloc(95000000ULL*8);
  uint64_t v=(1ULL<<K)-1, lim=(1ULL<<N);
  while(v<lim){ Sk[nk++]=(uint64_t)v; uint64_t c=v&-v, r=v+c; v=(((r^v)>>2)/c)|r; }
  printf("nk=%d\n",nk); fflush(stdout);
  {
    static int TR[36][36];
    for(int v=0;v<36;v++){ int vx=v/6, vy=v%6;
      for(int i=0;i<36;i++){ int x=i/6,y=i%6; TR[v][i]=((x+vx)%6)*6+((y+vy)%6); } }
    uint64_t *R=malloc(3000000*8); int *Wt=malloc(3000000*4); int nr=0;
    for(int q=0;q<nk;q++){
      uint64_t m=Sk[q]; uint64_t mn=m; int stab=0;
      for(int v=0;v<36;v++){
        uint64_t t=0; uint64_t mm=m;
        while(mm){ int i=__builtin_ctzll(mm); mm&=mm-1; t|=1ULL<<TR[v][i]; }
        if(t<mn) mn=t;
        if(t==m) stab++;
      }
      if(mn==m){ R[nr]=m; Wt[nr]=36/stab; nr++; }
    }
    long long ws=0; for(int i=0;i<nr;i++) ws+=Wt[i];
    printf("orbits=%d weight_sum=%lld\n",nr,ws); fflush(stdout);
    RSk=R; NR=nr;
    WT=malloc((size_t)nr*4); memcpy(WT,Wt,(size_t)nr*4);
  }
  // read family
  FILE *f=fopen("k9_family_pruned.txt","r");
  FA=malloc(1600000*8); FB=malloc(1600000*8); FQ=malloc(1600000*4);
  unsigned long long aa,bb; int q;
  while(fscanf(f,"%llu %llu %d",&aa,&bb,&q)==3){ FA[nF]=aa; FB[nF]=bb; FQ[nF]=q; nF++; }
  fclose(f); printf("family %d\n",nF); fflush(stdout);

  if(hi>NR) hi=NR;
  int CS=atoi(argv[3]);
  long long grand=0;
  for(int c0=lo;c0<hi;c0+=CS){
    int c1=c0+CS; if(c1>hi) c1=hi;
    int nS=c1-c0;
    int W=(nk+63)/64;
    int CAP=1000;
    uint32_t *UL=malloc((size_t)nS*CAP*4); int *UN=malloc((size_t)nS*4);
    int hitcap=0, maxnu=0;
    #pragma omp parallel for schedule(dynamic,1)
    for(int si=0; si<nS; si++){
      uint64_t s=RSk[c0+si];
      int *act=malloc(400000*4), *actj=malloc(400000*4); int na=0;
      for(int i=0;i<nF;i++){ int j=__builtin_popcountll(s&FB[i])-FQ[i]-1; if(j>=0){ act[na]=i; actj[na]=j; na++; } }
      int nu=0; uint32_t *out=UL+(size_t)si*CAP;
      for(int x=0;x<na;x++){ int i=act[x], j=actj[x]; int dom=0;
        for(int y=0;y<na;y++){ if(y==x) continue; int i2=act[y], j2=actj[y];
          if((FA[i2]&FA[i])==FA[i2] && (j2>j || (j2==j && FA[i2]!=FA[i]))){ dom=1; break; } }
        if(!dom){ if(nu<CAP) out[nu++]=(uint32_t)(i*8+j); else __sync_fetch_and_add(&hitcap,1); }
      }
      UN[si]=nu;
      #pragma omp critical
      if(nu>maxnu) maxnu=nu;
      free(act); free(actj);
    }
    unsigned char *used=calloc((size_t)nF,1);
    for(int si=0;si<nS;si++){ uint32_t *out=UL+(size_t)si*CAP; int nu2=UN[si]; for(int t=0;t<nu2;t++) used[out[t]>>3]=1; }
    int nused=0; for(int i=0;i<nF;i++) nused+=used[i];
    int BLK=32;
    uint64_t *T=malloc((size_t)BLK*10*W*8);
    uint64_t *acc=malloc((size_t)nS*W*8); memset(acc,0,(size_t)nS*W*8);
    int *slotOf=malloc((size_t)nF*4);
    for(int b0=0;b0<nF;b0+=BLK){
      int bn=(nF-b0<BLK)?(nF-b0):BLK;
      { int any=0; for(int i=0;i<bn;i++) if(used[b0+i]) any=1; if(!any) continue; }
      for(int i=0;i<bn;i++) slotOf[b0+i]=i;
      #pragma omp parallel for schedule(dynamic,2)
      for(int i=0;i<bn;i++){
        if(!used[b0+i]) continue;
        uint64_t *base=T+(size_t)i*10*W; memset(base,0,(size_t)10*W*8);
        uint64_t A=FA[b0+i];
        for(int qq=0;qq<nk;qq++){ int c=__builtin_popcountll(Sk[qq]&A); if(c>9) c=9; base[(size_t)c*W+(qq>>6)]|=1ULL<<(qq&63); }
        for(int j=1;j<=8;j++){ uint64_t *cur=base+(size_t)j*W, *prv=base+(size_t)(j-1)*W; for(int w=0;w<W;w++) cur[w]|=prv[w]; }
      }
      #pragma omp parallel for schedule(dynamic,2)
      for(int si=0; si<nS; si++){
        uint32_t *out=UL+(size_t)si*CAP; int nu2=UN[si];
        uint64_t *ac=acc+(size_t)si*W;
        for(int t=0;t<nu2;t++){ int i=out[t]>>3, j=out[t]&7;
          if(i<b0||i>=b0+bn) continue;
          int sl=slotOf[i];
          uint64_t *src=T+((size_t)sl*10+j)*W;
          for(int w=0;w<W;w++) ac[w]|=src[w];
        }
      }
    }
    long long tot=0;
    for(int si=0;si<nS;si++){ uint64_t *ac=acc+(size_t)si*W; long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(ac[w]); tot+=c*WT[c0+si]; }
    grand+=tot;
    printf("chunk %d..%d total %lld (hitcap %d maxnu %d used %d)\n", c0, c1, tot, hitcap, maxnu, nused); fflush(stdout);
    free(acc); free(T); free(UL); free(UN); free(slotOf); free(used);
  }
  printf("RANGE %d..%d GRAND %lld\n", lo, hi, grand);
  return 0;
}
