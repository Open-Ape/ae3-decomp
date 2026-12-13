#include "common.h"

u64 *func_003AFDD8(void *, s32, s32, s32);
s32 memcpy(void *, void *, s32);
extern u8 *D_00649DC0;




u64 *func_00283F54(void *arg0) {
    u8 *src = D_00649DC0;
    u64 *p = func_003AFDD8(arg0, 11, 0x10, 0);

    src += 0x38;
    p[0] = (1ULL << 60) | 0x800a;
    p[1] = 0xE;
    p += 2;
    memcpy(p, src, 0xa0);
    p += 20;
    return p;
}
