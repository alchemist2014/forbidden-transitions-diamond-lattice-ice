// 5x5 box: minimal qualifying sets, translation classes
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 20000
static int q_of(uint64_t a){uint64_t u=a,v=a<<1,w=a<<6;return __builtin_popcountll(a&0x3f3f3f3f3f? 0:0);}
int main(){
    // enumerate subsets of 5x5 box (25 bits, stride 6)
    static uint64_t As[20000], Bs[20000]; static int qs[20000], as[20000], bs[20000];
    int n=0;
    for(uint32_t m=1;m<(1u<<25);m++){
        uint64_t a=0; for(int r=0;r<5;r++) a|=(uint64_t)((m>>(5*r))&31)<<(6*r);
        uint64_t u=a,v=a<<1,w=a<<6;
        int d=__builtin_popcountll(u&v&w);
        int q=__builtin_popcount(m)-d;
        if(q>5) continue;
        uint64_t B=(u&v)|(u&w)|(v&w);
        int b=__builtin_popcountll(B);
        if(b<=q) continue;
        if(n<20000){As[n]=a;Bs[n]=B;qs[n]=q;as[n]=__builtin_popcount(m);bs[n]=b;n++;}
    }
    fprintf(stderr,"qualifying (q<=5,|B|>q): %d\n",n);
    // minimal ones: A with q<=5, |B|>q, and min(6,b)-q>0 (k=6 capable), and no proper subset A' subset A with q<=5,|B|>q,min(6,b)-q>0
    int mincnt=0, m33=0, m21=0;
    for(int i=0;i<n;i++){
        if(qs[i]>=6||qs[i]<4) continue; // need q<=5; k=6 capable: min(6,b)-q>0
        if((bs[i]<6?bs[i]:6)-qs[i]<=0) continue;
        int minimal=1;
        // check proper subsets by removing one element: if any single-element removal is still qualifying, not minimal
        uint64_t a=As[i];
        for(int p=0;p<36;p++) if(a>>p&1){
            uint64_t a2=a&~(1ULL<<p);
            uint64_t u=a2,v=a2<<1,w=a2<<6; int d2=__builtin_popcountll(u&v&w);
            int q2=__builtin_popcountll(a2)-d2;
            uint64_t B2=(u&v)|(u&w)|(v&w); int b2=__builtin_popcountll(B2);
            if(q2<=5&&b2>q2&&((b2<6?b2:6)-q2>0)){minimal=0;break;}
        }
        if(!minimal) continue;
        mincnt++;
        if(as[i]==5&&qs[i]==4) m33++; else if(as[i]==6&&qs[i]==5) m21++;
    }
    fprintf(stderr,"minimal: %d (q4 a5: %d, q5 a6: %d)\n",mincnt,m33,m21);
    // collect minimal shapes and dedupe up to translation (2D integer translations)
    typedef struct {int k; int x[16], y[16];} Shape;
    static Shape sh[500]; int ns=0;
    for(int i=0;i<n;i++){
        if(!(as[i]==5&&qs[i]==4) && !(as[i]==6&&qs[i]==5)) continue;
        if(((bs[i]<6?bs[i]:6)-qs[i])<=0) continue;
        int minimal=1; uint64_t a=As[i];
        for(int p=0;p<36;p++) if(a>>p&1){uint64_t a2=a&~(1ULL<<p);uint64_t u=a2,v=a2<<1,w=a2<<6;int d2=__builtin_popcountll(u&v&w);int q2=__builtin_popcountll(a2)-d2;uint64_t B2=(u&v)|(u&w)|(v&w);int b2=__builtin_popcountll(B2);if(q2<=5&&b2>q2&&((b2<6?b2:6)-q2>0)){minimal=0;break;}}
        if(!minimal) continue;
        // canonical translate: shift so min x = 0 and min y = 0
        int minx=99,miny=99; for(int p=0;p<36;p++) if(a>>p&1){int r=p/6,c=p%6; if(c<minx)minx=c; if(r<miny)miny=r;}
        Shape s; s.k=0;
        for(int p=0;p<36;p++) if(a>>p&1){int r=p/6,c=p%6; s.x[s.k]=c-minx; s.y[s.k]=r-miny; s.k++;}
        // sort by (x,y)
        for(int u=0;u<s.k;u++)for(int v=u+1;v<s.k;v++) if(s.x[v]<s.x[u]||(s.x[v]==s.x[u]&&s.y[v]<s.y[u])){int t=s.x[u];s.x[u]=s.x[v];s.x[v]=t;t=s.y[u];s.y[u]=s.y[v];s.y[v]=t;}
        int dup=0;
        for(int j=0;j<ns;j++) if(sh[j].k==s.k){int eq=1;for(int u=0;u<s.k;u++) if(sh[j].x[u]!=s.x[u]||sh[j].y[u]!=s.y[u]){eq=0;break;} if(eq){dup=1;break;}}
        if(!dup && ns<500) sh[ns++]=s;
    }
    fprintf(stderr,"translation classes (minimal shapes): %d\n",ns);
    for(int j=0;j<ns;j++){printf("%d:",sh[j].k);for(int u=0;u<sh[j].k;u++)printf(" (%d,%d)",sh[j].x[u],sh[j].y[u]);printf("\n");}
    // also count classes separately for the a=5,q=4 and a=6,q=5 families
    return 0;
}
