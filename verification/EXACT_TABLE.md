# Exact values (v19, 2026-12-29)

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

v19, weight six (box method Z = 2|G| - |G cap R(G)|, growth/z6.cpp and z6big.cpp):
Z(7,6) = 204,773,558,829        Z(8,6) = 2,299,357,043,328      (second method, confirmed)
Z(9,6) = 18,064,221,811,533     Z(10,6) = 109,696,513,649,400
Z(11,6) = 547,497,718,294,197   Z(12,6) = 2,339,552,750,099,616
Z(13,6) = 8,809,381,061,287,781 Z(14,6) = 29,854,543,829,771,192
Z(15,6) = 92,536,349,739,090,525     Z(16,6) = 265,644,708,710,066,688
Z(17,6) = 713,381,920,795,821,213    Z(18,6) = 1,806,766,582,950,671,544
Z(19,6) = 4,344,573,936,558,969,381  Z(20,6) = 9,974,320,597,949,949,600
Z(21,6) = 21,966,356,679,769,003,509 Z(22,6) = 46,592,570,189,898,300,920
Z(23,6) = 95,512,428,591,012,930,317 Z(24,6) = 189,796,385,210,804,956,800
Z(25,6) = 366,551,697,901,399,318,125 Z(26,6) = 689,600,757,109,551,363,960
Z(27,6) = 1,266,352,945,766,718,614,037 Z(28,6) = 2,273,980,665,657,085,072,800
Z(29,6) = 3,999,352,340,724,335,014,149
Z(30,6) = 6,899,009,745,195,730,956,600
Z(31,6) = 11,687,955,337,587,818,337,341 Z(32,6) = 19,469,327,162,674,249,508,864

Exact weight-six polynomial (v19; derived by Claude; polynomiality for n >= 25 proved in
Lemma 7 and Theorem 7 of the paper; the values at 7 <= n <= 32 are computed directly):
  180 Z(n,6) = 3N^8 - 103N^7 - 693N^6 + 91955N^5 - 2012478N^4 + 21147068N^3
               - 110310972N^2 + 262986120N   for every n >= 7.
At n = 6 the polynomial gives 10,646,831,736, which differs from Z(6,6) by 388,800 (wrap-around).
The same values are in growth/values-z6.txt; the 6x6 box certificate enumeration is growth/box6.c.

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
