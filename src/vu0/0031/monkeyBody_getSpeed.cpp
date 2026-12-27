#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u8 pad[0x364];
    f32 f364;
    f32 f368;
    u8 pad2[0x374 - 0x36C];
    f32 f374;
    u8 pad3[0x3B4 - 0x378];
    f32 f3B4;
} Param_317B34;

typedef struct {
    u8 pad[0x8];
    Param_317B34 *param;
    u8 pad2[0x40 - 0xC];
    s32 f40;
    u8 pad3[0x60 - 0x44];
    v4sf vel;
} Obj_317B34;

static inline f32 GetX_317B34(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" f32 monkeyBody_getSpeed(Obj_317B34 *o, u8 flag)
{
    Param_317B34 *p = o->param;
    v4sf d;
    f32 r;

    if (o->f40 == 1) {
        return p->f374;
    }
    if (flag) {
        d = __builtin_mips5900_vmul(15, o->vel, o->vel, d);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        r = __builtin_sqrtf(GetX_317B34(d)) + p->f364;
        return r <? p->f368;
    }
    return p->f3B4;
}
