# The 54 forbidden transitions at n=3

Predicate: M(t)[x,y] = 1 iff t[x,y]+t[x-1,y]+t[x,y-1] <= 1, indices mod 3
(bit index convention of T3.npy: slot = 3*x + y).

Verified against T3.npy over all equal-weight pairs (48,620):
  - (s,t) with s=M(t) and |s|=|t|: 54 pairs, all with T3(s,t)=0. 
  - All 54 zeros of T3 are of this form (FN = 0).
  Confusion: TP 54, FN 0; the 48,566 nonzeros are true negatives.
  (Unfiltered, s=M(t) yields 512 pairs; only 54 have equal weight.)
  
Derivation from the cut theorem: for n=3 the positive-deficit cases are exactly
  (a,b,c,k)=(4,5,2,5) with Dmax=1 and (a,b,c,k)=(5,4,5,4) with Dmax=1 (27 each, 54 total).
For a violated cut of A one needs t = complement(A) and s = B(A) (the degree>=2 right vertices);
the condition "A = complement(supp t)" with "B(A)=s" is precisely the majority rule
(s=M(t)) when these are the only violated cuts. Verified computationally: the set generated
from cuts equals the 54 zeros, and equals {s=M(t), |s|=|t|}.

Orbits: under the 9 translations, 54 pairs form 6 orbits of size 9 (3 in weight 4, 3 in weight 5).
Complement (s,t) -> (complement s, complement t) swaps the classes.
