#include "common.h"

typedef long long v2di __attribute__((vector_size(16)));

/* matching device: both angle wraps are expanded in place. */
#define INLINE static inline __attribute__((always_inline))

extern "C" f32 func_0020C520(f32, f32);

const f32 pi = 3.1415927f;
const f32 turn = 6.2831855f;

INLINE f32 GetX(s128 v)
{
    f32 x;
    /* matching device: copy the low word as bits without converting the float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

INLINE f32 GetZ(s128 v)
{
    return GetX((s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0));
}

INLINE f32 Wrap(f32 angle)
{
    if (angle >= pi)
        angle -= turn;
    if (angle <= -pi)
        angle += turn;
    return angle;
}

/* Turns towards the target by at most one step, the short way round. */
INLINE f32 Approach(f32 angle, f32 target, f32 step)
{
    f32 delta = (target + pi) - (angle + pi);
    if (__builtin_fabsf(delta) > pi) {
        if (delta >= 0)
            delta -= turn;
        else
            delta += turn;
    }
    if (step <= __builtin_fabsf(delta)) {
        if (delta >= 0)
            delta = step;
        else
            delta = -step;
        return Wrap(delta + angle);
    }
    return target;
}

/* The heading after one step towards the direction from one point to another. The caller passes itself first. */
extern "C" f32 func_004E00BC(void *, s128 from, s128 to, f32 angle, f32 step)
{
    f32 current = Wrap(angle);
    f32 target = func_0020C520(GetZ(to) - GetZ(from), GetX(to) - GetX(from));
    /* matching device: return the result through the argument, which moves the target out of f12. */
    angle = Approach(current, target, step);
    return angle;
}
