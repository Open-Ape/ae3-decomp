#include "common.h"

s32 *SoundStream_getHandle();

/* Sets the volume of the stream with this number, 0 to 100. */
s32 SoundStream_setVolume(u32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_v0;

    var_v0 = 0;
    var_s0 = arg1;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = SoundStream_Hndl_setVolume(SoundStream_getHandle(arg0), var_s0);
block_2:
    return var_v0;
}
