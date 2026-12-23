/* Draws a full-screen black quad with alpha min(x * 128, 128) (GS packet: TEST/ALPHA/PRIM, RGBAQ, two XYZ2 corners
   centred on 0x800 with half the screen height D_00649DC4).
   min.s is the game's one-instruction helper here: written as C (or g++'s <? operator) the compiler schedules it
   after the mul.s latency, later than retail has it. */
#include "common.h"

static inline f32 fmin_asm(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
extern "C" {
extern void *D_00649434;
extern s32 D_00649DC4;
u32 func_003B7740(s32, f32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 func_003B11D0(s32, s32, s32, s32, f32);
u64 func_003B1248(s32, s32, s32);
u64 *func_003B0A48(u64 *, u64, u64, u64);
void func_003B7798(s32, s32);

void func_00390908(f32 x) {
    s32 base = *(s32 *)((u8 *)D_00649434 + 0x3C);
    u64 *p;
    u64 c, b, a;

    p = (u64 *)func_003B7740(base, 0.0f);
    p = func_003AFE58(p, 0x42, 0x8000000044ULL);
    p = func_003AFE58(p, 8, 5);
    p = func_003AFE58(p, 0x47, 0x31001);
    c = func_003B11D0(0, 0, 0, (s32)fmin_asm(x * 128.0f, 128.0f), 1.0f);
    b = func_003B1248(0x9000, (D_00649DC4 / 2 + 0x800) << 4, 0);
    a = func_003B1248(0x7000, (0x800 - D_00649DC4 / 2) << 4, 0);
    func_003B7798(base, (s32)func_003B0A48(p, a, b, c));
}
}
