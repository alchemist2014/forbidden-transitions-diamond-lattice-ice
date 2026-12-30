# Diamond-lattice ice campaign: consolidated results (2026-12-25)

## Theorems (proved)
1. Flux conservation: T_n(s,t) != 0 implies |s|=|t|.
2. Complement symmetry T(s,t)=T(1-s,1-t); bipartite reversal T(s,t)=T(I(t),I(s)).
3. Cut/flow criterion: violated iff D(A;s,t) = |s cap B(A)| - |t cap A| - q(A) > 0.
4. Complete-support theorem: for n>=4 all sectors with min(k,N-k)<=4 are complete.
5. Universal 4x4 localization (n>=5) for weight 5: every violated pair has a positive-deficit
   certificate in a translated 4x4 box, or its reversal does.
6. Exact weight-five theorem (n>=5, N=n^2):
   Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N; Z(n,N-5)=Z(n,5).
7. Weight-six localization to a 5x5 box for n>=6; 54 minimal weight-six shapes in the 5x5 box.
8. Weight-six bounds: Z(n,6) >= N*C(N-7,6) + 15N*C(N-6,6) (n>=5);
   Z(n,6) >= 6N*C(N-6,6) - 9N^2 + 171N (n>=6). [corrected 2026-12-29: the 21 minimal six-point
   sets are 3 translation classes; the old 42N/441/8517 counted translates as distinct]

## Exact values (computation)
n=3: Z(3,4)=Z(3,5)=27.
n=4: k=5:128,976; 6:1,175,008; 7:3,747,904; 8:5,413,164; 9:3,747,904; 10:1,175,008; 11:128,976; 4,12:0.
n=5: Z(5,4)=0; Z(5,5)=3,602,625; Z(5,6)=296,516,825; Z(5,7)=6,034,849,325.

## Publication
Zenodo v10 DOI 10.5281/zenodo.25624497 (concept DOI 10.5281/zenodo.25585344);
GitHub alchemist2014/forbidden-transitions-diamond-lattice-ice release v3.6.0; website updated.

## Open
- exact Z(n,6) for n>=6 (needs the overlap structure of the 54 shapes);
- Z(5,8) and beyond; a weight-six closed formula; k>=7 theory; Lean formalization.
