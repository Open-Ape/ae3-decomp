#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Iop_queueCommand(s32, s32, s32, s32);
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

/* Starts the streaming voices in a 48-bit mask when a prepared stream begins to play. */
s32 Sg2StreamVoice_start(u64 arg0) {
    if (arg0 != 0) {
        Sg2Iop_queueCommand(0x1C, (s32) ((s64) ((arg0 & 0xFFFFFF) << 0x20) >> 0x20), (s32) ((s64) (((arg0 >> 0x18) & 0xFFFFFF) << 0x20) >> 0x20), 0);
    }
    return 0;
}
