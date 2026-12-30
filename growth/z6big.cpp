// exact Z(n,6) from box certificates: Z = 2|G| - |G cap R(G)|
#include <bits/stdc++.h>
using namespace std; typedef __int128 LL; typedef bitset<1024> BS; typedef vector<int> VI;
int n,N; struct Cert{vector<pair<int,int>>A,B;int q;}; vector<Cert> C;
struct Cond{BS A;int tau;};
static int id(int x,int y){x%=n;if(x<0)x+=n;y%=n;if(y<0)y+=n;return x*n+y;}
static int tr(int p,int w){return id(p/n+w/n,p%n+w%n);} static int inv(int p){return id(-(p/n),-(p%n));}
static int sub(int a,int b){return id(a/n-b/n,a%n-b%n);}
VI canon(const VI&s){VI best;for(int o:s){VI t;for(int p:s)t.push_back(sub(p,o));sort(t.begin(),t.end());if(best.empty()||t<best)best=t;}return best;}
LL binom(int a,int b){if(b<0||a<b)return 0;LL r=1;for(int i=1;i<=b;i++)r=r*(a-b+i)/i;return r;}
string str(LL v){if(v==0)return"0";bool neg=v<0;if(neg)v=-v;string s;while(v>0){s+=char('0'+(int)(v%10));v/=10;}if(neg)s+='-';reverse(s.begin(),s.end());return s;}
vector<Cond> conds(const VI&s,int minhit,bool wrongdom=false){set<pair<string,int>>seen;vector<Cond>L;BS S;for(int p:s)S[p]=1;
 for(auto&c:C){set<int>W;for(int j=0;j<2;j++)for(auto&b:c.B)W.insert(sub(s[j],id(b.first,b.second)));
  for(int w:W){int h=0;for(auto&b:c.B)h+=S[tr(id(b.first,b.second),w)];if(h<minhit||h<=c.q)continue;BS A;for(auto&a:c.A)A[tr(id(a.first,a.second),w)]=1;int tau=h-c.q-1;L.push_back({A,tau});}}
 sort(L.begin(),L.end(),[](const Cond&a,const Cond&b){int x=a.A.count(),y=b.A.count();if(x!=y)return x<y;if(a.tau!=b.tau)return a.tau>b.tau;return a.A.to_string()<b.A.to_string();});
 vector<Cond>K;for(auto&c:L){bool dom=false;for(auto&k:K)if((k.A&c.A)==k.A&&(wrongdom?(k.tau<=c.tau):(k.tau>=c.tau))){dom=true;break;}if(!dom)K.push_back(c);}return K;}
LL countT(const vector<Cond>&K){if(K.empty())return 0;BS U;for(auto&k:K)U|=k.A;VI u;for(int i=0;i<N;i++)if(U[i])u.push_back(i);int m=u.size();
 vector<vector<int>>in(m);for(int i=0;i<m;i++)for(size_t j=0;j<K.size();j++)if(K[j].A[u[i]])in[i].push_back(j);
 LL cnt[7]={0};vector<int>hit(K.size(),0);int over=0,J=K.size();
 function<void(int,int)>rec=[&](int i,int sz){if(over==J)return; if(i==m){cnt[sz]++;return;}rec(i+1,sz);if(sz<6){for(int j:in[i])if(++hit[j]==K[j].tau+1)over++;rec(i+1,sz+1);for(int j:in[i])if(hit[j]--==K[j].tau+1)over--;}};
 rec(0,0);LL r=0;for(int z=0;z<=6;z++)r+=cnt[z]*binom(N-m,6-z);return r;}
int main(int c,char**v){n=atoi(v[1]);N=n*n;bool inter=atoi(v[2]);
 for(uint32_t m=1;m<(1u<<25);m++){uint64_t a=0;for(int r=0;r<5;r++)a|=(uint64_t)((m>>(5*r))&31)<<(6*r);uint64_t p=a<<1,w=a<<6;int q=__builtin_popcount(m)-__builtin_popcountll(a&p&w);if(q>5)continue;uint64_t B=(a&p)|(a&w)|(p&w);if(__builtin_popcountll(B)<=q)continue;
  if(!(m&31)||!(m&0x108421))continue; // normalise position
  Cert t;t.q=q;for(int i=0;i<36;i++){if(a>>i&1)t.A.push_back({i/6,i%6});if(B>>i&1)t.B.push_back({i/6,i%6});}C.push_back(t);}
 set<VI>can;set<VI>E6;
 for(auto&k:C){int m=k.B.size();VI b;for(auto&p:k.B)b.push_back(id(p.first,p.second));
  if(k.q==4){VI ix(m,0);fill(ix.begin(),ix.begin()+5,1);do{VI s;for(int i=0;i<m;i++)if(ix[i])s.push_back(b[i]);static set<VI>done5;if(!done5.insert(canon(s)).second)continue;for(int p=0;p<N;p++)if(find(s.begin(),s.end(),p)==s.end()){VI t=s;t.push_back(p);can.insert(canon(t));}}while(prev_permutation(ix.begin(),ix.end()));}
  if(m>=6){VI ix(m,0);fill(ix.begin(),ix.begin()+6,1);do{VI s;for(int i=0;i<m;i++)if(ix[i])s.push_back(b[i]);VI t=canon(s);can.insert(t);E6.insert(t);}while(prev_permutation(ix.begin(),ix.end()));}}
 vector<VI>S(can.begin(),can.end());vector<vector<Cond>>K;LL G=0;for(auto&s:S){K.push_back(conds(s,5));G+=countT(K.back());}G*=N;
 LL E=0,Ew=0;if(n<=7)for(auto&s:E6){E+=countT(conds(s,6));Ew+=countT(conds(s,6,true));}
 LL I=0;if(inter){int M=S.size();vector<BS>IC(M);for(int i=0;i<M;i++)for(int p:S[i])IC[i][inv(p)]=1;
  for(int i=0;i<M;i++)for(int w=0;w<N;w++){BS Is;for(int p:S[i])Is[sub(inv(p),w)]=1;vector<Cond>Kw;for(auto&k:K[i]){BS A;for(int p=0;p<N;p++)if(k.A[p])A[tr(p,w)]=1;Kw.push_back({A,k.tau});}
   for(int j=0;j<M;j++){bool ok=false;for(auto&k:Kw)if((int)(k.A&IC[j]).count()<=k.tau){ok=true;break;}if(!ok)continue;ok=false;for(auto&k:K[j])if((int)(k.A&Is).count()<=k.tau){ok=true;break;}if(ok)I++;}}I*=N;}
 printf("%d certs=%zu sTypes=%zu G=%s I=%s Z=%s",n,C.size(),S.size(),str(G).c_str(),inter?str(I).c_str():"-",inter?str(2*G-I).c_str():"-");
 if(n<=7)printf(" E=%s E_wrongdom=%s",str(E*N).c_str(),str(Ew*N).c_str());puts("");}
