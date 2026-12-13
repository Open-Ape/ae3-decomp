#include "common.h"

u64 *func_003AFDD8(void *, s32, s32, s32);
s32 memcpy(void *, void *, s32);
extern u8 *D_00649DC0;




u64 *func_0028403C(void *arg0) {
    u8 *src = D_00649DC0;
    u64 *p = func_003AFDD8(arg0, 8, 0x10, 0);

    src += 0x1d8;
    p[0] = (1ULL << 60) | 0x8007;
    p[1] = 0xE;
    p += 2;
    memcpy(p, src, 0x70);
    p += 14;
    return p;
}
