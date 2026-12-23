// func_001F1930: two edge-triggered state machines; state 3 sets colour 1.0 / scale 0.3 on object D_0073B1F0 through
// the func_001E4BC4 / func_001E4A64 pair. Default game compiler, -Os -G0, plain C.
// The colour setters take the object first, then the five floats, then the index: (Obj *, f32 x4, f32 s, u32 idx).
// With idx second, the `li a1,2` move sits between `move a0` and the float moves after the first call, which ends
// sched1's post-call group, and the dying 1.0/0.3 values then let sched1 hoist the $f16 move (retail keeps
// f12,a0,f13,a1,f14,f15,jal,f16). With idx last all the float moves stay in the group, as in retail. Both setters
// (src/cpp/001E/func_001E4A64.cpp, func_001E4BC4.cpp) still match with this parameter order, and so does the smaller
// caller func_00289D6C with the same two calls, which did not match with idx second either.
// D_006DC5A0 is the 32-byte, 16-aligned constant { "p7_1" } (a Name) that state 2 copies to the stack. It is declared
// extern so the object's .rodata holds only the float literals: with it in the file, the section is padded to 16
// bytes and the 0.3f literal (last in the section; in retail the next function's "monitor" follows it) cannot be checked.
// buf[0x130] stands in for retail's 0x130 bytes of unused frame (frame 0x180).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern s32 D_006465B0;
extern u8 D_006465A0;
extern u8 D_006465A1;
extern s32 D_006465A4;
extern s32 D_006465A8;
extern f32 D_006465AC;
extern f32 D_006465B4;
extern s32 D_006465B8[];
extern s32 D_0073B1F0;
extern s32 D_00699D38;
extern f32 D_00635488;

s32 func_0037052C(s32);
typedef struct Obj Obj;
Obj *func_003704E8(s32);
void func_001F0268(Obj *);
s32 func_001EA9E4(s32);
s32 func_0038AA78(void *, s32);
void func_001E4BC4(Obj *, f32, f32, f32, f32, f32, u32);
void func_001E4A64(Obj *, f32, f32, f32, f32, f32, u32);
void func_001E7510(Obj *, v4si);
typedef struct { char s[32]; } __attribute__((aligned(16))) Name;
s32 func_00362178(Name *);
extern const Name D_006DC5A0;

static inline void SetBoth(s32 id, f32 r, f32 g, f32 b, f32 a, f32 s)
{
    char buf[0x130];
    Obj *o = func_003704E8(id);
    func_001E4BC4(o, r, g, b, a, s, 2);
    func_001E4A64(o, r, g, b, a, s, 2);
}
void func_001F1930(void)
{
    switch (D_006465B0) {
    case 0:
        if (D_006465A0) {
            D_006465B0 = 1;
            func_001EA9E4(D_006465B8[D_006465A8++]);
            if (D_006465A8 >= 3) {
                D_006465A8 = 0;
            }
        }
        break;
    case 1:
        if (!D_006465A0) {
            D_006465B0 = 0;
            func_001EA9E4(D_006465B8[D_006465A8++]);
            if (D_006465A8 >= 3) {
                D_006465A8 = 0;
            }
        }
        break;
    }

    switch (D_006465A4) {
    case 0:
        if (D_006465A1) {
            D_006465A4 = 1;
        }
        break;
    case 1: {
        f32 a, b;
        s32 i;
        D_006465A8++;
        a = 0.0f;
        b = a;
        for (;;) {
            a += D_00635488;
            i = 0;
            while (b < a) {
                if (++i >= 11) {
                    break;
                }
                b += 0.003333332716f;
            }
            b = a;
        }
    }
    case 2:
        D_006465B4 -= 0.005f;
        D_006465AC += D_00635488;
        D_006465A8++;
        if (D_006465B4 < 0.1f) {
            D_006465B4 = 0.1f;
        }
        func_001E7510(func_003704E8(D_0073B1F0), Vec4(0.2f, D_006465B4, 1.0f, 1.0f));
        if (func_0038AA78(&D_00699D38, 0) == 4) {
            Name name = D_006DC5A0;
            func_00362178(&name);
        }
        break;
    case 3:
        if (func_0038AA78(&D_00699D38, 0) == 4) {
            SetBoth(D_0073B1F0, 1.0f, 1.0f, 1.0f, 1.0f, 0.3f);
            D_006465A4 = 2;
        }
        break;
    }

    if (D_006465A4 != 0 && !D_006465A1) {
        if ((u8)func_0037052C(D_0073B1F0)) {
            func_001F0268(func_003704E8(D_0073B1F0));
        }
        D_006465A4 = 1;
    }
}
