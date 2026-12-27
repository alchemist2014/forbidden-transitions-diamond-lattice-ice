# Audit: Z(5,8) mod 25 discrepancy (Cycle 127)

## The translation argument (verified)
The violation predicate is invariant under simultaneous translation of (s,t) by v in Z_5^2:
D(A+v; s+v, t+v) = D(A; s,t) since B(A+v)=B(A)+v and q(A+v)=q(A).
A weight-k subset s with 5 not dividing k cannot be invariant under a nonzero translation
(a nonzero translation has order 5 and its orbits on Z_5^2 have size 5, so invariant sets are
unions of 5-cycles, size divisible by 5).
Hence for k not divisible by 5, every pair orbit has size 25 and Z(5,k) must be divisible by 25.

Checks:
k=5: 3,602,625 mod 25 = 0
k=6: 296,516,825 mod 25 = 0
k=7: 6,034,849,325 mod 25 = 0
k=8: 56,878,001,090 mod 25 = 15  <-- FAILS
k=9: 303,651,970,900 mod 25 = 0
(k=10: weight divisible by 5 -> orbits can have size 5; Z(5,10) must be divisible by 5.)

## Diagnosis
k8_dom2.c keeps at most 600 undominated (A,j) constraints per s (UL stride 600, `nu<600`).
Measurement with k8_dom2c (cap raised to 4000, counts nu>=600):
  chunk 200000..203000: hitcap 556, maxnu 722
  chunk 500000..503000: hitcap 314, maxnu 690
  chunk 900000..903000: hitcap 221, maxnu 704
So the 600 cap truncated undominated constraints for many s, silently undercounting Z(5,8).

## Fix / independent recomputation
k8_orb.c: enumerates translation-orbit representatives of 8-subsets (expected 43,263),
computes violated-t counts per representative with cap 4000 (no truncation), multiplies by 25.
Running (log k8_orb.log).

## Result of the independent recomputation (k8_orb)
nk=1,081,575; reps=43,263 (= nk/25); nA=1,304,980; phase1 hitcap=0 (cap 4000), maxnu=722.
reps_sum = 2,276,871,600; Z(5,8) = 25 * reps_sum = 56,921,790,000 (divisible by 25).
The previously published 56,878,001,090 was undercounted by 43,788,910 (cap-600 truncation).
New fraction: 56,921,790,000 / 1,081,575^2 = 0.0486592.
