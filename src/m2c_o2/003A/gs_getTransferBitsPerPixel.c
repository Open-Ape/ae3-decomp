#include "common.h"

/* Returns how many bits a pixel of a GS format has in the data that is sent; other formats give 0. */
s32 gs_getTransferBitsPerPixel(u32 a0) {
    s32 r = 0;
    switch (a0) {
    case 0:
        r = 32;
        break;
    case 1:
        r = 24;
        break;
    case 2:
    case 10:
        r = 16;
        break;
    case 19:
    case 27:
        r = 8;
        break;
    case 20:
    case 36:
        r = 4;
        break;
    case 44:
        r = 4;
        break;
    }
    return r;
}
