#include "common.h"

s32 *SoundStream_getHandle();

/* Stops the stream with this number, at once or in the next update. */
s32 SoundStream_stop(u32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_v0;

    var_v0 = 0;
    var_s0 = arg1 & 0xFF;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = SoundStream_Hndl_stop(SoundStream_getHandle(arg0), var_s0);
block_2:
    return var_v0;
}
