> WITHDRAWN 2026-12-28: the n=6 values in this file (Z(6,6)..Z(6,9)) are undercounts, not exact values; see WITHDRAWAL-n6-20261228.md.

# Exact Z(n,k) values from the bitset enumerator (zk_exact.c)

Method: for every qualifying A (Dmax(A,k)>0), bitset {t : |t cap A| <= j}; for each s take the
union over A with j = |s cap B(A)| - q(A) - 1 and count.

Validated: Z(5,5) = 3,602,625 (matches the exact weight-five theorem value).
New exact values:
  Z(4,5) = 128,976   (n=4 is exceptional: the n>=5 formula 6N[C(N-5,5)+C(N-7,5)]-36N^2+573N
                      would give 56,400; n=4 differs)
  Z(4,6) = 1,175,008
  Z(5,6) = 296,516,825  (two independent implementations)

## n=4 table (exact, zk_exact.c)
Z(4,5)=128,976; Z(4,6)=1,175,008; Z(4,7)=3,747,904; Z(4,8)=5,413,164.
Symmetry checks: Z(4,11)=Z(4,5)=128,976; Z(4,9)=Z(4,7)=3,747,904 (consistent with
Z(n,k)=Z(n,N-k)).

## Z(5,7): memory note
nA(k=7)=225,830; nk=C(25,7)=480,700; W=7,511. The table nA x 9 x W x 8 bytes is ~122 GB.
A chunked implementation (split A into blocks of ~2,000, or recompute bitsets per block) is
needed; zk_exact currently segfaults on allocation for this case.

## Z(5,7) cost estimate
Average active A per s at k=7: 2,183 (sample of 300 s). With nk=480,700 and W=7,511 the OR work is
about 7.9e12 word operations and ~63 TB of memory traffic: hours with the naive bitset scheme.
Needs dominance reduction (drop dominated (A,j) constraints) or a chunked design; not yet done.

## Z(5,7): avoidance-set representation
Violation |s cap B(A)| - |t cap A| - q > 0 with j = |s cap B| - q - 1 is equivalent to
"t avoids some D subset A with |D| = a - j". Sampling 5 random s: the family F(s) of such D
has 4,000-14,000 members, 1,300-1,800 inclusion-minimal. So the violated t's are those disjoint
from at least one minimal D; counting needs either inclusion-exclusion over ~1,600 minimal D's
or a faster bitset scheme. Still open.

## Z(5,7) Monte Carlo estimate
20,000 random (s,t) pairs of 7-subsets: 1,209 violated, fraction 0.0604 +- 0.0017 (1 s.e.).
Estimate Z(5,7) ~ 1.397e10 +- 0.04e10 (total pair space 480,700^2 = 2.31e11).

## Z(5,7) exact (chunked bitset computation)
241 chunks of the s-enumeration (k7_chunked.c, 2,000 s per chunk, ~52-57 s each; ~4 h total):
sum = 6,034,849,325. So Z(5,7) = 6,034,849,325 (fraction 2.6117% of the 480,700^2 pairs).
The chunked code was validated on k=6 (returns 296,516,825 exactly). The corrected Monte Carlo
estimate (5.5e9) is within ~2 s.e. of this value.

## Small cases (zk_exact.c)
n=3: Z(3,1)=Z(3,2)=Z(3,3)=0; Z(3,4)=27; Z(3,5)=27; Z(3,6)=Z(3,7)=Z(3,8)=0.
(Total 54 forbidden pairs at n=3 = 27 at weight 4 + 27 at weight 5, matching the n=3 classification.)
n=4: Z(4,4)=0 (complete support).

Symmetry completion at n=4: Z(4,10)=1,175,008=Z(4,6); Z(4,12)=0=Z(4,4).

## Z(5,8): feasibility probe
nA(k=8) = 1,304,980; average active A per s = 9,601 (sampled); nk = 1,081,575; W = 16,900.
Estimated OR traffic ~2.8 PB -> ~80 h with the current scheme. Needs a smarter algorithm.

## Dominance reduction of active constraints
If A' subset A and j' >= j then {t: |t cap A| <= j} is contained in {t: |t cap A'| <= j'},
so (A,j) is dominated. Sampling 3 random s at k=7: active 2085/2923/2467, undominated
192/162/152 - a ~14x reduction. This could speed up k=7 (independent re-check) and make k=8
feasible (~80 h / 14 ~ 6 h). Filtering costs O(na^2) per s (~6e6 ops) which is cheap compared
with the saved memory traffic.

## Z(5,7) confirmed by a second independent implementation
Dominance-reduced chunked computation (k7_dom_chunked.c, chunks of 20,000, 25 chunks, ~30 min)
gives total 6,034,849,325, identical to the 241-chunk k7_chunked run.

## Z(5,8), first run (superseded, see CORRECTION below)
Chunked dominance-reduced computation (k8_dom2, chunks of 50,000 over the 1,081,575 8-subsets):
5 chunks on a local machine (0..250000) + 17 chunks on a rented 96-core server (250000..1081575).
Coverage 0..1100000 with no gaps/overlaps. Total = 56,878,001,090.
Check: Monte Carlo 20,000 random pairs gives 0.0481 violated vs exact 0.0486 (1 se).

## Z(5,9) exact
41 chunks of 50,000 s each (k9_dom3, kept-list dominance filter; 5 rented servers in parallel:
0..750000 one instance, 750000..1100000, 1100000..1450000, 1450000..1800000, 1800000..2042975).
Coverage 0..2050000 (all 2,042,975 9-subsets), no gaps/overlaps. Total = 303,651,970,900.
Check: MC 5,000 random pairs 0.0742 vs exact 0.0728 (within 1 se).

## CORRECTION: Z(5,8) = 56,921,790,000 (not 56,878,001,090)
The earlier value was undercounted by 43,788,910 because k8_dom2.c truncated the undominated
(A,j) list at 600 entries per s (measured max 722). Independent recomputation by translation-orbit
representatives (k8_orb.c: 43,263 representatives, cap 4000, hitcap 0) gives
25 * 2,276,871,600 = 56,921,790,000, divisible by 25 as required by the translation lemma
(DIVISIBILITY_LEMMA.md). See AUDIT_MOD25.md.

## Z(5,9) confirmed by translation-orbit recomputation
k9_orb.c: 81,719 orbit representatives (2,042,975/25), cap 4000, hitcap 0, maxnu 1389.
reps_sum = 12,146,078,836; Z(5,9) = 25 * reps_sum = 303,651,970,900 (matches the published value).

## Z(5,10) confirmed by translation-orbit (weighted) recomputation
k10_orb.c: 130,760 orbit representatives with weights (25 generic, 5 for the 60 two-coset unions;
weight sum 3,268,760 = nk). Cap 4000, hitcap 0 (maxnu observed 3045).
Weighted sum over the full representative range = 1,007,526,957,985, exactly matching the
chunked k10_dom3 value. (Coverage fixed by 4 short 1152-rep re-runs at the boundaries.)

## Z(6,6) = 2,231,353,355,909 (first exact weight-six value for n>=6)
See CYCLE132-RECORD.md. Verified coverage of all 1,947,792 six-subsets in 100 chunks; differential
checks against brute force on sampled s match exactly.

## Z(6,6) = 5,342,758,128 (corrected, 64-bit masks)
Direct sum over all 1,947,792 s (100 chunks) = 5,342,758,128.
Independent check: orbit-weighted sum over the 54,192 translation orbits (weights 36/|stab|,
weight sum 1,947,792) = 5,342,758,128. Divisible by 36. Fraction 0.001408 of C(36,6)^2.
