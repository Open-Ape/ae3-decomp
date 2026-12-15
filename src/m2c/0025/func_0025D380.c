#include "common.h"

s32 func_0025D380(s32 *p, s32 f)
{
    s32 r = 0;
    u8 b = f & 1;

    if (b) {
        r = p[0];
    }
    if (f & 2) {
        r += p[2];
    }
    if (f & 4) {
        r += p[4];
    }
    if (f & 8) {
        r++;
    }
    return r;
}
