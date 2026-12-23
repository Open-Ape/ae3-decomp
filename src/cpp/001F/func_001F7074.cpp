#include "common.h"

extern "C" f32 func_001F6FCC(s32, s32, f32);
extern "C" f32 func_0036DA14(f32);

extern "C" f32 func_001F7074(s32 base, s32 index, f32 offset) {
    return func_0036DA14(func_001F6FCC(base, index, offset));
}
