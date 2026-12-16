#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* low word of a quad as a float (the game's lane read) */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

f32 func_0035AA50(f32, f32);

/* passes lanes z and x of v */
f32 func_00359E48(u128 v)
{
    register f32 x asm("$14"); /* matching device: register pin */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return func_0035AA50(GetX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)), x);
}

