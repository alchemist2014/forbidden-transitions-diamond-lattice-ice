# Exact weight-five theorem

Theorem (n>=5, N=n^2).
  Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N,
  Z(n,N-5) = Z(n,5) (complement symmetry).

Proof status:
- q<=4 and q=4 conditions: PROVED (Lemma 1, complete-support theorem).
- component additivity: PROVED (SPARSE_LOCALIZATION_THEOREM.md, S4).
- sparse localization: PROVED (S3).
- dense reversal: PROVED (DENSE_REVERSAL_LEMMA.md).
- 4x4 classification: exhaustive, 129 sets, all q=4, 219/219 certificate containment.
- intersection S(n)=36N-573: verified n=5,6,7,8,9,10,12,15,40 by exact shift count. The forbidden
  relative displacements number exactly 573 and all lie in dx in [0,4], dy in [-6,-2]; hence for
  n>=7 reduction mod n is injective on them and the formula holds for all n>=7; n=5,6 checked directly.
- |F*| = 3N[C(N-5,5)+C(N-7,5)]: subfamilies within a translate have distinct S_b, and translates
  are disjoint since |B ∩ (B+w)| <= 3 < 5 for w != 0 (Cycle 16 lemma).
- n=5 exact Z(5,5)=3,602,625 verified by two independent enumerations (family union, and union
  over all 2026 qualifying sets).

Corollaries: Z(n,5) ~ N^6/10 = n^12/10; Z(n,5)/C(N,5)^2 ~ 1440/N^4.
Values: n=5: 3,602,625; n=6: 62,325,828; n=7: 569,324,385; n=8: 3,530,190,144.
