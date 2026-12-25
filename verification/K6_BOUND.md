# Weight-six lower bound (proved)

For n>=5, N=n^2: Z(n,6) >= N * C(N-7,6).

Proof. Let A7 be the 7-point witness (a=7, d=3, q=4, B(A7)=B, |B|=6). For a translate v put
s = B + v and let t be any 6-subset of Z_n^2 \ (A7+v). Then
D(A7+v; s, t) = |s ∩ B(A7+v)| - |t ∩ (A7+v)| - q = 6 - 0 - 4 = 2 > 0,
so (s,t) is forbidden. The s-sets B+v are pairwise distinct (|B ∩ (B+w)| <= 3 < 6 for w != 0),
so the family is disjoint: |F6| = N*C(N-7,6).
Values: n=5: 464,100; n=6: 17,100,720; n=7: 257,043,514; n=8: 2,322,448,128.
(Reversal R(F6) may double this; overlap not computed.)

## Improved bound (Cycle 39)

All 6-point subsets of the 6x6 box with d=1, b=6 (q=5) fall into 21 translation classes whose
B-sets fall into 15 translation classes; max |B cap (B+w)| = 4 < 6, and B(A7) is not among the
15. For each class, s = B+v and t any 6-subset of the complement of the corresponding shape+v
give D = 6-0-5 = 1 > 0. Disjointness of s-sets gives
   Z(n,6) >= N*C(N-7,6) + 15N*C(N-6,6)   (n>=5; at n=5: 464,100 + 15*25*27,132 = 10,638,600).
Max-flow check at n=5: 40/40 random samples from the 6x6 shapes are infeasible.
Values of N*C(N-7,6)+15N*C(N-6,6): n=5: 10,638,600; n=6: 337,739,220; n=7: 4,737,937,204.

Asymptotics: N*C(N-7,6) + 15N*C(N-6,6) ~ 16N^7/720 = N^7/45 (1+o(1)), N = n^2.

Max-flow check: 30/30 sampled pairs from the five-point-certificate k=6 family
(s = S_b+v plus one extra point, t a 6-subset of comp(A_b+v), D = 5-0-4 = 1 > 0) are infeasible.
