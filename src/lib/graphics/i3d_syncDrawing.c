#include "common.h"

/* matching device: the call passes the documented second argument, which the matched definition does not read. */
s32 sceGsSyncPath(s32 mode, s32 timeout);

/* Waits for the drawing paths (nonzero argument) or only samples them (zero). Returns 0 when they are idle, 0xE
   when some are busy and 1 when the wait timed out. */
s32 i3d_syncDrawing(u8 wait) {
    s32 state = sceGsSyncPath(!wait, 0);
    s32 result = 0;

    if (state != 0) {
        result = 0xE;
        if (state <= 0)
            result = 1;
    }
    return result;
}
