# Growth theorem, weight-six values, and checks (v19)

The paper's proof is in paper/main.tex, Section 14 ("Growth of Z(n,k) for fixed k"): Theorem 4
(leading term 12 N C(N,k-5) C(N,k) for n >= k), Theorem 5 (next term, k = 5,6), Theorem 6
(weight-six polynomial P(N)), Lemma 6 (locality), Lemma 7 (polynomiality: Z(n,6) = Q(n^2) for
n >= 25 with deg Q <= 8, Q(0) = 0) and Theorem 7 (Z(n,6) = P(N) for all n >= 7).

Files:
- z6.cpp : exact Z(n,6) = 2|G| - |G cap R(G)|, G = pairs with a violated cut in a translate of
  the 5x5 box (bitset 448, n <= 21). Usage: ./z6 n 1   (second argument 1 = compute the
  intersection). Prints certs, sTypes, G, I, Z.
- z6big.cpp : the same with bitset 1024 (n <= 32). Used for n = 22..32.
- values-z6.txt : Z(n,6) for 6 <= n <= 32 and whether it equals P(n^2).
- box6.c : enumerates the 6x6 box certificates (q <= 6, |B| > q, normalised): 23,309 sets.
- mcsample.c : Monte Carlo feasibility test (Dinic max flow) and forbidden-pair dump.
- e_count.py : exact |E| at n = 6, 7 (reads shapes_box_all.txt).
- shapes_box_all.txt : the 3,400 qualifying subsets of the 5x5 box (q <= 5, |B| > q), one
  decimal mask per line, bit i = cell (i//5, i%5); the input of e_count.py.
- reach-check/reach.cpp, reach-check/RESULTS.md : an EXTRA check of the locality lemma
  (witness-set diameters, difference sets, wrap events at n = 21..24, coincidence component
  diameters). The proof of Lemma 7 no longer needs a computer check of wrap-around.

Values: Z(6,6) = 10,646,442,936; Z(7,6) = 204,773,558,829; ... Z(32,6) = 19,469,327,162,674,249,508,864.
Polynomial: 180 P(N) = 3N^8 - 103N^7 - 693N^6 + 91955N^5 - 2012478N^4 + 21147068N^3
- 110310972N^2 + 262986120N, N = n^2; P(N) = Z(n,6) for 7 <= n <= 32 (exact values) and for
all n >= 25 (Theorem 7).
