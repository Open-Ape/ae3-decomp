#include "common.h"

extern void *D_00649434;
extern s32 D_00649DC4;

s32 func_003AFC08(void *);
s32 func_003B7A00(s32, void *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 func_003B1248(s32, s32, s32);
u64 func_003B11D0(s32, s32, s32, s32, f32);
u64 *func_003B0A48(u64 *, u64, u64, u64);
u64 *func_003B0B78(u64 *, u64, u64, u64, u64);
void func_003B7798(s32, s32);
f32 func_0036DBF4(f32);
f32 func_0036DA14(f32);

void func_005168CC(f32 *arg0) {
    u8 buf[32];
    s32 obj;
    u64 *r;
    s32 w;
    s32 x0;
    u64 a;
    u64 b;
    u64 c;
    f32 t;
    f32 next;
    f32 r1;
    f32 r2;
    f32 ang1;
    f32 ang2;
    s64 x1;
    s64 y1;
    s64 x2;
    s64 y2;
    s32 alpha;
    f32 d;
    u64 p0;
    u64 p1;
    u64 p2;

    if (*arg0 == 0.0f) {
        return;
    }
    if (1.0f <= *arg0) {
        return;
    }
    obj = *(s32 *)((u8 *)D_00649434 + 0x3C);
    func_003AFC08(buf);
    func_003B76D0(obj, func_003B7A00(obj, buf));
    r = func_003AFE58(func_003AFE58((u64 *)func_003B7740(obj, 0.0f), 0x47, 0x30002), 0x42, 0x64);
    w = D_00649DC4;
    x0 = 0x800 - w / 2;
    a = func_003B1248(0x7000, x0 << 4, 0);
    b = func_003B1248(0x9000, (x0 + w) << 4, 0);
    c = func_003B11D0(0, 0, 0, 0, 0.0f);
    r = func_003AFE58(func_003B0A48(r, a, b, c), 0x47, 0x70002);
    t = 0.0f;
    if (t < *arg0) {
        do {
            next = t + 0.01f;
            r1 = t * 512.0f * 0.99399989843368530273f;
            r2 = next * 512.0f * 0.99399989843368530273f;
            ang1 = t * 12.566368103027344f;
            ang2 = next * 12.566368103027344f;
            x1 = (s32)(func_0036DBF4(ang1) * r1);
            y1 = (s32)(func_0036DA14(ang1) * r1);
            x2 = (s32)(func_0036DBF4(ang2) * r2);
            y2 = (s32)(func_0036DA14(ang2) * r2);
            alpha = 0x80;
            d = *arg0 - t;
            if (d < 0.099999994039535522f) {
                alpha = (s32)(d * 1280.0f);
            }
            p0 = func_003B1248(0x8000, 0x8000, 1);
            p1 = func_003B1248(((s32)x1 + 0x800) << 4, ((s32)y1 + 0x800) << 4, 1);
            p2 = func_003B1248(((s32)x2 + 0x800) << 4, ((s32)y2 + 0x800) << 4, 1);
            r = func_003B0B78(r, p0, p1, p2, func_003B11D0(0, 0, 0, alpha, 0.0f));
            t = next;
        } while (t < *arg0);
    }
    func_003B7798(obj, (s32)r);
}
