#include "common.h"
#include "m2c_macros.h"

f32 func_001F715C(s32, s32, f32);
f32 fastSin(f32);

f32 func_001F7204(s32 base, s32 index, f32 offset) {
    return fastSin(func_001F715C(base, index, offset));
}
