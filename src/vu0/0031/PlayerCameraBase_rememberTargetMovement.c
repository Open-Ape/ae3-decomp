#include "common.h"
#include "m2c_macros.h"
#include "game/movies/PlayerCameraBase.h"

/* matching device: enable VU0 registers for the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline Vec SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)lo);
}

static inline Vec SumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Root(f32 x)
{
    f32 result;
    /* matching device: preserve the two latency slots before sqrt.s. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

static inline Vec Normalize(Vec v, Vec lengthSquared)
{
    /* matching device: vf0 supplies the constant w component. */
    register Vec unit asm("vf0");
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, lengthSquared, 1));
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

typedef s128 (*ReadVector)(void **);

/* Saves the target's position and facing for the next frame, updating its direction of travel only for horizontal
 * steps longer than 0.3 units. */
void PlayerCameraBase_rememberTargetMovement(PlayerCameraBase *self)
{
    void **obj = self->target;
    s128 position = M2C_FIELD(*obj, ReadVector *, 8)(obj);
    obj = self->target;
    s128 facing = M2C_FIELD(*obj, ReadVector *, 0xC)(obj);
    /* matching device: transfer the current position before fetching the previous one. */
    register Vec current asm("vf2") = (Vec)position;
    __asm__("" : "+j"(current) : : "memory");
    Vec old = *(Vec *)&self->lastPosition;
    Vec delta = __builtin_mips5900_vsub(15, current, old, old);
    /* matching device: keep the horizontal step in vf3 across the length test. */
    register Vec step asm("vf3") = SetY((s128)delta, 0.0f);
    /* matching device: retain the squared length in vf2 for the conditional normalization. */
    register Vec lengthSquared asm("vf2") = SumXYZ(__builtin_mips5900_vmul(15, step, step, step));
    /* matching device: keep both vectors live in their assigned registers. */
    __asm__("" : "+j"(lengthSquared) : "j"(step));

    if (Root(GetX(lengthSquared)) > 0.3f) {
        *(Vec *)&self->direction = Normalize(step, lengthSquared);
    }
    self->lastPosition = position;
    self->lastFacing = facing;
}
