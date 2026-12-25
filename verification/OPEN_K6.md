# Weight-six: proven pieces and open questions (as of Cycle 36)

Proven (published v5):
- Z(n,6) >= N*C(N-7,6) + 3N*C(N-6,6)  (A7 family and three hexagon q=5 shapes; disjoint s-sets).
- Max-flow verified at n=5 (60/60 and 45/45 infeasible).

Computational findings at n=5:
- qualifying (q<=5, b>=6, a<=19): 20,505; dense 2,960 (1,800 full-row -> reversal sparse;
  1,160 all-partial, diagonal-type, q = n = 5).
- diagonal + 2 points (a=7,d=2,q=5,b=6) violates k=6 (max-flow 30/30).
- 21 translation classes of 6-point q=5 shapes in a 6x6 box (only 3 in the 4x4 box).

Open:
- Localization for q=5 at n=5 (q = n case, diagonal-type) and for n>=6 (q=5<n).
- Exact Z(n,6); overlaps among the k=6 families.

## Reversal of the all-partial dense q=5 sector at n=5
The 1,160 all-partial dense q=5 sets have reversals A'=I(R\B(A)) that are again q=5 (distribution
a' 7..19, b' 6..15). So the q=5 all-partial sector is closed under reversal; dense reversal does
not map it to the q=4 sparse family.
