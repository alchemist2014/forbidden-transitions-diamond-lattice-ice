#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
static int N=25,k=10;
static inline uint32_t trans(uint32_t m,int vx,int vy){
  uint32_t r=0;
  for(int i=0;i<25;i++) if((m>>i)&1){ int x=i/5,y=i%5; int nx=(x+vx)%5, ny=(y+vy)%5; r|=1u<<(nx*5+ny); }
  return r;
}
static uint32_t *Sk; static int nk=0;
static uint32_t *Am,*Bm; static int *Qm; static int nA=0;
int main(int argc,char**argv){
  int rstart=atoi(argv[1]), rcount=atoi(argv[2]);
  Sk=malloc(3300000*4);
  for(uint32_t m=0;m<(1u<<25);m++) if(__builtin_popcount(m)==k) Sk[nk++]=m;
  // reps
  int *reps=malloc(nk*4); int *wts=malloc(nk*4); int nr=0;
  for(int q=0;q<nk;q++){
    uint32_t m=Sk[q]; uint32_t c=m;
    for(int vx=0;vx<5;vx++) for(int vy=0;vy<5;vy++){ uint32_t t=trans(m,vx,vy); if(t<c) c=t; }
    if(c==m){ uint32_t ts[25]; int w=0; for(int vx=0;vx<5;vx++) for(int vy=0;vy<5;vy++){ uint32_t t=trans(m,vx,vy); int dup=0; for(int j=0;j<w;j++) if(ts[j]==t) dup=1; if(!dup) ts[w++]=t; } reps[nr]=q; wts[nr]=w; nr++; }
  }
  printf("nk=%d reps=%d\n",nk,nr);
  long long wsum=0; for(int i=0;i<nr;i++) wsum+=wts[i]; printf("weight_sum=%lld (nk=%d)\n",wsum,nk);
  Am=malloc(11000000*4); Bm=malloc(11000000*4); Qm=malloc(11000000*4);
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m); int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/5,y=i%5; deg[x*5+y]++; deg[((x+1)%5)*5+y]++; deg[x*5+((y+1)%5)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d; int mn=b<k?b:k; int ov=k+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ Am[nA]=(uint32_t)m; Bm[nA]=B; Qm[nA]=q; nA++; }
  }
  printf("nA=%d\n",nA);
  int W=(nk+63)/64;
  if(rstart+rcount>nr) rcount=nr-rstart;
  int nr2=rcount;
  int *reps2=malloc(rcount*4); int *wts2=malloc(rcount*4); for(int i=0;i<rcount;i++){ reps2[i]=reps[rstart+i]; wts2[i]=wts[rstart+i]; }
  int CAP=4000;
  uint32_t *UL=malloc((size_t)nr2*CAP*4); int *UN=malloc(nr2*4);
  unsigned char *used=calloc(nA,1);
  long long hitcap=0; int maxnu=0;
  #pragma omp parallel for schedule(dynamic,1)
  for(int si=0; si<nr2; si++){
    int q=reps2[si]; uint32_t s=Sk[q];
    int *act=malloc(400000*4), *actj=malloc(400000*4);
    int na=0;
    for(int i=0;i<nA;i++){ int j=__builtin_popcount(s&Bm[i])-Qm[i]-1; if(j>=0){ act[na]=i; actj[na]=j; na++; } }
    int nu=0; uint32_t *out=UL+(size_t)si*CAP;
    for(int x=0;x<na;x++){
      int i=act[x], j=actj[x]; int dom=0;
      for(int y=0;y<na;y++){ if(y==x) continue; int i2=act[y], j2=actj[y];
        if((Am[i2]&Am[i])==Am[i2] && (j2>j || (j2==j && i2!=i && Am[i2]!=Am[i]))){ dom=1; break; }
      }
      if(!dom){ if(nu<CAP){ out[nu++]=(uint32_t)(i*16+j); used[i]=1; } else __sync_fetch_and_add(&hitcap,1); }
    }
    UN[si]=nu; if(nu>maxnu) maxnu=nu;
    free(act); free(actj);
  }
  printf("phase1 done hitcap=%lld maxnu=%d\n",hitcap,maxnu);
  int BLK=1500;
  uint64_t *T=malloc((size_t)BLK*10*W*8);
  uint64_t *acc=malloc((size_t)nr2*W*8); memset(acc,0,(size_t)nr2*W*8);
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
      uint64_t *base=T+(size_t)sl*10*W; memset(base,0,(size_t)10*W*8);
      uint32_t A=Am[b0+i];
      for(int qq=0;qq<nk;qq++){ int c=__builtin_popcount(Sk[qq]&A); base[(size_t)c*W+(qq>>6)]|=1ULL<<(qq&63); }
      for(int j=1;j<=k;j++){ uint64_t *cur=base+(size_t)j*W, *prv=base+(size_t)(j-1)*W; for(int w=0;w<W;w++) cur[w]|=prv[w]; }
    }
    #pragma omp parallel for schedule(dynamic,4)
    for(int si=0; si<nr2; si++){
      uint32_t *out=UL+(size_t)si*CAP; int nu2=UN[si];
      uint64_t *ac=acc+(size_t)si*W;
      for(int t=0;t<nu2;t++){ int i=out[t]>>4, j=out[t]&15;
        if(i<b0||i>=b0+bn) continue;
        int sl=slotOf[i]; if(sl<0) continue;
        uint64_t *src=T+((size_t)sl*10+j)*W;
        for(int w=0;w<W;w++) ac[w]|=src[w];
      }
    }
  }
  long long tot=0;
  for(int si=0;si<nr2;si++){ uint64_t *ac=acc+(size_t)si*W; long long c=0; for(int w=0;w<W;w++) c+=__builtin_popcountll(ac[w]); tot+=c*wts2[si]; }
  printf("chunkreps %d..%d sum %lld\n", rstart, rstart+rcount, tot);
  return 0;
}
