#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* low word of a quad as a float (the game's lane read) */
/* matching device: sll x,x,0 asm to read the low word of a 128-bit value as a float (as src/cpp/001E/func_001E7510.cpp) */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(u128 v)
{
    return GetX((u128)__builtin_mips5900_prot3w((v4si)v));
}

struct P_1E7578 {
#ifdef VERSION_SCPS_15096
    u8 pad[0xF4];
#else
    u8 pad[0xFC];
#endif
    f32 fFC;
    f32 f100;
#ifdef VERSION_SCPS_15096
    u8 padFC[0x13C - 0xFC];
#else
    u8 pad104[0x13C - 0x104];
#endif
    f32 f13C;
    f32 f140;
    u8 pad144[0x260 - 0x144];
    u128 q260;
    u8 pad270[8];
    f32 f278;
    f32 f27C;
#ifndef VERSION_SCPS_15096
    u8 pad280[0x10];
    s32 i290;
#endif
};
struct O_1E7578 {
    u8 pad[0x18];
    P_1E7578 *p;
};

extern "C" void func_004CB8B8(P_1E7578 *, f32, f32, f32, f32);

extern "C" void func_001E7578(O_1E7578 *o)
{
    P_1E7578 *p = o->p;
#ifdef VERSION_SCPS_15096
    {
#else
    if (p->i290 < 2) {
#endif
        f32 x = GetX(p->q260);
        f32 y = GetY(p->q260);
        func_004CB8B8(p, x - p->fFC, y - p->f100, p->f13C, p->f140);
        P_1E7578 *q = o->p;
        q->f278 += x;
        q->f27C += y;
        q->fFC = x;
        q->f100 = y;
    }
}
