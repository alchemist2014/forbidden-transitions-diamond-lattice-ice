#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
static int n=5,N=25;
int main(){
  int cap=30000; uint64_t *pairs=malloc(cap*8); int np=0;
  for(uint64_t m=0;m<(1ULL<<25);m++){
    int a=__builtin_popcountll(m);
    int deg[25]={0};
    for(int i=0;i<N;i++) if((m>>i)&1){int x=i/n,y=i%n; deg[x*n+y]++; deg[((x+1)%n)*n+y]++; deg[x*n+((y+1)%n)]++;}
    int d=0,b=0; uint32_t B=0;
    for(int i=0;i<N;i++){ if(deg[i]==3)d++; if(deg[i]>=2){b++; B|=1u<<i;} }
    int q=a-d;
    int mn=b<6?b:6; int ov=6+a-N; if(ov<0)ov=0;
    if(mn-ov-q>0){ pairs[np++]=((uint64_t)B<<8)|q; }
  }
  printf("qualifying %d\n",np);
  int cmp(const void*x,const void*y){uint64_t a=*(uint64_t*)x,b=*(uint64_t*)y;return a<b?-1:a>b;}
  qsort(pairs,np,8,cmp);
  int nd=0; for(int i=0;i<np;i++) if(i==0||pairs[i]!=pairs[i-1]) nd++;
  printf("distinct (B,q) pairs: %d\n",nd);
  FILE*f=fopen("k6_distinct_Bq.txt","w");
  for(int i=0;i<np;i++) if(i==0||pairs[i]!=pairs[i-1]) fprintf(f,"%llu\n",(unsigned long long)pairs[i]);
  fclose(f);
  return 0;
}
