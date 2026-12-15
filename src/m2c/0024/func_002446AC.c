#include "common.h"

s8 func_002450AC(void *object, u128 a, u128 b, f32 radius, void *out0, void *out1, void *out2, void *out3, void *out4, u8 mask, s32 c,
       u8 d);

s8 func_002446AC(void **object, u128 a, u128 b, f32 radius, void *out0, void *out1, void *out2, void *out3, void *out4, u8 mask, s32 c,
       u8 d)
{
    return func_002450AC(*object, a, b, radius, out0, out1, out2, out3, out4, mask, c, d);
}
