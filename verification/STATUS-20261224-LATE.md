# Status at end of Cycle 58 (2026-12-24)

Weight five: exact theorem proved and audited (Zenodo v8, DOI 10.5281/zenodo.25619974;
concept DOI 10.5281/zenodo.25585344). Z(n,5)=6N[C(N-5,5)+C(N-7,5)]-36N^2+573N (n>=5).

Weight six:
- Localization to a 5x5 box for n>=6 (K6_LOCALIZATION.md); 54 box-minimal shapes.
- Bound 42N*C(N-6,6)-441N^2+8517N (n>=7) from the 21 six-point shapes and reversal.
- Five-point family exact size N(3N-18)C(N-5,6)+N C(N-7,6); union with reversal at n=5
  110,862,800 (intersection 531,400).
- n=5: 21,480 qualifying sets; 225 inclusion-minimal (75 each sizes 5,6,7); minimal-set union
  60,639,000 (not exhaustive).
Open: exact Z(5,6) (needs bitset/inclusion-exclusion over 21,480 sets), exact Z(n,6) general,
n=5 diagonal regime, k>=7, Lean.
