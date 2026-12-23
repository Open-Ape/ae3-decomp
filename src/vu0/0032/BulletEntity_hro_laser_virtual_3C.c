/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

s32 func_0020B468(char *);
s32 func_00327278(u128, u128, u128, f32);
void func_0020C0F8(f32, f32, f32, f32);

void BulletEntity_hro_laser_virtual_3C(char *self)
{
    if (FIELD(s16, self, 136) > 0 && --FIELD(s32, self, 140) == 0) {
        u8 *p = (u8 *)func_0020B468(self + 88);
        Vec pos = FIELD(Vec, p, 48);
        Vec offset = (Vec)Pack(0, -25, 0, 0);
        Vec end = __builtin_mips5900_vadd(15, pos, offset, pos);
        func_00327278((u128)pos, (u128)end, FIELD(u128, self, 112), 1.0f);
        if (FIELD(s16, self, 134) == 0)
            func_0020C0F8(0.4f, 2.0f, 0.4f, 0.0f);
        FIELD(s32, self, 140) -= 12;
        --FIELD(s16, self, 136);
    }
}
