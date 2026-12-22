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

/* A color: 8 bits for each part in one word; in the Japanese version the 64 bits of a GS register. */
#ifdef VERSION_SCPS_15096
typedef u64 Color;
#else
typedef u32 Color;
#endif

/* The text panel that src/vu0/004C/func_004CAF28.cpp builds, as far as it is used here. */
struct P_1E7578 {
    u8 pad[0xA0];
#ifndef VERSION_SCPS_15096
    s32 fA0, fA4, fA8; /* not in the Japanese version */
#endif
    u8 padAC[0xE0 - 0xAC];
#ifndef VERSION_SCPS_15096
    s32 frame;         /* not in the Japanese version */
#endif
    u8 padE4[0xF0 - 0xE4];
    Color fF0, fF4;
    u8 padF8[4];
    f32 fFC;
    f32 f100;
    u8 pad104[0x124 - 0x104];
    Color f124;
    u8 pad128[0x13C - 0x128];
    f32 f13C;
    f32 f140;
    u8 pad144[0x260 - 0x144];
    u128 q260;
    u8 pad270[8];
    f32 f278;
    f32 f27C;
    u8 pad280[0x10];
#ifndef VERSION_SCPS_15096
    s32 total;         /* not in the Japanese version */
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
#ifndef VERSION_SCPS_15096
    if (p->total >= 2)
        return;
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
