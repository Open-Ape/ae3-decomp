#include "common.h"

extern u32 *D_006A1E90;
s32 Copy_0043FC78(void *dst, void *src, s32 n);

u32 GetSystemCallEntry(s32 idx) {
    u32 buf[4];
    Copy_0043FC78(buf, D_006A1E90 + idx, 4);
    return buf[0];
}
