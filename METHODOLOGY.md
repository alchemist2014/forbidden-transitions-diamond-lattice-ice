# Methodology

- All finite claims were checked by exhaustive enumeration or transfer-matrix computation;
  code in src/, outputs in data/.
- The general theorem is a written proof (verification/ files) resting on two standard inputs:
  the layer constraints (difference equations on Z_n^2) and integral max-flow/min-cut.
- n=4 positive-deficit counts (1028, 7572, 18300, 23372, 18300, 7572, 1028) and exhaustive n=4
  subset-inequality checks were computed in Python/C.
- AI assistance: mathematics, proofs and code produced by Hermes Agent with DeepSeek V4.1
  Flash 1214 under the direction of Jamar Johnson; adversarial reviews by the same model. The
  counting program zcount3.c and the recount program recount.c were written with Claude
  (Anthropic). No independent human peer review yet.
- Independent recount (v18): recount/recount.c decides every pair (s,t) separately by a
  bipartite b-matching; its full totals agree with zcount3.c for Z(5,5), Z(5,6), Z(5,7),
  Z(6,6), Z(6,7) and Z(7,6). Z(6,8) and Z(6,9) have not been recounted in full.
