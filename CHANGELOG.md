# Changelog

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
