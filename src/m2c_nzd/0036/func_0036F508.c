#include "common.h"

s32 func_0036F4AC(void *);

/* random integer in [lo, hi) */
s32 func_0036F508(void *rng, s32 lo, s32 hi)
{
    return func_0036F4AC(rng) % (hi - lo) + lo;
}
