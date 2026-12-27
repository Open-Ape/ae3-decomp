#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* low word of a quad as a float (the game's lane read) */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

f32 angleOfZX(f32, f32);

/* Returns the angle of a direction around the vertical axis in radians, from -pi to pi; 0 looks along +z and a quarter
 * turn along +x. */
/* passes lanes z and x of v */
f32 angleOfDirection(u128 v)
{
    register f32 x asm("$14"); /* matching device: register pin */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return angleOfZX(GetX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)), x);
}

