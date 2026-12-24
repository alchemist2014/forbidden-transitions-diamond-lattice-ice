# 4x4 box classification (reproduced)

Enumerated all 2^16 subsets of {0..3}^2 with the incidence L(x,y) -> R(x,y), R(x+1,y), R(x,y+1).
Qualifying: q(A)=a-d <= 4 and |B(A)| > q(A). Total 129, all with q=4:
|A|=5,|B|=5: 16; (6,5): 46; (7,5): 39; (7,6): 4; (8,5): 10; (8,6): 8; (9,6): 5; (10,6): 1.
Every 5-subset of B(A) (219 of them) is a translate of one of the six known shapes S_b, and the
corresponding reduced certificate (5-point A_b for b in {(-2,3),(0,1),(0,3)}, else 7-point A7)
translated by the same vector is contained in A (219/219).
