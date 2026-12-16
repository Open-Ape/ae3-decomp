#include "common.h"

extern s32 *D_00649434;
u32 func_003B7820(s32);
u8 *func_003AFDD8(s32, u16, s32, s32);
s32 func_003B7840(s32, u8 *);
s32 memcpy(void *, void *, s32);

static inline u64 GifTag(s32 nloop, s32 eop, s32 nreg)
{
    return (u64)nloop | ((u64)eop << 15) | ((u64)nreg << 60);
}

s32 func_0051E4EC(u8 *p)
{
    s32 ctx;
    s32 n;
    u8 *dst;

    n = 10;
    ctx = *D_00649434;
    dst = (u8 *)func_003B7820(ctx);
    if (p[0x350] == 0) {
        n = 26;
    }
    if (p[0x352] == 0) {
        n += 7;
    }
    if (p[0x353] != 0) {
        n += 9;
    }
    dst = func_003AFDD8((s32)dst, n + 1, 0x10, 0);
    ((u64 *)dst)[0] = GifTag(n, 1, 1);
    ((u64 *)dst)[1] = 0xE;
    dst += 0x10;
    if (p[0x353] != 0) {
        memcpy(dst, p + 0x2A8, 0x90);
        dst += 0x90;
        p[0x353] = 0;
    }
    if (p[0x350] == 0) {
        memcpy(dst, p + 0xD8, 0x100);
        dst += 0x100;
    }
    memcpy(dst, p + 0x38, 0xA0);
    dst += 0xA0;
    if (p[0x352] == 0) {
        memcpy(dst, p + 0x1D8, 0x70);
        dst += 0x70;
    }
    return func_003B7840(ctx, dst);
}
