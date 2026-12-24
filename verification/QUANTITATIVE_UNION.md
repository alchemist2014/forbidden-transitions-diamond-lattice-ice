# Translated triangular witnesses: disjointness check and improved bound

The triangular witness A_n = {(x,y): 0<=y<=3, -y<=x<=0 mod n} has N=n^2 distinct translates
(no nontrivial translational stabiliser). For each translate A and every ordered pair (s,t)
with |s|=|t|=5, supp(t) disjoint from A and supp(s) subset B(A) (|B(A)|=6 for n>=5), the cut
A is violated (D=1), so T_n(s,t)=0.

Question: do different translates give overlapping families?
Computed by explicit set union (exhaustive over the family):
- n=4: 16 translates, family size 756 each, union 12,096 = 16*756 (no overlap)
- n=5: 25 translates, family size 18,018 each, union 450,450 = 25*18,018 (no overlap)
- n=6: 36 translates, family size 394,680 each, union 14,208,480 = 36*394,680 (no overlap)
Hence for n=4,5,6:  Z(n,5) >= 6*n^2*C(n^2-10,5)  (n=5: 450,450; n=6: 14,208,480).
Conjecture (not proved): the translates' families are disjoint for all n>=5, giving
Z(n,5) >= 6*n^2*C(n^2-10,5) ~ n^6/20.
The disjointness proof would need: a pair cannot satisfy two translated conditions, i.e.
for distinct translates A,A' the relation (B(A) ∩ B(A')) with t disjoint from A∪A' cannot
support |s|=5. Verified computationally only for n<=6.
