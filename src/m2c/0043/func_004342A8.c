#include "common.h"

s32 _hi0bits(s32 arg0) {
    s32 var_a0;
    s32 var_t6;
    s32 var_v0;

    var_a0 = arg0;
    var_t6 = 0;
    if (!(var_a0 & 0xFFFF0000)) {
        var_t6 = 0x10;
        var_a0 <<= 0x10;
    }
    if (!(var_a0 & 0xFF000000)) {
        var_t6 += 8;
        var_a0 <<= 8;
    }
    if (!(var_a0 & 0xF0000000)) {
        var_t6 += 4;
        var_a0 *= 0x10;
    }
    if (!(var_a0 & 0xC0000000)) {
        var_t6 += 2;
        var_a0 *= 4;
    }
    if ((var_a0 < 0) || (var_t6 += 1, var_v0 = 0x20, ((var_a0 & 0x40000000) != 0))) {
        var_v0 = var_t6;
    }
    return var_v0;
}
