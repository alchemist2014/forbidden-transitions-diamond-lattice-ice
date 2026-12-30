# Changelog

## v1.4.0 (2026-12-30) - review fixes
- Two symbol slips in the reduction after Lemma 5 fixed: |s cap C| = 0 reads |I(s) cap C| = 0;
  D(C'; t, s) > 0 reads D(C'; s, t) > 0.
- Lemma 5: the four reduced certificates are written out (A_b for b in {(-2,3),(0,1),(0,3)} and
  A_7), all with q = 4, B(A_b) = S_b, B(A_7) = B_0.
- Lemma 6 (locality): the step q(A) >= 4 now has a proof: A is inside a box of side 5, which
  misses a row when n >= 6, so each component A_i of A has an empty row and, as in the proof of
  Lemma 3, lies in a box of side at most q(A_i) <= 3, where the 512-subset check gives
  |B(A_i)| <= q(A_i); additivity over components gives |B(A)| <= q(A), a contradiction. The
  check program is shipped as verification/q3check.c (3x3: 512 subsets, 160 with q <= 3, 159
  nonempty, none with |B| > q; 5x5: 3,020 with q <= 3, 3,019 nonempty, none with |B| > q).
- Lemma 7: Q(0) = 0 is derived from |G| = N A(N) and |G cap R(G)| = N B(N); the remark
  "since 13 < n" is corrected to "since 13 <= n" plus "since n >= 25 the 25x25 squares embed".
- Lemma 4: the reversed cut is given with its left part I(R \ B(A)) and right part I(L \ A);
  the cut capacity is written D - r(A) + e(A, R \ B) + c(B) (the D - r(A) term was missing in the
  Lemma 4 proof of v19; the statement and the conclusion are unchanged).
- Wording: v = (a, b) named in the translate-intersection parenthetical; Theorem 7 statement
  says the values at 7 <= n <= 24 are computed and equal P(n^2); "components of the auxiliary
  graph of Lemma 3"; q3check.c listed in the reproducibility paragraph and in README.
- No result, value or credit changed.

## v1.3.2 (2026-12-29) - new proof that Z(n,6) is a polynomial
- Lemmas 6 and 7 replaced. The previous argument treated the sixth point of s as if it interacted with only
  one of the two clusters. The new proof splits each state into its core (the points in 5x5 boxes holding at
  least five of its points) and at most one further point, and shows that Z(n,6) is N times a polynomial of
  degree at most 7 for every n >= 25. It needs no computer check of wrap-around; reach-check/ is kept only as
  an extra check. Written by Claude (Anthropic).
- Theorem 7: eight exact values (n = 25..32) and Q(0) = 0 fix the polynomial; 7 <= n <= 24 are exact values.
- Section 4: the simplification of the deficit is written out (2a-2b-c = -q(A)). Section 12: an unfinished
  sentence about R(F) corrected. Weight-six values moved to a table. No value, bound or theorem statement
  about Z changed.

## v1.3.1 (2026-12-29) - second review round (fresh reviewer on v1.3.0)
- Lemma 4 (reversal at cut level): the proof now justifies that the minimum cut is attained at
  B = B(A) (since c(v) in {1,2}: min(c(v), deg_A(v)) = c(v) for deg_A >= 2 and = deg_A(v) for
  deg_A <= 1). Statement unchanged.
- Reduction after Lemma 5 (six shapes): full case split in both directions written out
  (|s cap B(A*)| = 5 -> q = 4, S = s cap B(A*) = S_b + w, b + w in B(A^(b)) + w subset B(A*) \ S
  since B(A_7) = B_0, so b + w not in s; |I(t) cap B(C)| = 5 -> R(F*_k); >= 6 -> E). E is now
  defined as the pairs with a certificate A in a box of side <= k-1 and |s cap B(A)| >= 6, or a
  certificate C with |I(t) cap B(C)| >= 6; E is closed under R.
- Lemma 6 (reach): stated for n >= 21 (was n >= 5, where R_s can wrap); the missing fact is
  added (A union S has span <= 3 for all 219 certificate pairs, so A + w and the five points
  lie in a common 5x5 box).
- Lemma 7: the degree-8 accounting of |G| is written out (N|T(c_1)| terms); the five parameters
  of part (ii) are named; the s-type definition is given (6-sets carrying a witness, 6(n^2-5)+130);
  the text says the sets of (ii) have span <= 10 while the diameter 12 is a coincidence component.
- Section 2 notation: B(A) = {deg_A >= 2}, C(A) = {deg_A = 1}, d(A), q(A), D(A;s,t) defined
  explicitly.
- n = 5: the qualifying criterion is stated (min(6,|B|) - max(0, 6+|A|-N) - q > 0, 21,480 sets;
  the plain count q <= 5, |B| > q on Z_5^2 is 25,996).
- The parenthetical about the earlier weight-six counts is corrected: the 21 translation classes
  and 15 B-classes of the 6x6 box are right; the 21 literal minimal subsets of the 5x5 box are
  3 translation classes.
- Theorem 6 statement says 7 <= n <= 20 computed directly, n >= 21 from Lemma 7 / Theorem 7.

## v1.3.0 (2026-12-29) - review corrections
- CORRECTION (present since v18): the weight-six lower bound counted translates as distinct
  shapes. The 21 inclusion-minimal six-point subsets of the 5x5 box are 3 translation classes
  (multiplicities 6, 9, 6), and the 33 five-point subsets are 3 classes (the certificates A_b).
  The family is therefore 3N C(N-6,6) (not 21N C(N-6,6)); the type pairs are 9 (not 441); the
  forbidden relative displacements are 171 (diagonal 17, off-diagonal 20; not 8517); and the
  bound is Z(n,6) >= 6N C(N-6,6) - 9N^2 + 171N for n >= 6 (not 42N C(N-6,6) - 441N^2 + 8517N).
  What it affected: the lower-bound paragraph after the weight-five formula and the paragraph
  after the 5x5 box enumeration in Section "Weight six", and the notes K6_OVERLAP.md,
  K6_EXACT_ROADMAP.md, INDEX-20261224.md, FINAL-SUMMARY-20261225.md, STATUS-20261224-LATE.md,
  BOX5_CLASSIFICATION.md, GENERAL_K_FAMILIES.md. What it did not affect: the exact values
  Z(n,5) (573) and Z(n,6) = P(n^2), the growth theorem, Lemma 3, Lemma 4, Lemma R, Lemma P,
  the polynomial P, or any exact count. In the same passage the bound
  Z(n,6) >= N C(N-7,6) + 15N C(N-6,6) (from the 21 six-point translation classes of the 6x6 box
  and their 15 B-classes) stands; the overlap constant there is <= 5, not <= 4.
- Lemma 3 proof completed: q is at least the number of partial rows and of partial columns
  (run count in each row), a full row with an empty row forces q >= n (telescoping), a full
  column meets every row; the cut-level reversal lemma (D(A';I(t),I(s)) > 0 for A' = I(R\B(A)))
  is now stated and proved (Lemma 5); the 3x3 finite check has 160 subsets, 159 nonempty.
- Theorem 4: the missing reduction from Lemma 3's box of side <= k-1 to Lemma 4's 4x4 box is
  written out (|s cap B(A*)| = 5 forces q(A*) = 4; empty row -> side <= 4; full row -> reversal).
- Lemma R stated for n >= 5 (it was n >= 25 while Lemma P uses it at n = 21..24).
- Lemma P rewritten: witnesses and thresholds defined, the membership expansion written out,
  canonical clusters fixed, the degree bound and the multiple-cluster correction stated, and the
  finite check for 21 <= n <= 24 given in full (s-types 6(n^2-5)+130, diameters 4, 6, 7, 8, 10,
  12, 0 wrap events at n = 21..24; code growth/reach-check/reach.cpp, output RESULTS.md).
- Theorem 5 (next term) is now stated for k = 5, 6 only (proved from the exact weight-five
  formula and from P); for general k it is a conjecture derived by Claude.
- Theorem 6 and Theorem 7 proofs restructured: Theorem 7 gives one polynomial Q of degree <= 8
  for n >= 21, pinned by the nine values at 21..29; Theorem 6 adds the direct values 7..20.
- New code: growth/reach-check/, growth/review-fix/ (shapes5.c, f6a.c).

## v1.2.0 (2026-12-29)
- Growth theorem (Hermes Agent with DeepSeek V4.1 Flash 1214; checked by Claude, Anthropic): for
  fixed k >= 5 and n >= k, Z(n,k) = (12 + O(1/N)) N C(N,k-5) C(N,k), N = n^2, via the
  localization lemma, the six-shape classification (129 sets in the 4x4 box, 219 5-subsets,
  219/219 reduced certificates) and the counting bound.
- Next term (Claude): Z(n,k) = 12 N C(N,k-5) C(N,k) [1 + (32k-250)/(3N) + O(1/N^2)].
- Exact weight-six polynomial (Claude): 180 Z(n,6) = 3N^8 - 103N^7 - 693N^6 + 91955N^5
  - 2012478N^4 + 21147068N^3 - 110310972N^2 + 262986120N for all n >= 7 (threshold n >= 25
  proved; verified by exact computation for 7 <= n <= 24).
- New values Z(n,6) for n = 9..24; Z(8,6) confirmed by the box method Z = 2|G| - |G cap R(G)|.
- New code in growth/: z6.cpp, z6big.cpp, box6.c, mcsample.c, e_count.py, values-z6.txt.

## v1.1.0 (2026-12-28)
- Adds `recount/recount.c`, a second program that decides every pair (s,t) separately by a
  bipartite b-matching; full totals agree for Z(5,5), Z(5,6), Z(5,7), Z(6,6), Z(6,7) and Z(7,6).
  Z(6,8) and Z(6,9) have not been recounted in full.
- Credits earlier work: the layer transfer matrix and its block structure are Li, Cen, Wang and
  Yang (2024), Eq. (13), and Chen and Ran (2026); the cut criterion is Gale's feasibility theorem;
  the matroid statement is a corollary of Murota (2003), Theorem 4.15, and Schrijver (2003),
  Theorem 39.6 (see also Frank and Murota 2022, Sec. 2).
- Adds the expected literature references (Nagle 1966, 1974; Pauling 1935; DiMarzio and Stillinger
  1964; Baxter 1970; and the entropy papers) and a dated literature search summary.
- Notes that 2970 also equals the fourth term of OEIS A054759, a coincidence.

## v1.0.0 (2026-12-24)
- Initial release: flux conservation, complement symmetry, cut/flow criterion, deficit formula,
  first-forbidden-sector and complete-support theorems (n>=4), exact n=3 classification,
  exact counts for n=1,2,3, quantitative weight-5 bound, proof notes and code.
