#include "common.h"

/* Returns the first block of video memory (256 bytes) behind a picture; used to place the levels of a texture behind
 * each other. */
u32 gs_getBlockAfterPicture(u32 base, s32 w, s32 h, s32 psm)
{
    s32 pw = 0;
    s32 ph = 0;

    switch (psm) {
    case 0x00:
    case 0x01:
    case 0x1B:
    case 0x24:
    case 0x2C:
        pw = (w + 63) >> 6;
        ph = (h + 31) >> 5;
        break;
    case 0x02:
    case 0x0A:
        pw = (w + 63) >> 6;
        ph = (h + 63) >> 6;
        break;
    case 0x13:
        pw = (w + 127) >> 7;
        ph = (h + 63) >> 6;
        break;
    case 0x14:
        pw = (w + 127) >> 7;
        ph = (h + 127) >> 7;
        break;
    }
    return base + pw * ph * 32;
}
