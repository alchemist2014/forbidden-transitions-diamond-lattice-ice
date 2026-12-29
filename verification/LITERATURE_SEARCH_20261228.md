# Literature search, 2026-12-28

This dated summary replaces the partial audit of 2026-12-24 (kept at the end of this file).
Search performed 2026-12-28 (read-only).

Question: is the material of this paper already in the literature?

## Sources searched

- arXiv API: 41 queries (diamond lattice and ice; Eulerian orientations; transfer matrix; six-vertex;
  ice-type; b-matching; polymatroid; M-convex; gammoid; spin ice; Coulomb phase; and others).
- OpenAlex: 45 queries, including the full forward-citation lists of Nagle 1966 (292 citing works),
  Lieb 1967 (889), Baxter 1970 (237), Isaev-McKay-Zhang 2025 (13), Srimani-Verstraete-Yang 2026
  (8), Chen-Ran 2026 (6), Li et al. 2024 (6), Xu-Lin-Zhang 2026 (5), Berg et al. 2007 (58),
  Ferreyra-Grigera 2018 (10).
- Crossref: bibliographic queries and DOI lookups.
- zbMATH Open: 29 queries.
- OEIS: JSON queries for every number in the paper and for text.
- Stack Exchange API (MathOverflow, Math StackExchange, Physics StackExchange).
- Web search and page reads; backward and forward citations followed from Nagle 1966, Lieb 1967
  and arXiv:2409.04989.

## Known, and cited in the paper

- The layer transfer matrix of cubic ice (diamond lattice) and its block structure by the number
  of up arrows: Li, Cen, Wang and Yang, Phys. Rev. B 110 (2024) 195414, Eq. (13); the same
  operator is used by Chen and Ran, arXiv:2608.07613. In two dimensions the block structure is
  Baxter, Exactly Solved Models in Statistical Mechanics, Sec. 8.3 (line-conservation).
- The cut criterion: Gale's feasibility theorem, Pacific J. Math. 7 (1957) 1073-1082, or
  max-flow/min-cut.
- The matroid statement: a corollary of Murota, Discrete Convex Analysis (2003), Theorem 4.15,
  and Schrijver, Combinatorial Optimization (2003), Theorem 39.6; see also Frank and Murota,
  Math. Program. 195 (2022), Sec. 2.
- Residual entropy of ice: Pauling 1935; DiMarzio and Stillinger 1964; Nagle 1966 and 1974;
  Lieb 1967; Baxter 1970 and 1982; and the numerical, tensor-network and rigorous-bound papers
  cited in the paper.

## Not found in the sources searched

- the complete-support threshold: for n >= 4 the weight-k block has complete support iff
  min(k, n^2-k) <= 4;
- the classification at n = 3 (54 forbidden pairs, majority-complement rule);
- the exact counts Z(n,k);
- the weight-five formula.

## OEIS

Null for 6, 2970, 21031880148; 3602625; 296516825; 62325828; 6034849325; 56921790000;
303651970900; 1007526957985; 10646442936; 204773558829; 766686242412; 25292460967686;
465939683762904; 569324385; 3530190144; and for the pairs and triples tried.
The single number 2970 also occurs in OEIS A054759 (Eulerian orientations of the n x n
square-lattice torus; its fourth term) and in A358177 (the 4-dimensional hypercube), a
coincidence.

## Blocked or access-limited

Some publisher pages returned HTTP 502 or 503, and one citation API returned HTTP 429. Those
were recorded as blocked, not as absent. The search is a negative result, not a proof of
absence.

---

The 2026-12-24 audit (superseded):

- arXiv all:"diamond lattice" AND all:"ice": orbital ice / Coulomb phases (physics), no
  transfer-matrix support results for Eulerian orientations.
- arXiv all:"ice-type" AND all:"Eulerian orientations": Isaev-McKay-Zhang 2409.04989 and
  "Cumulant expansion for counting Eulerian orientations", no support-classification theorem.
- arXiv all:"transfer matrix" AND all:"diamond lattice": no matching enumeration.
- OEIS lookup 6, 2970, 21031880148: null.
- Classification: transfer-matrix construction standard (Lieb 1967; Baxter); flux conservation
  likely known; integral flow compatibility standard (Gale/Hall, max-flow min-cut); 54 forbidden
  transitions at n=3, majority rule, first-forbidden threshold f(n)=5, complete-support
  classification: potentially original; exact counts 6, 2970, 21031880148: not found.
- Caveat: coverage was thin (2 web queries, 3 arXiv queries, OEIS); novelty unresolved.
