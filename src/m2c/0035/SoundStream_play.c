#include "common.h"

s32 SoundStream_Hndl_play();
s32 *SoundStream_getHandle();

/* Starts the stream with this number, or lets it go on after a pause. */
s32 SoundStream_play(u32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = SoundStream_Hndl_play(SoundStream_getHandle(arg0));
block_2:
    return var_v0;
}
