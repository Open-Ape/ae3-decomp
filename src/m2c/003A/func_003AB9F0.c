#include "common.h"

void func_003AB9F0(u128 *out, u128 *p, int i, f32 x)
{
    p += i;
    if (!(x > 0.5f))
        *out = *p;
}
