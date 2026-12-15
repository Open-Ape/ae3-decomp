#include "common.h"

s8 func_00244E9C(void *object, u128 a, u128 b, void *out0, void *out1, void *out2, void *out3, void *out4, u8 mask, s32 c,
       u8 d);

s8 func_00244674(void **object, u128 a, u128 b, void *out0, void *out1, void *out2, void *out3, void *out4, u8 mask, s32 c,
       u8 d)
{
    return func_00244E9C(*object, a, b, out0, out1, out2, out3, out4, mask, c, d);
}
