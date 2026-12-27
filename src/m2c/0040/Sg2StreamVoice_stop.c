#include "common.h"

/* Stops the streaming voices in a 48-bit mask when a playing stream is ended. */
s32 Sg2StreamVoice_stop(u64 arg0) {
    if (arg0 != 0) {
        Sg2Iop_queueCommand(0x1D, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), 0U);
    }
    return 0;
}
