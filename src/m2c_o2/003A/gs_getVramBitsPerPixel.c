#include "common.h"

/* Returns how many bits a pixel of a GS format takes up in video memory; formats that live inside 32-bit pixels count
 * 32. */
s32 gs_getVramBitsPerPixel(u32 arg0) {
    s32 ret = 0;
    switch (arg0) {
    case 2:
    case 10:
        ret = 16;
        break;
    case 19:
        ret = 8;
        break;
    case 20:
        ret = 4;
        break;
    case 0:
    case 1:
    case 27:
    case 36:
        ret = 32;
        break;
    case 44:
        ret = 32;
        break;
    }
    return ret;
}
