#include "common.h"

static inline s32 Wrap(s32 v, s32 m)
{
    return v % m;
}

void sdpr2Pair_turnAngle(s32 a, s32 b, s32 base, s32 *out, s32 *flip)
{
    s32 d = a - b;

    if (((d >= 0) ? d : -d) > 180) {
        if (d > 0)
            d -= 360;
        else if (d < 0)
            d += 360;
    }
    if (((d >= 0) ? d : -d) > 90) {
        if (d > 0)
            d -= 180;
        else if (d < 0)
            d += 180;
        *flip ^= 1;
    }
    *out = Wrap(base + d + 720, 720);
}
