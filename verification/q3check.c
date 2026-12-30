/* q3check.c - the finite check behind Lemma 3 (localization) and Lemma 6 (locality).
 *
 * For a box of side m (m = 3 or 5) it enumerates all 2^(m*m) subsets A and reports
 *   - the number of subsets with q(A) <= 3 (q(A) = |A| - d(A), d = #{v: deg_A(v) = 3}),
 *   - the number of those that are nonempty,
 *   - how many have |B(A)| > q(A), B(A) = {v : deg_A(v) >= 2}.
 * A subset is read as a bit mask over the m*m cells (x, y) with index x*m + y, x, y in 0..m-1.
 * The degree of v counts v, v-e1, v-e2 in A, as in the paper (Section 2).
 *
 * Build: gcc -O2 -o q3check q3check.c
 * Run:   ./q3check 3        (512 subsets, instant)
 *        ./q3check 5        (33,554,432 subsets, about a second)
 * Expected output:
 *   m=3: subsets with q<=3: 160, nonempty 159, with |B|>q: 0
 *   m=5: subsets with q<=3: 3020, nonempty 3019, with |B|>q: 0
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char **argv) {
    int m = (argc > 1) ? atoi(argv[1]) : 3;
    if (m < 1 || m > 5) { fprintf(stderr, "side 1..5\n"); return 1; }
    int n = m * m;
    uint64_t total = 1ULL << n;
    long long q3 = 0, q3nonempty = 0, bad = 0;
    for (uint64_t mask = 0; mask < total; mask++) {
        int deg[25] = {0};
        for (int x = 0; x < m; x++)
            for (int y = 0; y < m; y++)
                if (mask >> (x * m + y) & 1) {
                    deg[x * m + y]++;
                    if (x + 1 < m) deg[(x + 1) * m + y]++;
                    if (y + 1 < m) deg[x * m + (y + 1)]++;
                }
        int a = __builtin_popcountll(mask), d = 0, b = 0;
        for (int v = 0; v < n; v++) {
            if (deg[v] == 3) d++;
            if (deg[v] >= 2) b++;
        }
        int q = a - d;
        if (q <= 3) {
            q3++;
            if (a > 0) q3nonempty++;
            if (b > q) bad++;
        }
    }
    printf("m=%d: subsets with q<=3: %lld, nonempty %lld, with |B|>q: %lld\n", m, q3, q3nonempty, bad);
    return bad ? 2 : 0;
}
