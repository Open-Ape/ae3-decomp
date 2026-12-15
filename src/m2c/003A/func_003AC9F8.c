#include "common.h"

extern u128 func_003AC7E0(u128, u128, f32);

u128 func_003AC9F8(u128 a, u128 b, u128 c, u128 d, f32 t)
{
    u128 p = func_003AC7E0(a, b, t);
    u128 q = func_003AC7E0(c, d, t);

    return func_003AC7E0(q, p, (t + t) * (1.0f - t));
}
