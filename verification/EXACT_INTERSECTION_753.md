# Exact intersection for the ten-point triangle witness (753 formula)

Verified computationally 2026-12-24.
- Sumset A+B (A the 10-point triangle, B the 6-point set): 21 distinct vectors; multiplicity
  distribution: 3 of multiplicity 1, 6 of 2, 6 of 3, 3 of 4, 3 of 5 (sum 60); x in [-5,0], y in [1,6].
- Consequently S(n) = 36(N-21)+3 = 36N - 753 (for n>=6, no wrap collisions), and
  |F cap R(F)| = N*S(n) = 36N^2 - 753N.
  Checked: n=6: 36*1296-753*36=19548 (matches direct computation);
  n=7: 36*2401-753*49=49,539 (matches earlier); n=8: 99,264 (matches 36*4096-753*64).
- n=5 exception: 36N^2-684N = 5,400 (matches direct).
- Improved bound for n>=6: Z(n,5) >= 12N*C(N-10,5) - 36N^2 + 753N.
