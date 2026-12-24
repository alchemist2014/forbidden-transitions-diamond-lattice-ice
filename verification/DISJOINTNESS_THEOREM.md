# Translated-witness disjointness theorem (n>=5)

Definitions. A = {(x,y) in Z_n^2 : 0<=y<=3, -y<=x<=0}; B(A) = right vertices with >=2
neighbours in A. For n>=5:
  B(A) = {(0,1),(0,2),(0,3),(-1,2),(-1,3),(-2,3)}   (6 points; rows y=1,2,3 of sizes 1,2,3).

Lemma. For every n>=5 and every nonzero v=(a,b) in Z_n^2, |B ∩ (B+v)| <= 3.

Proof. Write the row sets: S_1={0}, S_2={0,-1}, S_3={0,-1,-2} (all subsets of Z_n; distinct
elements because n>=5).
If b=0:
  - a=0 impossible (v=0).
  - a=±1: |S_1∩(S_1+a)|=0, |S_2∩(S_2+a)|=1, |S_3∩(S_3+a)|=2 -> total 3.
  - |a|>=2: each row contributes at most its size minus? For a=±2: row3 gives 1, rows 1,2 give 0 -> 1;
    for other a: 0.
  So <=3.
If b!=0: an intersection occurs only for y in {1,2,3} with y-b in {1,2,3}, i.e. only when
b is a difference of two elements of {1,2,3} up to sign: b in {1,2,-1,-2} (as residues in Z_n;
for n=5 the residues 3,4 equal -2,-1 and are covered). For each such y the contribution is at
most min(|S_y|, |S_{y-b}|):
  - b=1: y in {2,3}: min(2,1)+min(3,2)=3.
  - b=2: y=3: min(3,1)=1.
  - b=-1: y in {1,2}: min(1,2)+min(2,3)=3.
  - b=-2: y=1: min(1,3)=1.
  - any other b (possible when n>=6): no aligned row -> 0.
  So <=3.
QED.

Consequences.
1. Stabilizer: |B∩(B+v)|<=3<6 so B+v != B for v != 0: A and B each have trivial stabilizer;
   there are N = n^2 distinct translates.
2. Disjointness: if an ordered pair (s,t) lies in families of two translates v1,v2 then
   |s|=5 and s subset B(A+v1) ∩ B(A+v2), whose size is <=3: contradiction.
3. Theorem: for every n>=5, Z(n,5) >= 6*n^2*C(n^2-10,5); equivalently 6N*C(N-10,5).
4. n=4: B has 9 points (wrap-around); the translated family union was computed = 12,096;
   bound Z(4,5) >= 12,096 (16 * C(6,5)*C(9,5)).
5. Asymptotics: C(N-10,5) = N^5/120 (1+O(1/N)); so 6N*C(N-10,5) = N^6/20 (1+O(1/N)) = n^12/20 (1+O(n^-2)).
   Density against the C(N,5)^2 same-weight pairs: rho >= (6N*C(N-10,5))/C(N,5)^2 = 720/N^4 (1+O(1/N)).
6. Complement symmetry gives the same bound at weight N-5.

Verified computationally: max |B∩(B+v)| = 3 for n=5..100 (at v=(0,1)).
