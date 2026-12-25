# Weight-six lower bound (proved)

For n>=5, N=n^2: Z(n,6) >= N * C(N-7,6).

Proof. Let A7 be the 7-point witness (a=7, d=3, q=4, B(A7)=B, |B|=6). For a translate v put
s = B + v and let t be any 6-subset of Z_n^2 \ (A7+v). Then
D(A7+v; s, t) = |s ∩ B(A7+v)| - |t ∩ (A7+v)| - q = 6 - 0 - 4 = 2 > 0,
so (s,t) is forbidden. The s-sets B+v are pairwise distinct (|B ∩ (B+w)| <= 3 < 6 for w != 0),
so the family is disjoint: |F6| = N*C(N-7,6).
Values: n=5: 464,100; n=6: 17,100,720; n=7: 257,043,514; n=8: 2,322,448,128.
(Reversal R(F6) may double this; overlap not computed.)
