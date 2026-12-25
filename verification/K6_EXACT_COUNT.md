# Weight-six exact counting: admissible s-sets from the five-point shapes

Let S_b (b in 3 five-point certificates) be the 5-point supports. A 6-set s is admissible for
the five-point k=6 family if it contains some translate S_b + v.
Exhaustive counts (all C(N,6) 6-subsets):
  n=5: 1450   (naive 3N(N-5) = 1500, overlap 50)
  n=6: 3276   (naive 3348, overlap 72)
  n=7: 6370   (naive 6468, overlap 98)
Overlap = 2N in each case (50 = 2*25, 72 = 2*36, 98 = 2*49), hence
  |S_5| = 3N(N-5) - 2N = N(3N - 17).
The 147 (3N) distinct 5-point supports at n=7 confirm S_b+v are pairwise distinct.

## Exact size of the five-point k=6 family

Structure (exhaustive n=5,6,7): of the N(3N-17) admissible s, exactly N special ones contain three
of the A_b+v sets (union size 7); all others contain exactly one (union size 5). Hence
  |F6b| = (N(3N-17) - N) * C(N-5,6) + N * C(N-7,6)
        = N(3N-18) * C(N-5,6) + N * C(N-7,6).
Verified: n=5: 55,697,100; n=6: 2,402,651,160; n=7: 44,877,311,206.

## Union of the five-point family with its reversal at n=5

Exact computation (C, k6_union.c: all pairs of F6b and their reversals, sorted, deduplicated;
111,394,200 keys, 10.6 s):
  |F6b| = 55,697,100;  |F6b union R(F6b)| = 110,862,800;  |F6b cap R(F6b)| = 531,400.
Hence Z(5,6) >= 110,862,800 from the five-point family alone (before adding the six-point
shapes, the ten-point A and the diagonal-type sets).
