#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pextlw asm helper to replace the y word of a vector */
static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "0"(y), "r"((v4si)v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

struct Obj_001A65B8 {
    v4sf origin;
    u8 pad0[0x30 - 0x10];
    v4sf dir;
    u8 pad1[0x68 - 0x40];
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
};

extern "C" f32 enemyAttack_evaluateParabola(f32, f32, f32);

/* Returns the point on the parabolic path at the current frame. */
extern "C" u128 enemyAttack_getParabolicPosition(Obj_001A65B8 *self)
{
    f32 t = self->unk68 * self->unk78 / self->unk7C;
    f32 y = enemyAttack_evaluateParabola(self->unk6C, self->unk70, t);
    v4sf d = self->dir;
    d = __builtin_mips5900_vmulf(15, d, t, d);
    v4sf p = (v4sf)SetY((u128)d, y);
    return (u128)__builtin_mips5900_vadd(15, self->origin, p, p);
}
