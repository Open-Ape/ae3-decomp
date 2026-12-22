#include "common.h"

s32 func_0049F0E8(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;

    var_v0 = arg0 + 0x100;
    if (arg2 != 3) {
        var_v0 = arg0 + (arg2 << 6) + 0x40;
    }
    return var_v0;
}
