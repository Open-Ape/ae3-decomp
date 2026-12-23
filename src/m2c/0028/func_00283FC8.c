#include "common.h"

u64 *func_003AFDD8(void *, s32, s32, s64);
s32 memcpy(void *, void *, s32);
extern u8 *D_00649DC0;

u64 *func_00283FC8(void *arg0) {
    u8 *src = D_00649DC0;
    u64 *p = func_003AFDD8(arg0, 7, 0x10, 0);

    src += 0x248;
    p[0] = (1ULL << 60) | 0x8006;
    p[1] = 0xE;
    p += 2;
    memcpy(p, src, 0x60);
    p += 12;
    return p;
}
