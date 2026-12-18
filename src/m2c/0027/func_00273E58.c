#include "common.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 count;
    u32 rest[3];
} Key;

s32 func_002538E8(void);
s32 func_00254D28(s32);
u64 *func_00273BF8(u64 *, s32, u64, u64);
u64 *func_002740E4(u64 *, u64, u32, u64, u64, u32 *);
s64 func_00283F24(void);
s64 func_00283F34(void);
void func_003AFC08(char *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
void func_003B7798(void *, s32);
void *func_003B7A00(void *, Key *);

u64 *func_002EAA3C(u64 *);
u64 *func_002EAADC(u64 *, u64, u32, s32);
u64 *func_002EAC9C(u64 *, u64, u32, s32, s32, s32, s32);

void func_00273E58(void *table)
{
    Key key;

    func_003AFC08((char *)&key);
    s32 width = func_002538E8();
    key.f = 100000.0f;
    func_003B76D0(table, func_003B7A00(table, &key));
    u32 *pixels = (u32 *)func_00254D28(1024);

    {
        s32 threshold = 176;
        s32 i = 0;
        u32 *dst = pixels;
        u32 v = -16U * threshold;
        for (; i < 256; ++i, ++dst, v += 16) {
            if (i > threshold) {
                u32 c = v;
                if (c > 64)
                    c = 64;
                *dst = c | (c << 8) | (c << 16) | (c << 24);
            } else {
                *dst = 0;
            }
        }
    }

    u64 *p = (u64 *)func_003B7740(table, 0.0f);
    u64 src = func_00283F24();
    p = func_00273BF8(p, 1, src, func_00283F34());
    p = func_002740E4(p, func_00283F24(), 0x31001, 100, 0x80808080ULL, pixels);
    p = func_002EAA3C(p);
    /* matching device: preserve the packet index in s2 across both calls. */
    register s32 i asm("s2");
    for (i = 0; i < 5; ++i) {
        p = func_002EAADC(p, (u32)width, 0x31001, i);
        p = func_002EAC9C(p, (u32)width, 0x33001, i, 8, 0, 72);
    }
    func_003B7798(table, (s32)p);
}
