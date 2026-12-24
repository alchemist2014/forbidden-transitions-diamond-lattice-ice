# First forbidden sector: theorem and verification

Definitions: Dmax(A,k) = min(k,b) - max(0,k+a-N) - q(A), q(A)=a-d(A),
where d(A)=#{v in R : deg_A(v)=3}, b=#{v: deg_A(v)>=2}, N=n^2.

Verified identity: 3a = c + 2b + d (3-regularity), whence 2a-2b-c = d-a, and
Dmax = min(k,b) - max(0,k+a-N) - q(A). Checked exhaustively for n=2,3,4 (0 mismatches).

First-forbidden-sector criterion (derived):
For fixed A, Dmax(A,k) as a function of k is piecewise linear with
max_k Dmax(A,k) = min(b(A), N-a) - q(A), attained at k = min(b(A), N-a).
Hence exists k with Dmax>0  <=>  min(b(A), N-a) > q(A),
and the minimal such k is q(A)+1.
Therefore f(n) = 1 + min{ q(A) : min(b(A), N-a(A)) > q(A) }, convention +infinity if empty.
Verified: n=3 -> min q = 3 (27 subsets; class II (5,4,5,4), a=5,d=2,q=3) giving f(3)=4;
n=4 -> no q<=3 subset; min q = 4 (triangular A, a=10,d=6,q=4,b=9) so f(4)=5.
n=5: C brute force over 2^25 subsets: no qualifying A with q<=3; triangular A gives q=4 -> f(5)=5.
n=6: row-DP over all 2^36 subsets (state (rowmask,a,d) -> max b): no qualifying A with q<=3; f(6)=5.
n>=4: triangular family A_n={(x,y):0<=y<=3, -y<=x<=0 mod n}: a=10,d=6,q=4,b=6 for n>=5
(b=9 at n=4), Dmax(A_n,5)=1 (since N>=16 => max(0,15-N)=0, min(5,b)=5). So f(n)<=5 for all n>=4.
