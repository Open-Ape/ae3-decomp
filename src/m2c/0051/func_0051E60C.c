#include "common.h"

extern s32 *D_00649434;
u32 func_003B7820(s32);
u64 *func_003AFDD8(void *, s32, s32, s64);
u8 *func_00284224(void);
s32 func_003B7840(s32, void *);
s32 memcpy(void *, void *, s32);

void func_0051E60C(u8 *arg0) {
    s32 ctx;
    u8 *p;

    if (arg0[0x351] != 0) {
        return;
    }
    ctx = *D_00649434;
    p = (u8 *)func_003AFDD8(func_003B7820(ctx), 0x1B, 0x10, 0);
    ((u64 *)p)[0] = (1ULL << 60) | 0x801A;
    ((u64 *)p)[1] = 0xE;
    p += 0x10;
    memcpy(p, arg0 + 0xD8, 0x100);
    if (func_00284224()[9] != 0) {
        *(u64 *)(p + 0x80) = (3ULL << 35) | 0x64;
    }
    p += 0x100;
    memcpy(p, arg0 + 0x38, 0xA0);
    p += 0xA0;
    func_003B7840(ctx, p);
}
