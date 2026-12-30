# Reach-lemma check (k = 6), 2026-12-29

Code: `reach.cpp` (single file, g++ -O2). Modes:
  ./reach reach n           exhaustive over all s-types that carry a witness (|s| = 6)
  ./reach wrap  n           same + difference-set (E-set) diagnostics
  ./reach sample n T seed   random forbidden pairs, coincidence component diameters
  ./reach diam  n T seed    coincidence component diameters (s, t drawn from the type list)
  ./reach diam2 n T seed    same, offset chosen so a t point lands inside an s-box
  ./reach pair  n <12 coords>  one explicit pair: witnesses, forbidden status, diameters

Witness enumeration reproduces desk-check/z6.cpp exactly: all 847 normalised subsets of the
5x5 box with q <= 5 and |B| > q; a witness is (A + w) with h = |s cap (B(A)+w)| >= 5 and
h > q(A), tau = h - q(A) - 1.  Cyclic L_inf diameter = smallest d such that the point set lies
in a translate of [0,d]^2 (independent x/y cuts, d = n - largest cyclic gap).

## Results

s-types with a witness (exhaustive), n = 7..24: 6*(n^2 - 5) + 130 types
(394, 484, 586, 700, 826, 964, 1114, 1276, 1450, 1636, 1834, 2044, 2266, 2500, 2746, 3004,
3274, 3556 for n = 7..24).  Every one carries at least one witness; max witnesses per s = 476
(the dense type: 6 points in a 6x6 box).

Quantities, identical for every n in 7..24 (no n-dependence at all):

  max cyclic diameter of a single witness set A+w                     4
  max cyclic diameter of the union of two witness sets of the same s  6
  max cyclic diameter of the union of all witness sets of the same s  6
  max cyclic diameter of the union of all 5x5 boxes B' with |s cap B'| >= 5   7
  R_s violations (B' not inside [min c1 - 8, max c1 + 8]^2, c1 a cluster)    0
  max cyclic diameter of A_i - c2 (witness set minus a t-cluster shape)      8
  max cyclic diameter of (union_i A_i) - c2                                 10
  wrap events (image in Z_n^2 smaller than the lifted integer set)           0

Coincidence graph (points of s union t, edge if in a common 5x5 box with >= 5 of s or >= 5 of t):
  n = 7..13 (20,000 sampled forbidden pairs each): max component diameter 6,7,8,8,9,10,10
  n = 21, 24, 30: 20,000,000 + 3,000,000 + 3,000,000 sampled pairs each -> max 12
  (witness-box variant, "joined when in a common witness box": max 6)

## Verdict

* Lemma R holds; the bound 20 is right and very loose.  The witness sets never leave a window
  of diameter 6; the union of all qualifying 5x5 boxes has diameter 7; the largest connected
  coincidence set has diameter 12.  No witness box ever falls outside R_s.
* Difference sets A - c2 (the E-sets of Lemma P) have diameter <= 10, so no wrap for n >= 11.
  For n = 21..24 the wrap count is 0 and the max E-diameter is 10.
* The "24" of the Remark is an artifact of bounding span(R_s) = 20 plus span(c2) = 4; the
  honest bound is 12 for coincidence components, 10 for the E-sets.  Nothing in 21..24 wraps.
* Z(n,6) = P(n^2) confirmed for n = 7..24 from the tabulated values (diff 0); n = 6 differs
  by -388,800.
