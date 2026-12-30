# Replicate and extend the exact counts Z(n,k)

Z(n,k) is the number of ordered pairs (s,t) of k-subsets of Z_n x Z_n with T_n(s,t) = 0.
Everything needed is in this repository. Requirements: gcc with OpenMP on a 64-bit machine. No other packages.

## Build
    cd verification
    for n in 3 5 6 7; do gcc -O3 -march=native -fopenmp -DM=$n -o zcount_n$n zcount3.c; done

## Quick check (seconds to a few minutes)
    ./zcount_n3 4 0 0        # GRAND 27
    ./zcount_n3 5 0 0        # GRAND 27
    ./zcount_n5 5 0 0        # GRAND 3602625
    ./zcount_n5 6 0 0        # GRAND 296516825
    ./zcount_n5 7 0 0        # GRAND 6034849325
    ./zcount_n5 8 0 0        # GRAND 56921790000
    ./zcount_n6 5 0 0        # GRAND 62325828 (equals the weight-five formula)

Arguments are `K lo hi chunk`: the weight, a range of orbit representatives, and the chunk size. `0 0` means all of them.
The first output line lists the number of representatives and checks that the orbit sizes add up to C(n^2,k).

## The main values
Core-hours are approximate, from the wall time on 64-core servers with 128 hardware threads.

| command | representatives | expected GRAND | core-hours |
|---|---|---|---|
| `./zcount_n5 9 0 0 1000` | 13,868 | 303651970900 | 1 |
| `./zcount_n5 10 0 0 1000` | 22,108 | 1007526957985 | 3 |
| `./zcount_n6 6 0 0 1000` | 9,243 | 10646442936 | 0.2 |
| `./zcount_n7 6 0 0 1000` | 48,067 | 204773558829 | 5 |
| `./zcount_n6 7 0 0 1000` | 39,075 | 766686242412 | 3 |
| `./zcount_n6 8 0 0 2000` | 140,973 | 25292460967686 | 50 |
| `./zcount_n6 9 0 0 1000` | 437,425 | 465939683762904 | several hundred |

Large runs can be split across machines: give each one its own `lo hi` range, then add the chunk totals. The ranges must
cover 0 to the number of representatives with no gap or overlap. Our chunk totals are in `new_n*k*.txt`, so any single
chunk can be compared without repeating a whole run.

## Independent checks
- `flow3.c` decides every t by a direct max flow and shares no search code with `zcount3.c`.
- `zcount2.c` handles the last two elements differently. It shares the rest of the code.
- `./zcount_n6 K S list < masks.txt` prints the forbidden count for each s given as a bit mask.
  Bit x*n+y is the site (x,y).

## Recount (v18)
- `recount/recount.c` is a second program that decides every pair (s,t) separately by a bipartite
  b-matching. It uses no matroid argument and shares no code with `zcount3.c`.

      cd recount
      gcc -O3 -march=native -fopenmp -DM=6 recount.c
      ./a.out 6 0 0 1000

  The arguments are `K lo hi chunk`. The raw outputs are `recount/r_*.txt`. The full totals agree
  for Z(5,5), Z(5,6), Z(5,7), Z(6,6), Z(6,7) and Z(7,6); Z(6,8) and Z(6,9) have not been
  recounted in full. See `recount/README.md`.

## Extend it
- Next cases: Z(6,10) and up to Z(6,18), then Z(7,7) and higher. By complement symmetry Z(n,k) = Z(n,n^2-k).
- Compile with `-DM=n`. States are 64-bit masks, so n is at most 8. It has been tested for n = 3 to 7 only.
- Chunk totals are 64-bit and the grand total is 128-bit but printed as 64-bit. Keep chunks small for large cases.
- Open: a closed formula for Z(n,6), and a proof or counterexample for certificate localization at k = 7, 8, 9.
- `MATROID-ARGUMENT.md` has the proof behind the search. Corrections are welcome as GitHub issues.

## Weight six and the growth theorem (v19)
- `growth/z6.cpp` (bitset 448, n <= 21) and `growth/z6big.cpp` (bitset 1024, n <= 32) compute
  Z(n,6) = 2|G| - |G cap R(G)| by the box method (G = pairs with a violated cut in a translate
  of the 5x5 box):

      cd growth
      g++ -O2 -o z6 z6.cpp && ./z6 7 1        # n, then 1 to compute the intersection
      g++ -O2 -o z6big z6big.cpp && ./z6big 25 1

  `./z6 n 1` prints certs, sTypes, G, I and Z. Expected: n=7 Z=204773558829, n=8
  Z=2299357043328, n=9 Z=18064221811533; the table in the paper lists 7 <= n <= 32 and
  `growth/values-z6.txt` has the same values with the flag Z == P(n^2).
- `growth/e_count.py 6 6` (needs `growth/shapes_box_all.txt`, 3,400 masks) gives |E| at n = 6.
- `growth/reach-check/reach.cpp` is an extra check of the locality lemma (see its RESULTS.md);
  the proof of Lemma 7 in the paper does not depend on it.
