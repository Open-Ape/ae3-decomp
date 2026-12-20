#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* The step test, timer and handle are shared with the other state handlers. */
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled, gap79[2], active;
    u8 gap7C[0x64];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0x1C];
    f32 a;
    u8 gap144[0x1C];
    f32 b;
    u8 gap164[0x84];
    u8 flag;
    u8 gap1E9[0x667];
    u8 part[0xE0], second[0x1090], third[0x80], fourth[4];
};
extern "C" {
extern const char D_006C1400[];
extern u8 D_00698E48[];
void func_0010EFE0(void *, const char *);
void func_0010CD64(void *, f32);
void func_00104470(Object *, s32);
void func_00168838(f32, f32);
void func_00108A08(f32);
s32 func_0036F508(void *, s32, s32);
s128 func_00359D08();
void func_0010D080(void *, s128);
void func_0010CD14(void *);
f32 func_001044B8(Object *, s32);
void func_00208470(s32);

/* matching device: -mvu0-use-vf1-vf31 enables the scaled offset.
   -fno-optimize-sibling-calls keeps both cases on the same exit. */
void func_00485298(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        p->active = p->flag = 0;
        func_0010EFE0(p->handle, D_006C1400);
        func_0010CD64(p->second, 0.6f);
        func_00104470(p, 1);
        func_00168838(2.0f, 0.4f);
        func_00108A08(0.2f);
        break;
    case 1:
        p->a = (p->a + -p->a * p->dt) * 0.95f;
        p->b = (p->b + -p->b * p->dt) * 0.95f;
        if (!func_0036F508(D_00698E48, 0, 5)) {
            Vec pos = (Vec)p->pos;
            Vec v = (Vec)func_00359D08();
            v = __builtin_mips5900_vmulf(15, v, 40.0f, v);
            /* matching device: add the position in place to the scaled offset. */
            asm("vadd.xyzw %0,%1,%0" : "+j"(v) : "j"(pos));
            func_0010D080(p->part, (s128)v);
            func_0010CD14(p->part);
            if (func_0036F508(D_00698E48, 0, 3))
                func_0010CD14(p->third);
            else
                func_0010CD14(p->fourth);
        }
        if (func_001044B8(p, 1) >= 4.0f) {
            func_00208470(0);
            func_00104470(p, 1);
        }
        break;
    case 2:
        break;
    }
}
}
