#include "common.h"

void Sg2ExSt_saveOrRestoreVolumes(u8 *p, s32 save) {
    s32 *dst;
    s32 i;
    if (save) {
        dst = (s32 *)(p + 0x28C);
        p += 0x24C;
    } else {
        dst = (s32 *)(p + 0x24C);
        p += 0x28C;
    }
    for (i = 7; i >= 0; i--) {
        *dst++ = *(s32 *)p;
        p += 4;
        *dst++ = *(s32 *)p;
        p += 4;
    }
}
