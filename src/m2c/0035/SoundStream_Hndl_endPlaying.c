#include "common.h"

/* Tells the stream that its last sample was played, so that the update closes or repeats it. */
s32 SoundStream_Hndl_endPlaying(s32 *arg0) {
    if (*arg0 == 9) {
        *arg0 = 2;
        return 1;
    }
    return 0;
}
