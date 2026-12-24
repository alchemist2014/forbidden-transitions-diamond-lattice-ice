# Novelty audit v2 (screening level)

Sources queried 2026-12-24 (rate-limited):
- arXiv API: 12 queries (Eulerian orientations, transfer matrix, diamond lattice ice,
  residual entropy, six-vertex, b-matching/Hall, homomorphism transfer support); 57 unique
  records screened (after HTTP 429 retries), list in PRIOR_ART_MASTER_REGISTRY.csv.
- Zenodo/OpenAlex/DataCite: DOI registration confirmed (DataCite 200); OpenAlex record not yet
  created at check time (404).
- OEIS: sequence 6, 2970, 21031880148 -> null.

Closest hits:
- arXiv 2611.29726 (Srimani, Verstraete, Yang): counting Eulerian orientations in regular graphs;
  gives lower bound via cycle counts; no transfer-matrix support classification.
- arXiv 2409.04989 (Isaev, McKay, Zhang): residual entropy vs spanning-tree entropy (heuristic).
- arXiv 2404.13897: residual entropy of ice via transfer matrices (physics; no support theorem).
- arXiv 2511.22477: equivalence of residual entropy of hexagonal and cubic ices via tensor networks.
- arXiv 2102.00377: "Transfer matrix in counting problems made easy" (expository).

Classification by theorem:
1. Transfer-matrix construction: STANDARD (Lieb 1967; Baxter 1982).
2. Flux conservation (weight preserved): likely KNOWN in some form; not located verbatim -> UNRESOLVED_KNOWN.
3. Complement symmetry: ELEMENTARY CONSEQUENCE of layer equations.
4. Flow feasibility (cut criterion): STANDARD machinery (Gale/Hall b-matching) applied to layer -> KNOWN_METHOD_NEW_APPLICATION.
5. Deficit simplification q=a-d and Dmax formula: POTENTIALLY_ORIGINAL (elementary).
6. n=3 exact 54 forbidden transitions + majority rule: POTENTIALLY_ORIGINAL; no prior found.
7. f(n)=5 (n>=4) first-forbidden theorem: POTENTIALLY_ORIGINAL; no prior found.
8. Complete sector-support classification: POTENTIALLY_ORIGINAL; no prior found.
9. Exact counts 6, 2970, 21031880148: not found in OEIS; UNRESOLVED.
10. Quantitative Z(n,5) >= 6*C(N-10,5), union version for n<=6: POTENTIALLY_ORIGINAL; UNRESOLVED.

Caveat: screening was API-level (titles/abstracts), 57 records; full-text reading limited to
2409.04989 / 2608.07613 / 2611.29726. Novelty is NOT established; use "to our knowledge".
