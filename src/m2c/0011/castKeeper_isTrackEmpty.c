#include "common.h"
#include "cinema_clock.h"

typedef struct {
    u8 pad[0x14];
    s16 h14;
    u8 pad2[2];
} Entry_11680C;

/* Tells whether nothing has been recorded yet for this actor; the monkey screen asks about changing the recording
 * otherwise. */
s32 castKeeper_isTrackEmpty(u8 *self, s32 idx)
{
    s32 i = 0;

    goto top;
more:
    if ((*(Entry_11680C **)(self + 0x64 + idx * 4))[i].h14 != 0)
        return 0;
    ++i;
top:
    if (i < D_006A59F8->frames)
        goto more;
    return 1;
}
