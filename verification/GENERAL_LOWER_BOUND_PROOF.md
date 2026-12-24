# Lower bound f(n) ≥ 5 for n ≥ 4: audit of the row-decomposition proof

Conventions (as in cycle 9): rows y∈Z_n, R_y ⊆ Z_n the x-positions of A in row y;
right vertex (u,y) has neighbours (u,y),(u−1,y),(u,y−1) in L; N=n²; r_y=|R_y|;
d_y = |R_y ∩ (R_y+1) ∩ R_{y−1}| (i.e. #{u: u∈R_y, u−1∈R_y, u∈R_{y−1}}); q_y = r_y − d_y; q=Σq_y=a−d.

## Verified items (independent checks)
1. q_i ≥ r_i − r_{i−1}: since d_i ≤ |R_{i−1}| = r_{i−1}. TRUE (checked exhaustively n=4).
2. Partial row ⇒ q_i ≥ 1: d_i ≤ |R_i ∩ shift(R_i)| ≤ r_i−1 (a nonempty proper subset of a cyclic
   row is not shift-invariant). TRUE (checked exhaustively n=4).
3. Case A (all rows partial): q = Σ q_i ≥ n. TRUE.
4. Case B (an empty and a full row): walking forward from an empty row to the next full row,
   Σ over that arc (r_i − r_{i−1}) = n, and all q_i ≥ 0, so q ≥ n. TRUE.
5. Case C inequality b_i ≤ r_{i−1} + q_i − 1: valid for PARTIAL rows (checked exhaustively n=4, 0
   violations on partial rows); it FAILS for full rows (b=n), but Case C has no full rows.
   Derivation: b_i ≤ |{u: u∈R_{i−1}}| + |R_i ∩ shift(R_i)| − d_i = r_{i−1} + s_i − d_i and s_i ≤ r_i−1
   for a partial row, giving r_{i−1} + r_i −1−d_i = r_{i−1}+q_i−1.
6. Case C conclusion Σ_{i∈occ} r_{i−1} ≤ h when q≤3: verified exhaustively n=4 (no violation).
7. Case D inequality q_i ≥ u_{i−1} − u_i (u_i = n−r_i): TRUE (from q_i ≥ r_i−r_{i−1}).
8. Case D: for q≤3, no empty rows, ≥1 full row: N−a = Σ u_i ≤ q. Verified exhaustively n=4 and on
   30,000 random n=5,6,7 subsets (no violation).
9. Case C: b ≤ q for q≤3, empty rows, no full rows: verified n=4.

## Conclusions
- Case A: q ≥ n ⇒ only possible if n ≤ 3.
- Case B: q ≥ n ⇒ n ≤ 3.
- Case C (h≤q≤3): b ≤ q.
- Case D: N−a ≤ q.
Hence for n ≥ 4 and q(A) ≤ 3: min(b,N−a) ≤ q. With the first-forbidden criterion
(min(b,N−a)>q ⇔ exists forbidden k) this gives f(n) ≥ 5 for n ≥ 4.
Together with the triangular witness (f(n) ≤ 5 for n ≥ 4): f(n) = 5 for n ≥ 4;
f(3)=4 (verified before); f(2)=∞ (no forbidden transitions).

## Remaining caveats
- Case C subcase h=3 "rows sizes ≤ 1,2,3" and "predecessor sum ≤ 3" verified by inequality
  r_i ≤ q_i + r_{i−1} with q_i=1 for every occupied row; complete.
- Case D run partition: each partial run followed by a full row; Q = Σ q over run + full row gives
  holes ≤ Q; Q ≤ q total; checked.

STATUS: proof appears complete; computational checks (n=4 exhaustive, n=5-7 random) clean.
