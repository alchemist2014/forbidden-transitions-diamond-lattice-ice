# Minimal weight-six obstruction shapes in the 4x4 box

Exhaustive over the 823 subsets of {0..3}^2 with q<=5 and |B|>q; minimal (by inclusion) subsets
that can violate a weight-6 cut (min(6,b)-q>0) number 24:
 16 of type (q=4, a=5, b=5)  (the five-point certificates S_b, already used at k=5)
  8 of type (q=5, a=6, b=6)  in 3 translation classes (multiplicities 2,4,2):
   A = {(0,0),(0,1),(1,0),(1,1),(1,2),(2,1)},  B(A) = {(0,1),(1,0),(1,1),(1,2),(2,1),(2,2)}
   B = {(0,2),(0,3),(1,0),(1,1),(1,2),(2,0)},  B(B) = {(0,3),(1,1),(1,2),(1,3),(2,0),(2,1)}
   C = {(0,1),(0,2),(1,1),(2,0),(2,1),(3,0)},  B(C) = {(0,2),(1,1),(1,2),(2,1),(3,0),(3,1)}
Each has a=6, d=1, q=5, b=6. The three B-sets are pairwise non-translate; each has
|B ∩ (B+w)| <= 3 for w != 0 (so translates are disjoint).

Consequence: for k=6, s=B(X)+v, t any 6-subset of comp(X+v) gives D = 6-0-5 = 1 > 0, so
   Z(n,6) >= N*C(N-7,6) + 3N*C(N-6,6)   (families with distinct s-sets: A7's B plus the 3 new).
(Values: n=5: 464,100 + 3*25*C(19,6) = 464,100 + 2,034,900 = 2,499,000; n=6: 17,100,720 + 3*36*C(30,6).)

## Update: the 3 classes are box-limited

Enumerating all 6-subsets of a 6x6 box with d=1, b=6 (q=5) gives 21 translation classes, so the
3 classes found in the 4x4 box are not exhaustive for k=6. The k=6 minimal-obstruction
classification needs the same universal-localization argument as k=5 (which used q=4 < n); for
q=5 the inequality q<n fails at n=5, so the localization question is open.

## n=5 density split for q<=5 (C enumeration)

qualifying (q<=5, b>=6, a<=19) at n=5: 20,505; dense (all 5 rows and 5 cols occupied): 2,960
(2,935 with q=5). Of the dense ones, 1,800 have a full row, and exactly those have reversal
A'=I(R\B(A)) with an empty row (1,800). The remaining 1,160 dense sets have no full row: all
rows partial with q = 5 = n (each row contributes exactly 1), a case that cannot occur for
q=4 < n. Handling these is the remaining obstruction to a k=6 localization.

## The 1,160 all-partial dense q=5 sets at n=5

(a,q,b) distribution starts (7,5,6)x25, (8,5,6)x50, (8,5,7)x25, (9,5,6)x25, ... (10,5,10)x5.
Samples: {(0,0),(0,4),(1,3),(1,4),(2,2),(3,1),(4,0)} - a diagonal staircase
{(x,-x) : x in Z_5} plus extra points. These are new k=6 obstruction shapes (not in the k=5 list)
and have no full row, so the dense reversal does not turn them sparse.

## Diagonal-type k=6 obstructions (n=5)

The diagonal D_n = {(x,-x)} has a=n, d=0, q=n, b=n: for s=B(D), t disjoint, D = n - n = 0, so the
bare diagonal does not violate k=6 at n=5. Adding two points (a=7, d=2, q=5, b=6), e.g.
A = {(0,0),(0,4),(1,3),(1,4),(2,2),(3,1),(4,0)}, gives D = 6 - 0 - 5 = 1 > 0 with s = B(A).
Max-flow check at n=5: 30/30 infeasible. Note q = n = 5 at n=5; for n >= 6 the diagonal has q=n>5.
