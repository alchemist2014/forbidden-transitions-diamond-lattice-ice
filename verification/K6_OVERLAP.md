# Weight-six overlap of the six-point family with its reversal (corrected 2026-12-29)

CORRECTION (2026-12-29): an earlier version of this file treated the 21 literal inclusion-minimal
six-point subsets of the 5x5 box as 21 distinct shapes. They are 3 translation classes
(multiplicities 6, 9, 6), verified by exhaustive enumeration (growth/review-fix/shapes5.c:
3,400 qualifying subsets of the 5x5 box, 54 inclusion-minimal, 33 of type (q=4,a=5) in 3
translation classes = the certificates A_b, and 21 of type (q=5,a=6) in 3 classes). All numbers
below are recomputed with the 3 classes.

Let F6a = { (s,t) : s = B(X)+v, t subset comp(X+v), |t|=6 } over the 3 six-point q=5 classes X
(|F6a| = 3N*C(N-6,6), N = n^2). Reversal R(F6a) = { (I(t), I(s)) }.

Counting: |F6a cap R(F6a)| = N * (# allowed (i,j,w) combos over the 3 x 3 = 9 type pairs).
The forbidden relative displacements for type pairs (i,j) are (X_i + B_j) union (X_j + B_i);
their sizes are the matrix [[17,20,20],[20,17,20],[20,20,17]], sum 171 over the 9 type pairs.

Direct modular count: allowed = 9n^2 - 171 for n = 6, 7, 8, 9, 11 (checked: 153*36=5508,
270*49=13230, 405*64=25920, 558*81=45198, 1044*121=111078); at n = 5 the count is 1500
(vs 9*25-171 = 54); at n = 5 the shapes overlap.

Consequence (n >= 6):
   Z(n,6) >= 6N*C(N-6,6) - 9N^2 + 171N.
Values of the bound: n=6: 128,249,892; n=7: 1,792,344,246; n=8: 15,542,511,552;
n=9: 97,860,696,102; n=10: 488,529,987,300.
At n=5: |F6a| = 2,034,900, intersection 1,500, union 4,068,300 (bound value 4,066,800).
At n=6: |F6a| = 64,127,700, intersection 5,508, union 128,249,892.

The exact value Z(n,6) = P(n^2) for n >= 7 supersedes this bound for n >= 7; the bound is kept
as an independent check.
