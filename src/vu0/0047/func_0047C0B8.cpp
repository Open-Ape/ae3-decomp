#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction and scale. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Inferred from the state and timer tests common to these handlers. */
struct Object {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0xD8];
    u8 active;
    u8 gap1D9[0x117];
    s32 mode;
    u8 gap2F4[0xC];
    f32 low, high;
    u8 gap308[0x3C];
    f32 duration;
    u8 gap348[0x1CF8];
    u8 motion[0x10];
    s128 saved;
    f32 time;
    u8 gap2064[12];
    s128 end;
    Vec velocity;
};

static inline s128 WithY(s128 pos, f32 y)
{
    Pair low;
    /* matching device: combine the original x with the scalar y word. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    Pair high = __builtin_mips5900_pcpyud((Pair)pos, (Pair)pos);
    return (s128)__builtin_mips5900_pcpyld(high, low);
}

/* matching device: keep the result in a vector register up to the velocity store. */
static inline Vec Velocity(s128 end, s128 start, f32 scale)
{
    Vec diff = __builtin_mips5900_vsub(15, (Vec)end, (Vec)start, (Vec)end);
    return __builtin_mips5900_vmulf(15, diff, scale, diff);
}

extern "C" {
void func_00104470(Object *, s32);
void func_00108148(void *);
void func_001043E8(Object *, s32, u8);

void func_0047C0B8(Object *p)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0: {
        /* matching device: retain the motion address across the step update. */
        register void *motion asm("s0") = p->motion;
        p->saved = p->pos;
        p->end = WithY(p->pos, p->low);
        f32 scale = 1.0f;
        p->velocity = Velocity(p->end, p->saved, scale);
        p->mode = 2;
        p->time = scale;
        /* matching device: keep the motion pointer live through the vector stores. */
        asm("" : "+r"(motion));
        func_00104470(p, 1);
        func_00108148(motion);
        break;
    }
    case 1:
        func_00104470(p, 1);
        p->timer = 1.0f;
        break;
    case 2:
        p->active = 1;
        func_001043E8(p, 1, 1);
        break;
    }
    p->pos = p->saved;
}
}
