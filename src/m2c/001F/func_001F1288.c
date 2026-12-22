#include "common.h"

s32 func_001F1288(s32 arg0) {
    s32 temp_a0;
    s32 var_v0;

    temp_a0 = arg0 & 0xFFFF;
    var_v0 = 0;
    if ((temp_a0 == 0x5C) || (temp_a0 == 0x7E)) {
        var_v0 = 1;
    }
    return var_v0;
}
