#include "common.h"

s32 *SoundStream_getHandle();

/* Pauses the stream with this number. */
s32 SoundStream_pause(u32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = SoundStream_Hndl_pause(SoundStream_getHandle(arg0));
block_2:
    return var_v0;
}
