// Reach-lemma check for the k=6 ice theorem.
// Objects: pairs (s,t) of 6-subsets of Z_n^2; D(A;s,t)=|s cap B(A)|-|t cap A|-q(A).
// A witness is (A,w), A subset of box+w, |s cap B(A+w)|>=5, |t cap (A+w)|<=|s cap B(A+w)|-q(A)-1.
// Modes:
//   reach n            : enumerate all s-types that carry a witness; per type report
//                        witness-set count, max cyclic L_inf diameter of a single witness set,
//                        of the union of any two witness sets, of the union of all witness sets,
//                        the clusters c1 of s, and whether every 5x5 box B' with |s cap B'|>=5
//                        lies in R_s = [min c1 - 8, max c1 + 8]^2 (lifted).
//   wrap n             : same enumeration, plus E-set diagnostics:
//                        max cyclic diameter of (union_i A_i) - c2 over cluster shapes c2 of t,
//                        max cyclic diameter of (A_i - c2), count of wraps (size of the set in
//                        Z_n^2 smaller than its lifted integer size, or diameter > n-1).
//   sample n trials seed : random pairs (s,t); for forbidden pairs compute the coincidence
//                        graph on s union t (edge if two points lie in a common 5x5 box with
//                        >=5 points of s or >=5 of t; variant: common witness box) and report
//                        the max cyclic L_inf diameter of a connected component.
#include <bits/stdc++.h>
using namespace std;
typedef bitset<900> BS;
int n, N;
struct Cert { vector<pair<int,int>> A, B; int q; };
vector<Cert> C;
static inline int id(int x, int y){ x%=n; if(x<0)x+=n; y%=n; if(y<0)y+=n; return x*n+y; }
static inline int tr(int p, int w){ return id(p/n+w/n, p%n+w%n); }
static inline int inv(int p){ return id(-(p/n), -(p%n)); }
static inline int sub(int a, int b){ return id(a/n-b/n, a%n-b%n); }
vector<int> canon(const vector<int>& s){
  vector<int> best;
  for(int o: s){ vector<int> t; for(int p: s) t.push_back(sub(p,o)); sort(t.begin(),t.end()); if(best.empty()||t<best) best=t; }
  return best;
}
void buildCerts(){
  C.clear();
  for(uint32_t m=1; m<(1u<<25); m++){
    uint64_t a=0; for(int r=0;r<5;r++) a |= (uint64_t)((m>>(5*r))&31)<<(6*r);
    uint64_t p=a<<1, w=a<<6;
    int q = __builtin_popcount(m) - __builtin_popcountll(a&p&w);
    if(q>5) continue;
    uint64_t B=(a&p)|(a&w)|(p&w);
    if(__builtin_popcountll(B)<=q) continue;
    if(!(m&31) || !(m&0x108421)) continue; // normalise position
    Cert t; t.q=q;
    for(int i=0;i<36;i++){ if(a>>i&1) t.A.push_back({i/6,i%6}); if(B>>i&1) t.B.push_back({i/6,i%6}); }
    C.push_back(t);
  }
}
struct Wit { BS A; int tau; };
vector<Wit> witnesses(const vector<int>& S){
  vector<char> inS(N,0); for(int p: S) inS[p]=1;
  set<string> seen; vector<Wit> out;
  for(auto& c: C){
    for(int j=0;j<2;j++) for(auto& b: c.B){
      int w = sub(S[j], id(b.first,b.second));
      int h=0; for(auto& bb: c.B) if(inS[tr(id(bb.first,bb.second),w)]) h++;
      if(h<5 || h<=c.q) continue;
      BS A; for(auto& a: c.A) A[tr(id(a.first,a.second),w)]=1;
      int tau = h - c.q - 1;
      string key = A.to_string() + "#" + to_string(tau);
      if(!seen.insert(key).second) continue;
      out.push_back({A,tau});
    }
  }
  return out;
}
set<vector<int>> buildTypes(){
  set<vector<int>> can, done5;
  for(auto& k: C){
    int m = k.B.size();
    vector<int> b; for(auto& p: k.B) b.push_back(id(p.first,p.second));
    if(k.q==4){
      vector<int> ix(m,0); fill(ix.begin(), ix.begin()+5, 1);
      do {
        vector<int> s; for(int i=0;i<m;i++) if(ix[i]) s.push_back(b[i]);
        vector<int> cs = canon(s);
        if(!done5.insert(cs).second) continue;
        for(int p=0;p<N;p++) if(find(cs.begin(),cs.end(),p)==cs.end()){ vector<int> t=cs; t.push_back(p); can.insert(canon(t)); }
      } while(prev_permutation(ix.begin(),ix.end()));
    }
    if(m>=6){
      vector<int> ix(m,0); fill(ix.begin(), ix.begin()+6, 1);
      do { vector<int> s; for(int i=0;i<m;i++) if(ix[i]) s.push_back(b[i]); can.insert(canon(s)); } while(prev_permutation(ix.begin(),ix.end()));
    }
  }
  return can;
}
// cyclic L_inf diameter: smallest d such that P lies in a translate of [0,d]^2 in Z_n^2.
// Independent cuts in x and y; span_c = n - (largest cyclic gap between consecutive distinct coords).
int span1(const vector<int>& v){
  int m = v.size(); if(m<=1) return 0;
  vector<int> w = v; sort(w.begin(), w.end()); w.erase(unique(w.begin(),w.end()), w.end());
  int k = w.size(); if(k<=1) return 0;
  int maxgap = 0;
  for(int i=0;i<k;i++){ int g = (i+1<k) ? w[i+1]-w[i] : w[0]+n-w[i]; maxgap=max(maxgap,g); }
  return n - maxgap;
}
int cycDiam(const vector<pair<int,int>>& P){
  if(P.empty()) return 0;
  vector<int> xs, ys; for(auto& p: P){ xs.push_back(p.first); ys.push_back(p.second); }
  return max(span1(xs), span1(ys));
}
vector<pair<int,int>> pts(const BS& A){ vector<pair<int,int>> v; for(int p=0;p<N;p++) if(A[p]) v.push_back({p/n,p%n}); return v; }
vector<pair<int,int>> ptsOf(const vector<int>& S){ vector<pair<int,int>> v; for(int p: S) v.push_back({p/n,p%n}); return v; }
int diamUnion(const BS& A, const BS& B){
  BS U = A|B; return cycDiam(pts(U));
}
// lift a set to integer coords using the cuts after the largest cyclic gaps (minimal span)
vector<pair<int,int>> lift(const vector<pair<int,int>>& P){
  int mnx=INT_MAX,mxx=INT_MIN,mny=INT_MAX,mxy=INT_MIN;
  // x cut: start after largest gap
  int sx=0, sy=0;
  {
    vector<int> w; for(auto& p: P) w.push_back(p.first); sort(w.begin(),w.end()); w.erase(unique(w.begin(),w.end()),w.end());
    int k=w.size(), mg=-1;
    for(int i=0;i<k;i++){ int g=(i+1<k)? w[i+1]-w[i] : w[0]+n-w[i]; if(g>mg){ mg=g; sx=(i+1<k)? w[i+1] : w[0]; } }
  }
  {
    vector<int> w; for(auto& p: P) w.push_back(p.second); sort(w.begin(),w.end()); w.erase(unique(w.begin(),w.end()),w.end());
    int k=w.size(), mg=-1;
    for(int i=0;i<k;i++){ int g=(i+1<k)? w[i+1]-w[i] : w[0]+n-w[i]; if(g>mg){ mg=g; sy=(i+1<k)? w[i+1] : w[0]; } }
  }
  vector<pair<int,int>> q;
  for(auto& p: P) q.push_back({(p.first-sx+n)%n, (p.second-sy+n)%n});
  return q;
}
int main(int argc, char** argv){
  string mode = argv[1];
  n = atoi(argv[2]); N = n*n;
  buildCerts();
  if(mode=="pair"){
    // args: pair n  x1 y1 ... x6 y6  x1 y1 ... x6 y6   (s then t)
    vector<int> S, T;
    for(int i=0;i<6;i++){ int x=atoi(argv[3+2*i]), y=atoi(argv[4+2*i]); S.push_back(id(x,y)); }
    for(int i=0;i<6;i++){ int x=atoi(argv[15+2*i]), y=atoi(argv[16+2*i]); T.push_back(id(x,y)); }
    sort(S.begin(),S.end()); sort(T.begin(),T.end());
    auto Ws = witnesses(S);
    vector<int> it2; for(int p: T) it2.push_back(inv(p)); sort(it2.begin(),it2.end());
    auto Wt = witnesses(it2);
    vector<char> inT(N,0); for(int p: T) inT[p]=1;
    vector<char> inS(N,0); for(int p: S) inS[p]=1;
    int fwd=0, rev=0;
    for(auto& w: Ws){ int h=0; for(int p=0;p<N;p++) if(w.A[p]&&inT[p]) h++; if(h<=w.tau) fwd++; }
    for(auto& w: Wt){ int h=0; for(int p=0;p<N;p++) if(w.A[p]&&inS[p]) h++; if(h<=w.tau) rev++; }
    printf("pair n=%d |W(s)|=%zu |W(I(t))|=%zu forbidden_fwd=%d forbidden_rev=%d forbidden=%d\n", n, Ws.size(), Wt.size(), fwd, rev, (fwd||rev)?1:0);
    // coincidence graph, both variants
    vector<pair<int,int>> P; for(int p: S) P.push_back({p/n,p%n}); for(int p: T) P.push_back({p/n,p%n});
    int m=12;
    vector<int> uf(m); for(int i=0;i<m;i++) uf[i]=i;
    function<int(int)> find=[&](int x){ while(uf[x]!=x){ uf[x]=uf[uf[x]]; x=uf[x]; } return x; };
    auto uni=[&](int a,int b){ a=find(a); b=find(b); if(a!=b) uf[a]=b; };
    for(int bx=0; bx<n; bx++) for(int by=0; by<n; by++){
      int cs=0, ct=0;
      for(int p=0;p<m;p++){ int dx=(P[p].first-bx+n)%n, dy=(P[p].second-by+n)%n; if(dx<5&&dy<5){ if(p<6) cs++; else ct++; } }
      if(cs>=5||ct>=5){ int first=-1; for(int p=0;p<m;p++){ int dx=(P[p].first-bx+n)%n, dy=(P[p].second-by+n)%n; if(dx<5&&dy<5){ if(first<0) first=p; else uni(first,p);} } }
    }
    int md=0; { map<int,vector<pair<int,int>>> comp; for(int i=0;i<m;i++) comp[find(i)].push_back(P[i]); for(auto& kv: comp){ int dd=cycDiam(kv.second); md=max(md,dd);} }
    printf("  coincidence component max diameter = %d ; witness-set union diam = ", md);
    BS U; for(auto& w: Ws) U|=w.A; printf("%d\n", cycDiam(pts(U)));
    return 0;
  }
  if(mode=="diam2"){
    // concentrated sampling: a random point of t is placed inside a random box with >=5 of s
    long long trials = atoll(argv[3]); unsigned long long seed = atoll(argv[4]);
    mt19937_64 rng(seed);
    auto T = buildTypes(); vector<vector<int>> TL(T.begin(), T.end());
    int maxd=0; vector<int> bestpair;
    for(long long it=0; it<trials; it++){
      vector<int> s = TL[rng()%TL.size()];
      vector<int> t = TL[rng()%TL.size()];
      // list boxes with >=5 of s
      vector<pair<int,int>> boxes;
      for(int bx=0; bx<n; bx++) for(int by=0; by<n; by++){
        int cnt=0; for(int p: s){ int dx=(p/n-bx+n)%n, dy=(p%n-by+n)%n; if(dx<5&&dy<5) cnt++; }
        if(cnt>=5) boxes.push_back({bx,by});
      }
      if(boxes.empty()) continue;
      auto [bx,by] = boxes[rng()%boxes.size()];
      int px = (bx + (int)(rng()%5))%n, py = (by + (int)(rng()%5))%n;
      int j = rng()%6;
      int e = sub(id(px,py), t[j]);
      for(auto& p: t) p = tr(p, e);
      sort(t.begin(), t.end());
      vector<int> u=s; u.insert(u.end(), t.begin(), t.end()); sort(u.begin(),u.end());
      if(unique(u.begin(),u.end())!=u.end()) continue;
      vector<pair<int,int>> P = ptsOf(s); for(int p: t) P.push_back({p/n,p%n});
      int m = 12;
      vector<int> uf(m); for(int i=0;i<m;i++) uf[i]=i;
      function<int(int)> find=[&](int x){ while(uf[x]!=x){ uf[x]=uf[uf[x]]; x=uf[x]; } return x; };
      auto uni=[&](int a,int b){ a=find(a); b=find(b); if(a!=b) uf[a]=b; };
      for(int bxx=0; bxx<n; bxx++) for(int byy=0; byy<n; byy++){
        int cs=0, ct=0;
        for(int p=0;p<m;p++){ int dx=(P[p].first-bxx+n)%n, dy=(P[p].second-byy+n)%n; if(dx<5&&dy<5){ if(p<6) cs++; else ct++; } }
        if(cs>=5||ct>=5){ int first=-1; for(int p=0;p<m;p++){ int dx=(P[p].first-bxx+n)%n, dy=(P[p].second-byy+n)%n; if(dx<5&&dy<5){ if(first<0) first=p; else uni(first,p);} } }
      }
      int md=0; { map<int,vector<pair<int,int>>> comp; for(int i=0;i<m;i++) comp[find(i)].push_back(P[i]); for(auto& kv: comp) md = max(md, cycDiam(kv.second)); }
      if(md>maxd){ maxd=md; bestpair=s; bestpair.insert(bestpair.end(), t.begin(), t.end()); }
    }
    printf("diam2 n=%d trials=%lld maxcomponentdiam=%d\n", n, trials, maxd);
    if(!bestpair.empty()){ printf("  worst s:"); for(int i=0;i<6;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); printf("  t:"); for(int i=6;i<12;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); puts(""); }
    return 0;
  }
  if(mode=="diam"){
    long long trials = atoll(argv[3]); unsigned long long seed = atoll(argv[4]);
    mt19937_64 rng(seed);
    auto T = buildTypes(); vector<vector<int>> TL(T.begin(), T.end());
    int maxd=0; vector<int> bestpair;
    for(long long it=0; it<trials; it++){
      vector<int> s = TL[rng()%TL.size()];
      vector<int> t = TL[rng()%TL.size()];
      int p0 = s[rng()%s.size()];
      int dx=(int)(rng()%17)-8, dy=(int)(rng()%17)-8;
      int w = id(((p0/n+dx)%n+n)%n, ((p0%n+dy)%n+n)%n);
      for(auto& p: t) p = sub(p, t[0]);
      for(auto& p: t) p = tr(p, w);
      sort(t.begin(), t.end());
      vector<int> u=s; u.insert(u.end(), t.begin(), t.end()); sort(u.begin(),u.end());
      if(unique(u.begin(),u.end())!=u.end()) continue;
      vector<pair<int,int>> P = ptsOf(s); for(int p: t) P.push_back({p/n,p%n});
      int m = 12;
      // boxes with >=5 of s or >=5 of t, enumerated from the 5-subsets that fit in a 5x5 box
      vector<int> uf(m); for(int i=0;i<m;i++) uf[i]=i;
      function<int(int)> find=[&](int x){ while(uf[x]!=x){ uf[x]=uf[uf[x]]; x=uf[x]; } return x; };
      auto uni=[&](int a,int b){ a=find(a); b=find(b); if(a!=b) uf[a]=b; };
      for(int which=0; which<2; which++){
        vector<pair<int,int>> Q; for(int i=0;i<6;i++) Q.push_back(P[which*6+i]);
        for(int drop=0; drop<6; drop++){
          int mnx=9,mxx=-9,mny=9,mxy=-9; vector<int> sel;
          for(int i=0;i<6;i++) if(i!=drop){ sel.push_back(i); int x=Q[i].first, y=Q[i].second;
            // choose the lift closest to Q[0]
            int rx=(x-Q[0].first+n)%n, ry=(y-Q[0].second+n)%n; if(rx>n/2) rx-=n; if(ry>n/2) ry-=n;
            mnx=min(mnx,rx);mxx=max(mxx,rx);mny=min(mny,ry);mxy=max(mxy,ry); }
          if(mxx-mnx>4||mxy-mny>4) continue;
          for(int bx=mnx-4; bx<=mnx; bx++) for(int by=mny-4; by<=mny; by++){
            if(mxx>bx+4||mxy>by+4) continue;
            // box at offset (bx,by) relative to Q[0] : collect the points inside
            int first=-1;
            for(int i=0;i<m;i++){ int rx=(P[i].first-Q[0].first+n)%n, ry=(P[i].second-Q[0].second+n)%n;
              if(rx>n/2) rx-=n; if(ry>n/2) ry-=n;
              if(rx>=bx&&rx<=bx+4&&ry>=by&&ry<=by+4){ if(first<0) first=i; else uni(first,i); } }
          }
        }
      }
      int md=0; map<int,vector<pair<int,int>>> comp;
      for(int i=0;i<m;i++) comp[find(i)].push_back(P[i]);
      for(auto& kv: comp) md = max(md, cycDiam(kv.second));
      if(md>maxd){ maxd=md; bestpair=s; bestpair.insert(bestpair.end(), t.begin(), t.end()); }
    }
    printf("diam n=%d trials=%lld maxcomponentdiam=%d\n", n, trials, maxd);
    if(!bestpair.empty()){ printf("  worst s:"); for(int i=0;i<6;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); printf("  t:"); for(int i=6;i<12;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); puts(""); }
    return 0;
  }
  if(mode=="sample"){
    long long trials = atoll(argv[3]); unsigned long long seed = atoll(argv[4]);
    mt19937_64 rng(seed);
    auto T = buildTypes();
    vector<vector<int>> TL(T.begin(), T.end());
    long long hits=0; int maxd=0, maxdW=0; vector<int> bestpair;
    for(long long it=0; it<trials; it++){
      vector<int> s = TL[rng()%TL.size()];
      vector<int> t;
      if(rng()%2){ // random 6-set
        vector<int> perm(N); iota(perm.begin(), perm.end(), 0);
        shuffle(perm.begin(), perm.end(), rng);
        t.assign(perm.begin(), perm.begin()+6);
      } else { // random t-type, random translate (half of the time anchored near a point of s)
        t = TL[rng()%TL.size()];
        int wx = rng()%n, wy = rng()%n;
        if(rng()%2){ int p0 = s[rng()%s.size()]; int dx=(int)(rng()%13)-6, dy=(int)(rng()%13)-6;
          wx = ((p0/n + dx)%n+n)%n; wy = ((p0%n + dy)%n+n)%n; }
        int w = id(wx,wy);
        for(auto& p: t) p = sub(p, t[0]);
        for(auto& p: t) p = tr(p, w);
        sort(t.begin(), t.end());
      }
      // dedupe (t could share points with s)
      { vector<int> u=s; u.insert(u.end(), t.begin(), t.end()); sort(u.begin(),u.end()); u.erase(unique(u.begin(),u.end()),u.end()); if((int)u.size()!=12) continue; }
      auto Ws = witnesses(s);
      if(Ws.empty()) continue;
      vector<char> inT(N,0); for(int p: t) inT[p]=1;
      bool forb=false;
      for(auto& w: Ws){ int h=0; for(int p=0;p<N;p++) if(w.A[p]&&inT[p]) h++; if(h<=w.tau){ forb=true; break; } }
      vector<Wit> Wt;
      vector<int> it2; for(int p: t) it2.push_back(inv(p)); sort(it2.begin(), it2.end());
      Wt = witnesses(it2);
      if(!forb){
        vector<char> inS(N,0); for(int p: s) inS[p]=1;
        for(auto& w: Wt){ int h=0; for(int p=0;p<N;p++) if(w.A[p]&&inS[p]) h++; if(h<=w.tau){ forb=true; break; } }
      }
      if(!forb) continue;
      hits++;
      vector<pair<int,int>> P = ptsOf(s); for(int p: t) P.push_back({p/n,p%n});
      int m = P.size();
      vector<int> uf(m); for(int i=0;i<m;i++) uf[i]=i;
      function<int(int)> find=[&](int x){ while(uf[x]!=x){ uf[x]=uf[uf[x]]; x=uf[x]; } return x; };
      auto uni=[&](int a,int b){ a=find(a); b=find(b); if(a!=b) uf[a]=b; };
      for(int bx=0; bx<n; bx++) for(int by=0; by<n; by++){
        int cs=0, ct=0;
        for(int p=0;p<m;p++){ int dx=(P[p].first-bx+n)%n, dy=(P[p].second-by+n)%n; if(dx<5&&dy<5){ if(p<6) cs++; else ct++; } }
        if(cs>=5||ct>=5){ int first=-1; for(int p=0;p<m;p++){ int dx=(P[p].first-bx+n)%n, dy=(P[p].second-by+n)%n; if(dx<5&&dy<5){ if(first<0) first=p; else uni(first,p);} } }
      }
      int md=0;
      { map<int,vector<pair<int,int>>> comp; for(int i=0;i<m;i++) comp[find(i)].push_back(P[i]); for(auto& kv: comp) md = max(md, cycDiam(kv.second)); }
      if(md>maxd){ maxd=md; bestpair=s; bestpair.insert(bestpair.end(), t.begin(), t.end()); }
      // variant: joined when in a common witness box (witness set of s, or of the reversed direction)
      vector<int> uf2(m); for(int i=0;i<m;i++) uf2[i]=i;
      function<int(int)> find2=[&](int x){ while(uf2[x]!=x){ uf2[x]=uf2[uf2[x]]; x=uf2[x]; } return x; };
      auto uni2=[&](int a,int b){ a=find2(a); b=find2(b); if(a!=b) uf2[a]=b; };
      for(auto& w: Ws){ int first=-1; for(int i=0;i<m;i++){ int p=P[i].first*n+P[i].second; if(w.A[p]){ if(first<0) first=i; else uni2(first,i); } } }
      for(auto& w: Wt){ int first=-1; for(int i=0;i<m;i++){ int p=P[i].first*n+P[i].second; if(w.A[inv(p)]){ if(first<0) first=i; else uni2(first,i); } } }
      int md2=0;
      { map<int,vector<pair<int,int>>> comp2; for(int i=0;i<m;i++) comp2[find2(i)].push_back(P[i]); for(auto& kv: comp2) md2 = max(md2, cycDiam(kv.second)); }
      if(md2>maxdW){ maxdW=md2; }
    }
    printf("n=%d trials=%lld forbidden=%lld maxboxreach=%d maxwitnessreach=%d\n", n, trials, hits, maxd, maxdW);
    if(!bestpair.empty()){ printf("worst pair s:"); for(int i=0;i<6;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); printf("  t:"); for(int i=6;i<12;i++) printf(" (%d,%d)", bestpair[i]/n, bestpair[i]%n); puts(""); }
    return 0;
  }
  // reach / wrap mode
  auto T = buildTypes();
  long long ntypes = T.size();
  int maxwit = 0, maxUnion = 0, maxSingle = 0, maxAll = 0, maxE = 0, maxEsingle = 0, maxBoxUnion = 0;
  long long rviol = 0, wraps = 0, nwith = 0;
  vector<int> worst; int worstkind=-1;
  // cluster shapes c2: all 5-subsets of [0,4]^2 up to translation
  vector<vector<pair<int,int>>> shapes;
  vector<int> shdiam;
  {
    set<vector<int>> done;
    for(uint32_t m=0;m<(1u<<25);m++){
      if(__builtin_popcount(m)!=5) continue;
      vector<pair<int,int>> v; for(int i=0;i<25;i++) if(m>>i&1) v.push_back({i/5,i%5});
      // normalise: min x = 0, min y = 0
      int mnx=9,mny=9; for(auto&p:v){mnx=min(mnx,p.first);mny=min(mny,p.second);}
      vector<int> key; for(auto&p:v) key.push_back((p.first-mnx)*10+(p.second-mny));
      sort(key.begin(),key.end());
      if(!done.insert(key).second) continue;
      vector<pair<int,int>> w; for(int k: key) w.push_back({k/10,k%10});
      shapes.push_back(w); shdiam.push_back(cycDiam(w));
    }
  }
  for(auto& S: T){
    auto W = witnesses(S);
    if(W.empty()) continue;
    nwith++;
    maxwit = max(maxwit, (int)W.size());
    for(auto& w: W){ int d = cycDiam(pts(w.A)); if(d>maxSingle){ maxSingle=d; worst=S; worstkind=0; } }
    // union of all
    BS U; for(auto& w: W) U |= w.A;
    int du = cycDiam(pts(U)); if(du>maxAll){ maxAll=du; worst=S; worstkind=1; }
    for(size_t i=0;i<W.size();i++) for(size_t j=i+1;j<W.size();j++){
      int d = diamUnion(W[i].A, W[j].A);
      if(d>maxUnion){ maxUnion=d; worst=S; worstkind=2; }
    }
    // clusters of s: 5-subsets of S in a translate of the 5x5 box
    vector<vector<pair<int,int>>> cl;
    vector<int> idx(6); iota(idx.begin(), idx.end(), 0);
    // all 5-subsets of the 6 points
    for(int drop=0; drop<6; drop++){
      vector<pair<int,int>> c; for(int i=0;i<6;i++) if(i!=drop) c.push_back({S[i]/n, S[i]%n});
      if(cycDiam(c)<=4) cl.push_back(c);
    }
    // union of all 5x5 boxes with |S cap B'|>=5 : cyclic diameter of the union of their points
    { BS BU; for(int bx=0; bx<n; bx++) for(int by=0; by<n; by++){
        int cnt=0; for(int p: S){ int dx=(p/n-bx+n)%n, dy=(p%n-by+n)%n; if(dx<5&&dy<5) cnt++; }
        if(cnt<5) continue;
        for(int i=0;i<5;i++) for(int j=0;j<5;j++) BU[id(bx+i,by+j)]=1; }
      int d = cycDiam(pts(BU)); if(d>maxBoxUnion) maxBoxUnion=d; }
    // every 5x5 box B' with |S cap B'|>=5 must lie in R_s for every cluster c1
    for(auto& c1: cl){
      auto L = lift(c1);
      int mnx=INT_MAX,mxx=INT_MIN,mny=INT_MAX,mxy=INT_MIN;
      for(auto& p: L){ mnx=min(mnx,p.first);mxx=max(mxx,p.first);mny=min(mny,p.second);mxy=max(mxy,p.second); }
      int rx0=mnx-8, rx1=mxx+8, ry0=mny-8, ry1=mxy+8;
      // boxes: translate [bx,bx+4]x[by,by+4] (lifted consistently with c1's lift: box origin mod n)
      for(int bx=0; bx<n; bx++) for(int by=0; by<n; by++){
        int cnt=0;
        for(int p: S){ int dx=(p/n-bx+n)%n, dy=(p%n-by+n)%n; if(dx<5&&dy<5) cnt++; }
        if(cnt<5) continue;
        // lift the box: exists integer shift t (multiple of n) with the box inside [rx0,rx1]x[ry0,ry1]
        bool ok=false;
        for(int tx=-1; tx<=1 && !ok; tx++) for(int ty=-1; ty<=1 && !ok; ty++){
          int x0=bx+tx*n, y0=by+ty*n;
          if(x0>=rx0 && x0+4<=rx1 && y0>=ry0 && y0+4<=ry1) ok=true;
        }
        if(!ok){
          rviol++;
          if(rviol<6) printf("  R_s violation n=%d S=", n), [&](){ for(int p: S) printf("(%d,%d) ", p/n, p%n); }(), printf(" c1="), [&](){ for(auto&p:c1) printf("(%d,%d) ", p.first,p.second); }(), printf(" box=(%d,%d)\n", bx,by);
        }
      }
    }
    // E-set diagnostics: for each witness i and each cluster shape c2 (normalised to min 0),
    // difference set A_i - c2 as a subset of Z_n^2
    if(mode=="wrap"){
      BS U; for(auto& w: W) U |= w.A;
      vector<pair<int,int>> Up = pts(U);
      auto Ul = lift(Up);
      int maxwd=0; for(auto& w: W) maxwd = max(maxwd, cycDiam(pts(w.A)));
      for(size_t si=0; si<shapes.size(); si++){ auto& sh = shapes[si];
        // integer difference set of the lifted union and the shape
        vector<pair<int,int>> ints;
        for(auto& a: Ul) for(auto& c: sh) ints.push_back({a.first-c.first, a.second-c.second});
        sort(ints.begin(), ints.end()); ints.erase(unique(ints.begin(), ints.end()), ints.end());
        BS UU;
        for(auto& d: ints) UU[id(((d.first%n)+n)%n, ((d.second%n)+n)%n)]=1;
        int d = cycDiam(pts(UU)); if(d>maxE){ maxE=d; worst=S; worstkind=3; }
        if((long long)UU.count() != (long long)ints.size()) wraps++;
        // single witness sets: a translate of a fixed shape difference, diameter <= 4 + 4 = 8 < n,
        // so no wrap is possible; record the diameter only.
        maxEsingle = max(maxEsingle, maxwd + shdiam[si]);
      }
    }
  }
  printf("shapes=%zu ", shapes.size()); printf("%s n=%d types=%lld withWitness=%lld maxWitPerS=%d maxSingleWitDiam=%d maxUnion2WitDiam=%d maxUnionAllWitDiam=%d maxBoxUnionDiam=%d R_s_violations=%lld",
         mode.c_str(), n, ntypes, nwith, maxwit, maxSingle, maxUnion, maxAll, maxBoxUnion, rviol);
  if(mode=="wrap") printf(" maxEdiam_unionOverWitnesses=%d maxEdiam_single=%d wrapCounts=%lld", maxE, maxEsingle, wraps);
  puts("");
  if(!worst.empty()){ printf("  worst s: "); for(int p: worst) printf("(%d,%d) ", p/n, p%n); printf(" kind=%d\n", worstkind); }
  return 0;
}
