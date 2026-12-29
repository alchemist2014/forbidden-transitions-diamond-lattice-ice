# Recount of Z(n,k)

`recount.c` is a second, independent program for the forbidden-pair counts Z(n,k). It decides
every ordered pair (s,t) separately by a bipartite b-matching: T_n(s,t) != 0 if and only if the
layer graph (row u -- columns u, u+(1,0), u+(0,1)) has a subgraph with row degrees 2-t(u) and
column degrees 2-s(v). It uses no matroid argument and shares no code with
`verification/zcount3.c`. Written with Claude (Anthropic).

## Build (one n per binary)

    gcc -O3 -march=native -fopenmp -DM=6 recount.c

## Run

Arguments are `K lo hi chunk`: the weight, the range of orbit representatives, and the chunk
size. `0 0` means all representatives.

    ./a.out 6 0 0 1000

The first line gives the number of representatives and checks that the orbit weights add up to
C(n^2,K). Each chunk prints its total, and the last line is `GRAND <total> over <lo>..<hi>`.
A range split across machines is given one `lo hi` range each; the ranges must cover 0 to the
number of representatives with no gap, and the GRAND values are added.

## Outputs in this folder

| file | n | K | representatives | GRAND |
|---|---|---|---|---|
| r_n5k5.txt | 5 | 5 | 388 | 3602625 |
| r_n5k6.txt | 5 | 6 | 1252 | 296516825 |
| r_n5k7.txt | 5 | 7 | 3320 | 6034849325 |
| r_n6k6.txt | 6 | 6 | 9243 | 10646442936 |
| r_n6k7.txt | 6 | 7 | 39075 | 766686242412 |
| r_n7k6.txt | 7 | 6 | 48067 | 204773558829 |

Each GRAND agrees with the value of `verification/zcount3.c` listed in
`verification/EXACT_TABLE.md`. Z(6,8) and Z(6,9) have not been recounted in full.
