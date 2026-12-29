# Forbidden transitions and complete-support sectors in periodic diamond-lattice ice transfer matrices

Structural results on the layer transfer matrix T_n of the diamond-lattice torus (Eulerian
orientations / ice-rule configurations), exact small-torus counts, and a complete-support
classification of its weight sectors.

## Prior work used here

- The layer transfer matrix T_n is the hexagonal-monolayer transfer matrix of cubic ice. It is
  constructed by Li, Cen, Wang and Yang, Phys. Rev. B 110, 195414 (2024), arXiv:2404.13897, where
  it is shown to be block diagonal by the number of up arrows (Eq. (13) there); the same operator
  is used by Chen and Ran, arXiv:2608.07613. In two dimensions the block structure is Baxter's
  line-conservation (Exactly Solved Models, Sec. 8.3).
- The cut criterion is Gale's feasibility theorem (Pacific J. Math. 7, 1957), or max-flow/min-cut,
  applied to the layer network.
- The matroid statement is a corollary of Murota, Discrete Convex Analysis (2003), Theorem 4.15,
  and Schrijver, Combinatorial Optimization (2003), Theorem 39.6; see also Frank and Murota,
  Math. Program. 195 (2022), Sec. 2.

## Results

- Block structure by Hamming weight (flux conservation): every nonzero entry of T_n has |s| = |t|;
  Eq. (13) of Li et al. (2024).
- Complement symmetry: T_n(s,t) = T_n(1-s,1-t).
- Integral bipartite flow characterisation of the support of T_n (cut criterion; Gale 1957).
- Deficit formula Dmax(A,k) = min(k,b) - max(0,k+a-N) - q(A), q(A)=a-d;
  first forbidden weight f(2)=infty, f(3)=4, f(n)=5 for all n>=4.
- Complete-support theorem: for n>=4 the weight-k block has complete support iff min(k,N-k)<=4
  (N=n^2); exactly ten complete sectors and N-9 sectors with forbidden transitions.
- Exact n=3 classification: 54 forbidden equal-weight pairs (27 at weight 4, 27 at weight 5),
  six translation orbits of size 9, characterisation s = M(t) (majority rule).
- Exact counts: |E_1|=6, |E_2|=2970 (two independent methods), |E_3|=21,031,880,148 = tr(T_3^3);
  T_3 has 512 states, 48,566 nonzeros; the 54 missing same-weight transitions are listed in data/.
  The number 2970 also equals the fourth term of OEIS A054759 (square-lattice torus), a coincidence.
- Quantitative: Z(n,5) >= 6*C(n^2-10,5) for n>=5; Z(4,5) >= 756.
- Exact counts of forbidden pairs: n=5 for k=5 to 10, n=6 for k=6 to 9 and Z(7,6), listed in
  `verification/EXACT_TABLE.md`. To rerun or extend them see `REPLICATE.md`.
- Recount: `recount/recount.c` decides every pair (s,t) separately by a bipartite b-matching and
  confirms Z(5,5), Z(5,6), Z(5,7), Z(6,6), Z(6,7) and Z(7,6) in full (see `recount/README.md`).
  Z(6,8) and Z(6,9) have not been recounted in full.

## Contents

- `paper/main.tex`, `paper/main.pdf` (8 pages), `paper/references.bib`
- `src/`: ice_enum.py (brute force n=1,2), ice_transfer.py (layer transfer n=1,2),
  ice_n3.py (n=3 transfer matrix and trace), f_sector.c (subset enumeration)
- `data/`: SECTOR_VALIDATION.json, MISSING_54_ENTRIES.csv, GENERAL_SECTOR_TESTS.csv,
  FORBIDDEN_WITNESSES.json
- `verification/`: written proofs (flux conservation, cut/flow lemma, lower bound, complete
  support theorem, majority-rule characterization), zcount3.c, flow3.c, EXACT_TABLE.md, and
  LITERATURE_SEARCH_20261228.md (the literature search of December 2026)
- `recount/`: recount.c, README.md and the raw r_*.txt outputs
- `REPRODUCE.sh`, `requirements.txt`, `CHECKSUMS`, `METHODOLOGY.md`

## Reproduce

    bash REPRODUCE.sh

runs the small enumerations (n=1,2 expected 6 and 2970) and rechecks the n=3 transfer matrix
trace (21,031,880,148) and the 54 missing transitions. Requires Python 3 with numpy.

## AI disclosure

The mathematics, proofs and computations were produced in an AI-assisted research campaign
(Hermes Agent with DeepSeek V4.1 Flash 1214, with independent adversarial reviews also by the
model; the counting program zcount3.c and its checks were written with Claude, Anthropic, and so
was the recount program recount.c) under the direction of Jamar Johnson. All claims were
cross-checked by independent computations where possible. Independent human review is pending.

## Citation

See CITATION.cff. License: Apache-2.0 (code), CC BY 4.0 (manuscript).
