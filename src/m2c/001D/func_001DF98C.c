#include "common.h"

void func_001DF98C(s32 k, u16 *lo, u16 *hi) {
    switch (k) {
    case 6:
        *lo = 0xFF00;
        *hi = 0xFFFF;
        break;
    case 1:
        *lo = 0;
        *hi = 0x1FF;
        break;
    case 2:
        *lo = 0xAC00;
        *hi = 0xD7A3;
        break;
    case 3:
    case 4:
        *lo = 0x4E00;
        *hi = 0x9F9F;
        break;
    default:
        *hi = 0;
        *lo = 0;
        break;
    case 7:
        *lo = 0x2000;
        *hi = 0x30FF;
        break;
    }
}
