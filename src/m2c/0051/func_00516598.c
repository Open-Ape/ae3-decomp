#include "common.h"
#include "m2c_macros.h"

u64 __fixunssfdi(f32);
s32 func_003AFC08(void *);
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0A48(u64 *, u64, u64, u64);
u64 func_003B1248(s32, s32, s32);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
void func_003B7798(s32, s32);
s32 func_003B7A00(s32, void *);
extern void *D_00649434;
extern s32 D_00649DC4;

void func_00516598(f32 *arg0) {
    u8 sp[0x20];
    s32 base;
    u64 *p;
    s32 h;
    s32 w;
    u64 a;
    u64 b;
    u64 color;

    if (*arg0 != 0.0f) {
        base = M2C_FIELD(D_00649434, s32 *, 0x34);
        func_003AFC08(sp);
        func_003B76D0(base, func_003B7A00(base, sp));
        p = (u64 *)func_003B7740(base, 0.0f);
        p = func_003AFE58(p, 0x47, 0x3000D);
        p = func_003AFE58(p, 0x42, 0x42);
        h = D_00649DC4 / 2;
        color = (__fixunssfdi(*arg0 * 128.0f) << 24) + 0xFFFFFF;
        a = func_003B1248(0x7000, (0x800 - h) << 4, 0);
        w = (s32)((f32)h * 0.8f);
        b = func_003B1248(0x9000, (0x800 - w) << 4, 0x2FFFFFF);
        p = func_003B0A48(p, a, b, color);
        p = func_003B0A48(p, func_003B1248(0x7000, (w + 0x800) << 4, 0),
                          func_003B1248(0x9000, (h + 0x800) << 4, 0x2FFFFFF), color);
        func_003B7798(base, (s32)p);
    }
}
