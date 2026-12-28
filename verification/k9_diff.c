#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#define N 36
#define K 9
int main(int argc,char**argv){
  int R=atoi(argv[1]);
  uint64_t *Sk=malloc(95000000ULL*8); int nk=0;
  uint64_t v=(1ULL<<K)-1, lim=(1ULL<<N);
  while(v<lim){ Sk[nk++]=v; uint64_t c=v&-v, r=v+c; v=(((r^v)>>2)/c)|r; }
  static int TR[36][36];
  for(int q=0;q<36;q++){ int vx=q/6, vy=q%6; for(int i=0;i<36;i++){ int x=i/6,y=i%6; TR[q][i]=((x+vx)%6)*6+((y+vy)%6); } }
  static uint64_t reps[3000000]; int nr=0;
  for(int i=0;i<nk && nr<1000000;i++){
    uint64_t m=Sk[i], mn=m;
    for(int q=0;q<36;q++){ uint64_t t=0, mm=m; while(mm){ int b=__builtin_ctzll(mm); mm&=mm-1; t|=1ULL<<TR[q][b]; } if(t<mn) mn=t; }
    if(mn==m) reps[nr++]=m;
  }
  static uint64_t FA[1600000], FB[1600000]; static int FQ[1600000]; int nF=0;
  FILE *f=fopen("k9_family_pruned.txt","r");
  unsigned long long a,b; int q;
  while(fscanf(f,"%llu %llu %d",&a,&b,&q)==3){ FA[nF]=a; FB[nF]=b; FQ[nF]=q; nF++; }
  fclose(f);
  long long tot=0;
  for(int r=0;r<R;r++){
    uint64_t s=reps[r];
    int *act=malloc(20000*4), *actj=malloc(20000*4); int na=0;
    for(int i=0;i<nF;i++){ int j=__builtin_popcountll(s&FB[i])-FQ[i]-1; if(j>=0){ act[na]=i; actj[na]=j; na++; } }
    long long c=0;
    for(int t=0;t<nk;t++){ uint64_t tt=Sk[t]; for(int z=0;z<na;z++){ if(__builtin_popcountll(tt&FA[act[z]])<=actj[z]){ c++; break; } } }
    tot+=c;
    free(act); free(actj);
  }
  printf("brute sum over reps 0..%d = %lld\n", R-1, tot);
  return 0;
}
