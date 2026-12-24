# Novelty audit (partial; literature search incomplete)

Searches performed (2026-12-24, arXiv API + web):
- arXiv all:"diamond lattice" AND all:"ice": returns orbital ice / Coulomb phases (physics),
  no transfer-matrix support results for Eulerian orientations.
- arXiv all:"ice-type" AND all:"Eulerian orientations": Isaev–McKay–Zhang 2409.04989 and
  "Cumulant expansion for counting Eulerian orientations" — no support-classification theorem.
- arXiv all:"transfer matrix" AND all:"diamond lattice": no matching enumeration of the type here.
- OEIS lookup 6, 2970, 21031880148: null (no match).

Classification:
1. Transfer-matrix construction: STANDARD (Lieb 1967; Baxter). 
2. Flux (Hamming weight) conservation: likely KNOWN (conservation of arrow count per layer).
3. Integral flow compatibility: STANDARD machinery (Gale/Hall b-matching, max-flow min-cut).
4. Simplified cut-deficit formula q=a-d: NEW FORM (elementary consequence of 3-valence).
5. Exact 54 forbidden transitions at n=3: POTENTIALLY ORIGINAL (not found in searches).
6. Majority-complement characterization at n=3: POTENTIALLY ORIGINAL.
7. First-forbidden threshold f(n)=5 (n>=4), f(3)=4: POTENTIALLY ORIGINAL.
8. Complete sector-support classification: POTENTIALLY ORIGINAL.
9. Exact n=3 enumeration, exact counts 6, 2970, 21031880148: checks vs literature not completed.
10. Exact n=3 enumeration: NOT FOUND in searched sources.

Caveats: search coverage is thin (2 web queries + 3 arXiv API queries + OEIS); novelty unresolved.
