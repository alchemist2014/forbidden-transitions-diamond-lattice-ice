# Exact Z(n,k) values from the bitset enumerator (zk_exact.c)

Method: for every qualifying A (Dmax(A,k)>0), bitset {t : |t cap A| <= j}; for each s take the
union over A with j = |s cap B(A)| - q(A) - 1 and count.

Validated: Z(5,5) = 3,602,625 (matches the exact weight-five theorem value).
New exact values:
  Z(4,5) = 128,976   (n=4 is exceptional: the n>=5 formula 6N[C(N-5,5)+C(N-7,5)]-36N^2+573N
                      would give 56,400; n=4 differs)
  Z(4,6) = 1,175,008
  Z(5,6) = 296,516,825  (two independent implementations)

## n=4 table (exact, zk_exact.c)
Z(4,5)=128,976; Z(4,6)=1,175,008; Z(4,7)=3,747,904; Z(4,8)=5,413,164.
Symmetry checks: Z(4,11)=Z(4,5)=128,976; Z(4,9)=Z(4,7)=3,747,904 (consistent with
Z(n,k)=Z(n,N-k)).
