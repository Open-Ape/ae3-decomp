#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from paired position, time, target and velocity stores. */
struct Motion {
    Vec pos;
    f32 time;
    s128 target;
    Vec velocity;
    u8 gap[16];
};
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    f32 scale;
    u8 gap80[0x60];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x30];
    void *other;
    u8 gap134[0x7C];
    u8 active;
    u8 gap1B1[0x27];
    u8 enabled;
    u8 gap1D9[0x127];
    f32 height;
    u8 gap304[0x38];
    f32 duration;
    u8 gap340[0x1D10];
    Motion a, b;
    u8 gap20F0[0xC80];
    u8 part[4];
};

extern "C" {
extern const char D_006BFC90[], D_006BFB80[];
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);
f32 func_001044B8(Object *, s32);
void func_001043E8(Object *, s32, s32);

/* matching device: -mvu0-use-vf1-vf31 enables both vector updates.
   -fno-optimize-sibling-calls keeps the common exit. */
void func_0047BF34(Object *p)
{
    /* matching device: keep the step in s2 across the two animation calls. */
    register s32 step asm("s2") = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        func_0010A73C(p->part, 0);
        func_0010A744(p->part, 0);
        func_0010EFE0(p->handle, D_006BFC90);
        f32 time = p->duration;
        p->a.time = 0.0f;
        p->a.pos = (Vec)p->pos;
        s128 target = Pack(0.0f, p->height, 0.0f, 0.0f);
        p->a.target = p->b.target = target;
        p->a.time = p->b.time = time;
        Vec a = __builtin_mips5900_vsub(15, (Vec)target, p->a.pos, (Vec)target);
        Vec b = __builtin_mips5900_vsub(15, (Vec)target, p->b.pos, (Vec)target);
        p->a.velocity = __builtin_mips5900_vmulf(15, a, 1.0f / time, a);
        p->b.velocity = __builtin_mips5900_vmulf(15, b, 1.0f / time, b);
        func_00104470(p, 1);
        break;
    }
    case 1:
        p->pos = (s128)p->a.pos;
        if (p->duration <= func_001044B8(p, 1)) {
            func_0010EFE0(p->handle, D_006BFB80);
            func_0010EFE0(p->other, D_006BFB80);
            p->enabled = step;
            p->active = step;
            p->scale = 1.0f;
            func_001043E8(p, 1, 1);
        }
        break;
    case 2:
        break;
    }
}
}
