#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

// (x, y, 0, 0)
static inline v4si Vec2(f32 x, f32 y)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (0, 0, 0, 0). The "memory" clobber keeps this pack after the preceding call, where retail has it. Without it
// the compiler builds the zero vector three calls earlier and needs one more saved register.
static inline v4si Zero()
{
    v4si h, r;
    __asm__("ppacw %0,%1,%2" : "=r"(h) : "r"(0.0f), "r"(0.0f));
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(h), "r"(h) : "memory"); /* matching device: barrier */
    return r;
}
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
};
struct Step {
    virtual void v0();
    virtual void v1();
};
struct Sub {
    s32 f4[0x1C];
    s32 col[4];
    u8 f84;
    u8 f85;
};
struct Sprite {
    s32 f0;
    Sub sub;
};
struct Menu {
    u8 pad[0x160];
};
struct Pad {
    u8 pad[0x10];
};
struct Obj {
    u8 pad0[0x2D8];
    s32 f2D8;
    s32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x73C - 0x2E4];
    s32 f73C;
    u8 pad740[0x760 - 0x740];
    Sprite *f760;
    f32 f764;
    f32 f768;
    f32 f76C;
    u8 pad770[0x830 - 0x770];
    u8 f830;
    u8 pad831[0x840 - 0x831];
    Menu f840;
    void *f9A0;
};
extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 D_00649DC4;
#endif
extern f32 D_00635484;
extern Pad D_00699D38[];
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
Sprite *func_002886C0(s32);
s32 func_00288684(s32, const char *);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288BD4(Sprite *, s32, u8);
void func_00257FD8(Menu *, s32, s32, v4si) throw();
void func_00257ED4(Menu *, v4si, v4si, const char *, const char *, const Name &) throw();
s32 func_00257DA0(Menu *, s32, s32, s32, s32);
Name Octaword_fromText(const char *) throw();
s32 func_00362178(const Name &);
void *func_00256F00(Menu *);
void *func_0038AA78(Pad *, s32);
void func_002580AC(Menu *);
void func_0025AB24(void *, f32, f32);
void func_00256EE0(Menu *, s32, s32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_002F8F04(Obj *self, Step *step);
}

void func_002F8F04(Obj *self, Step *step)
{
    f32 fade = 0.25f;

    switch (func_0025B1E0(step)) {
    case 0: {
        self->f760 = func_002886C0(3);
        func_00288AB0(self->f760, func_00288684(3, "menu_back"), -1, -1);
        self->f760->sub.f85 = 4;
        func_002889A8(self->f760, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *s = self->f760;
            s->sub.col[0] = 0;
            s->sub.col[1] = 0;
            s->sub.f4[0] &= ~2;
            s->sub.col[2] = 0;
            s->sub.col[3] = 0;
            func_00288BD4(s, 0, 1);
        }
#ifdef VERSION_SCPS_15096
        f32 height = D_00649DC4;
#endif
        self->f73C = 1;
        self->f2D8 = 1;
        self->f830 = 1;
#ifdef VERSION_SCPS_15096
        func_00257FD8(&self->f840, 1, 1, Vec2(0.0f, -24.0f / height));
        /* matching device: pack the zero pair in s0 and its four-lane copy in s1. */
        register v4si pair asm("s0");
        __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(0.0f));
        v4si pos = Vec2(49.0f / 512.0f, 92.0f / D_00649DC4);
        register v4si origin asm("s1") = __builtin_mips5900_ppacw(pair, pair);
        /* matching device: finish the pack after reading the display height. */
        __asm__("" : "+r"(origin) : : "memory");
        func_00257ED4(&self->f840, pos, origin, "monitor", "apefist_exit",
                      Octaword_fromText("minigame_manual"));
#else
        func_00257FD8(&self->f840, 1, 1, Vec2(0.0f, -24.0f / 448.0f));
        func_00257ED4(&self->f840, Vec2(49.0f / 512.0f, 0.20535712f), Zero(), "monitor", "apefist_exit",
                      Octaword_fromText("minigame_manual"));
#endif
        func_0025B2AC(step);
        func_0025B208(step, 3, 0);
        break;
    }
    case 1:
        func_0025B2AC(step);
        break;
    case 2: {
        s32 i;
        Pair sel = *(Pair *)func_00256F00(&self->f840);

        for (i = 0; i < 2; i++) {
            Pad *p = &D_00699D38[i];

            if ((s32)func_0038AA78(p, 0) == 6 || ((s32)func_0038AA78(p, 0) == 5 && sel.a == 1)) {
                if ((s32)func_0038AA78(p, 0) == 6) {
                    func_00362178(Octaword_fromText("COM3_NSYS_Cansel"));
                } else {
                    func_00362178(Octaword_fromText("COM3_NSYS_OK"));
                }
                self->f73C = 0;
                self->f2D8 = 4;
                self->f830 = 0;
                self->f2DC = -1;
                func_002580AC(&self->f840);
                func_00256EE0(&self->f840, 1, 0);
                func_0025B284(step, 9);
                func_0025B208(step, 4, 0);
                break;
            }
            if ((s32)func_0038AA78(&D_00699D38[i], 0) == 5) {
                func_00362178(Octaword_fromText("COM3_NSYS_OK"));
                self->f830 = 0;
                self->f2D8 = 4;
                self->f2DC = -1;
                func_002580AC(&self->f840);
                func_0025AB24(self->f9A0, 0.0f, fade);
                func_0025B284(step, 9);
                func_0025B208(step, 7, 0);
                break;
            }
        }
        break;
    }
    case 3:
        self->f768 = 0.15f;
        self->f764 = 0.0f;
        self->f76C = 128.0f / (D_00635484 * self->f768);
        func_0025B284(step, 5);
        break;
    case 4:
        self->f768 = 0.15f;
        self->f764 = 128.0f;
        self->f76C = -128.0f / (D_00635484 * self->f768);
        func_0025B284(step, 5);
        break;
    case 5: {
        s32 i;

        self->f764 += self->f76C;
        if (self->f764 > 128.0f) {
            self->f764 = 128.0f;
            func_0025B2E0(step);
        } else if (self->f764 < 0.0f) {
            self->f764 = 0.0f;
            func_0025B2E0(step);
        }
        for (i = 0; i < 4; i++) {
            Sub *sub = &self->f760->sub;
            sub->col[i] = (sub->col[i] & 0xFFFFFF) | ((u32)(self->f764 * 0.7f) << 24);
        }
        break;
    }
    case 6:
        func_0026CD6C(fade);
        func_0025B284(step, 8);
        break;
    case 7:
        func_0026CCF0(fade);
        func_0025B284(step, 8);
        break;
    case 8:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 9:
        self->f2E0 = 1;
        func_002580AC(&self->f840);
        func_00288BD4(self->f760, 9, 1);
        if (step) {
            step->v1();
        }
        return;
    }
    if (self->f830 && (func_00257DA0(&self->f840, 0, 0, 1, 0) || func_00257DA0(&self->f840, 1, 0, 0, 0))) {
        func_00362178(Octaword_fromText("COM3_NSYS_Cursor"));
    }
}
