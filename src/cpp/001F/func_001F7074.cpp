#include "common.h"

extern "C" f32 func_001F6FCC(s32, s32, f32);
extern "C" f32 fastSin(f32);

extern "C" f32 func_001F7074(s32 base, s32 index, f32 offset) {
    return fastSin(func_001F6FCC(base, index, offset));
}
