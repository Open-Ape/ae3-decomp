#include "common.h"

s32 PlayerBody_isJump(s32 arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (((u32) (arg1 - 2) < 3U) || (arg1 == 0xD)) {
        var_v0 = 1;
    }
    return var_v0;
}
