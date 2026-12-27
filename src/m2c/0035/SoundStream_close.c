#include "common.h"

extern void *D_00742C48[];

/* Gives the stream with this number free; it stops if it is still playing. */
s32 SoundStream_close(u32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 >= 2U) {
        goto block_2;
    }
#ifdef VERSION_SCPS_15096
    var_v0 = SoundStream_Hndl_close(D_00742C48[arg0 + 9]);
#else
    var_v0 = SoundStream_Hndl_close(D_00742C48[arg0 + 25]);
#endif
block_2:
    return var_v0;
}
