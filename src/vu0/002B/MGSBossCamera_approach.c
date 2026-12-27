#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

/* matching device: VU0 builtins preserve the vector arithmetic and lane order. */
typedef float Vec __attribute__((vector_size(16)));

s128 mgsCamera_getEye(s32);
s128 mgsCamera_getLookAt(s32);
void mgsCamera_setEye(s32, s128);
void mgsCamera_setLookAt(s32, s128);
f32 Vector_dot(Vec, Vec);

/* matching device: use the packed-word helpers to replace the W component. */
static inline s128 position(s128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline f32 distanceSquared(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    return Vector_dot(d, d);
}

/* Moves the boss camera a part of the way, normally one fifth, towards the calculated place in every frame. */
void MGSBossCamera_approach(void *self, s32 obj)
{
    int near = 0;
    s128 a = mgsCamera_getEye(obj);
    s128 b = mgsCamera_getLookAt(obj);
    f32 step = M2C_FIELD(self, f32 *, 0x20);
    f32 inv = 1.0f - step;
    Vec x = M2C_FIELD(self, Vec *, 0);
    Vec y = M2C_FIELD(self, Vec *, 0x10);
    Vec tx = __builtin_mips5900_vmulf(15, x, step, x);
    Vec ty = __builtin_mips5900_vmulf(15, y, step, y);
    Vec ub = __builtin_mips5900_vmulf(15, (Vec)b, inv, (Vec)b);
    Vec ua = __builtin_mips5900_vmulf(15, (Vec)a, inv, (Vec)a);
    Vec second = __builtin_mips5900_vadd(15, ub, ty, ub);
    Vec first = __builtin_mips5900_vadd(15, ua, tx, ua);

    mgsCamera_setEye(obj, position((s128)first));
    mgsCamera_setLookAt(obj, position((s128)second));
    if (distanceSquared(second, M2C_FIELD(self, Vec *, 0x10)) < 0.25f &&
        distanceSquared(first, M2C_FIELD(self, Vec *, 0)) < 0.25f) {
        near = 1;
    }
    if ((u8)near) {
        M2C_FIELD(self, f32 *, 0x20) = 0.2f;
    }
}
