#include "common.h"

/* Sets the playback rate, probably in Hz, of the streaming voices in a mask; a rate of 0 pauses them. */
s32 Sg2StreamVoice_setSampleRate(u64 arg0, u32 arg1) {
    s32 var_v0;

    if ((arg1 <= 0x2EE00U) && (arg0 != 0)) {
        Sg2Iop_queueCommand(0x1B, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), arg1);
        var_v0 = 0;
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
