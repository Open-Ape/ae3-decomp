#include "common.h"

extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Sends left and right volume, each 0 to 0x3FFF, for all streaming voices in a 48-bit mask; returns -1 for bad values. */
s32 Sg2StreamVoice_setVolume(u64 arg0, u32 arg1, s32 arg2) {
    s32 var_v0;

    if ((arg1 < 0x4000U) && (arg2 >= 0)) {
        var_v0 = -1;
        if ((arg2 < 0x4000) && (arg0 != 0)) {
            Sg2Iop_queueCommand(0x1A, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), (arg1 << 0x10) | arg2);
            var_v0 = 0;
        }
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
