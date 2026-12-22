#include "common.h"

extern s32 (*D_0072C610)(void *, s32, s32, s32);

s32 func_00402708(u64 arg0, u32 arg1, s32 arg2) {
    s32 var_v0;

    if ((arg1 < 0x4000U) && (arg2 >= 0)) {
        var_v0 = -1;
        if ((arg2 < 0x4000) && (arg0 != 0)) {
            func_003FBCE8(0x1A, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), (arg1 << 0x10) | arg2);
            var_v0 = 0;
        }
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
