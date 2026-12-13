#include "common.h"

u64 *func_002D3E04(u64 *p, u64 prim, u64 test, u64 alpha, u64 clamp, u64 tex) {
    p[0] = 0x1000000000008005ULL;
    p[1] = 0xE;
    p[4] = prim;
    p[5] = 0;
    p[2] = test;
    p[3] = 0x47;
    p[8] = clamp;
    p[9] = 8;
    p[10] = alpha;
    p[11] = 0x42;
    p[6] = tex;
    p[7] = 6;
    return p+12;
}
