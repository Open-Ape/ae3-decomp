#include "common.h"

s32 tim2_getMipMapSize(u8 *tex, s32 shift, s32 *pw, s32 *ph) {
    s32 w = *(u16 *)(tex + 0x14) >> shift;
    s32 h = *(u16 *)(tex + 0x16) >> shift;
    s32 n;

    if (pw != 0) {
        *pw = w;
    }
    if (ph != 0) {
        *ph = h;
    }
    n = w * h;
    switch (tex[0x13]) {
    case 0:
    case 5:
        break;
    case 1:
        n *= 2;
        break;
    case 2:
        n *= 3;
        break;
    case 3:
        n *= 4;
        break;
    case 4:
        n /= 2;
        break;
    }
    n = (n + 15) & ~15;
    return n;
}
