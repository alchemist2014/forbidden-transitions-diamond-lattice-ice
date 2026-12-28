#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define N 36
static uint64_t Sk[2000000]; static int nk=0;
static uint64_t *FA,*FB; static int *FQ; static int nF=0;
int main(int argc,char**argv){
  int idx=atoi(argv[1]);
  uint64_t v=(1ULL<<6)-1, lim=(1ULL<<N);
  while(v<lim){ Sk[nk++]=(uint64_t)v; uint64_t c=v&-v, r=v+c; v=(((r^v)>>2)/c)|r; }
  FILE *f=fopen("k6_n6_family64.txt","r");
  FA=malloc(40000*8); FB=malloc(40000*8); FQ=malloc(40000*4);
  unsigned long long a,b; int q;
  while(fscanf(f,"%llu %llu %d",&a,&b,&q)==3){ FA[nF]=a; FB[nF]=b; FQ[nF]=q; nF++; }
  fclose(f);
  uint64_t s=Sk[idx];
  int *act=malloc(400000*4), *actj=malloc(400000*4); int na=0;
  for(int i=0;i<nF;i++){ int j=__builtin_popcountll(s&FB[i])-FQ[i]-1; if(j>=0){ act[na]=i; actj[na]=j; na++; } }
  int *ui=malloc(40000*4), *uj=malloc(40000*4); int nu=0;
  for(int x=0;x<na;x++){ int i=act[x], j=actj[x]; int dom=0;
    for(int y=0;y<na;y++){ if(y==x) continue; int i2=act[y], j2=actj[y];
      if((FA[i2]&FA[i])==FA[i2] && (j2>j || (j2==j && FA[i2]!=FA[i]))){ dom=1; break; } }
    if(!dom){ ui[nu]=i; uj[nu]=j; nu++; } }
  printf("s idx %d: na=%d nu=%d\n", idx, na, nu);
  long long bf=0;
  for(int t=0;t<nk;t++){ uint64_t tt=Sk[t]; int hit=0;
    for(int z=0;z<nu;z++){ if(__builtin_popcountll(tt&FA[ui[z]])<=uj[z]){ hit=1; break; } }
    bf+=hit; }
  printf("brute force count = %lld\n", bf);
  return 0;
}
