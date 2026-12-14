#include "common.h"

s32 func_0037052C(s32);
s32 func_003704E8(s32);
f32 func_0035CCC4(void *);

f32 func_00362FE4(s32 handle) {
    s32 valid = func_0037052C(handle) & 0xFF;
    f32 result = 0.0f;
    if (valid)
        result = func_0035CCC4((void *)func_003704E8(handle));
    return result;
}
