# Exact Z(5,6) = 296,516,825

Method (k6_exact_n5.c, OpenMP, 25 s): enumerate the 21,480 qualifying subsets A of Z_5^2
(Dmax(A,6) = min(6,|B|) - max(0, 6+a-25) - q > 0), precompute for each A and j=0..6 the bitset
{t : |t cap A| <= j} over the 177,100 six-subsets, then for each s (177,100 of them) take the
union over A of the bitsets with j = |s cap B(A)| - q(A) - 1 >= 0 and count. Summing over s gives
the exact number of violated weight-six pairs.

Result: Z(5,6) = 296,516,825.

Checks: >= lower bound 110,862,800 (five-point family with reversal); > union over the 225
inclusion-minimal sets (60,639,000); fraction of all pairs C(25,6)^2 = 31,364,410,000 is 0.945%.

## Second independent computation (t-loop)

k6_exact_n5_b.c: for each t (177,100) and each qualifying A, m = q(A) + |t cap A| + 1; take the
union over A of {s : |s cap B(A)| >= m} (bitsets over s, 4,305 distinct B sets). Result:
Z(5,6) = 296,516,825, identical to the s-loop computation. (An earlier run gave 582,035,750
because |t cap B| was used instead of |t cap A|; fixed.)
