# Exact values (v18, 2026-12-28)

Z(5,5) = 3,602,625
Z(5,6) = 296,516,825
Z(5,7) = 6,034,849,325
Z(5,8) = 56,921,790,000   (corrected; cap-600 truncation in earlier run)
Z(5,9) = 303,651,970,900   (reproduced by zcount3.c)
Z(5,10) = 1,007,526,957,985   (reproduced by zcount3.c)
Z(6,6) = 10,646,442,936   (v17, matroid method; replaces withdrawn 5,342,758,128)
Z(6,7) = 766,686,242,412   (v17, matroid method; replaces withdrawn 344,222,858,304)
Z(6,8) = 25,292,460,967,686   (v17, matroid method; replaces withdrawn 11,117,843,800,740)
Z(6,9) = 465,939,683,762,904   (v17; replaces withdrawn 208,920,271,425,660)
Z(7,6) = 204,773,558,829   (v17, matroid method)
Z(n,5) = 6N[C(N-5,5)+C(N-7,5)] - 36N^2 + 573N  (n>=5; N=n^2)

The four Z(6,k) values of versions 14 and 15 (5,342,758,128; 344,222,858,304; 11,117,843,800,740;
208,920,271,425,660) are WITHDRAWN as undercounts; see WITHDRAWAL-n6-20261228.md. The n=5 values
and the weight-five formula do not use the withdrawn code.

v17 method: zcount3.c (matroid structure on the feasible t; see MATROID-ARGUMENT.md).
Checks: n=3 (27, 27); Z(5,k) reproduced for k = 5 to 10; weight 5 at n=6 equals the formula
(62,325,828). Corrected certificate code (box plus reversal), k=6: 24,000 states at n=6 and 3,000
orbit representatives at n=7 agree. Direct max flow over every t (flow3.c): 6 states at k=7, 3 at
k=8, 1 at k=9, all equal.
Chunk outputs: new_n6k6.txt, new_n6k7.txt, new_n6k8.txt, new_n5k9.txt, new_n5k10.txt, new_n7k6.txt, new_n6k9.txt.

v18 recount: recount/recount.c decides every pair (s,t) separately by a bipartite b-matching and
shares no code with zcount3.c. Full totals agree for Z(5,5), Z(5,6), Z(5,7), Z(6,6), Z(6,7) and
Z(7,6); raw outputs in recount/r_*.txt. Z(6,8) and Z(6,9) have not been recounted in full; they
rest on zcount3.c and on the sample checks above.
