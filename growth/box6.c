// enumerate qualifying sets in the 6x6 box: q <= 6 and |B| > q, normalized (touches row 0 and col 0)
// embeds the 6x6 box in a 7-wide grid (bits r*7+c), so shifts <<1 and <<7 are the right/down neighbours.
#include <stdio.h>
#include <stdint.h>
#include <immintrin.h>
#include <omp.h>

int main(int argc, char**argv){
    const uint64_t grid = 0; // unused
    uint64_t mask36 = 0;
    for(int r=0;r<6;r++) for(int c=0;c<6;c++) mask36 |= 1ULL<<(r*7+c);
    uint64_t row0 = 0, col0 = 0;
    for(int c=0;c<6;c++) row0 |= 1ULL<<c;
    for(int r=0;r<6;r++) col0 |= 1ULL<<(r*7);
    long long cnt = 0; long long total = 0;
    const uint64_t LIM = 1ULL<<36;
    #pragma omp parallel for schedule(dynamic,1<<20) reduction(+:cnt)
    for(uint64_t m=0; m<LIM; m++){
        uint64_t a = _pdep_u64(m, mask36);
        uint64_t u=a, v=a<<1, w=a<<7;
        int q = __builtin_popcountll(m) - __builtin_popcountll(u&v&w);
        if(q>6) continue;
        uint64_t B = (u&v)|(u&w)|(v&w);
        if(__builtin_popcountll(B)<=q) continue;
        if(!(a&row0) || !(a&col0)) continue;
        cnt++;
    }
    printf("6x6 qualifying (q<=6, |B|>q, normalised): %lld\n", cnt);
    return 0;
}
