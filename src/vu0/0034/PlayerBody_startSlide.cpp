#include "common.h"

// Sets the speed; a non-zero speed also resets the blend to 0.5 and caches the length of the velocity vector.

typedef float v4sf __attribute__((vector_size(16)));

/* lane x as float (sll x,x,0) and the game's square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 Length(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return LengthX(d);
}

struct Obj {
    u8 pad0[0x210];
    v4sf vel;
    u8 pad220[0x1E0];
    f32 blend;
    u8 pad404[0x3BC];
    f32 length;
    f32 speed;
};

extern "C" void PlayerBody_startSlide(Obj *o, f32 speed)
{
    o->speed = speed;
    if (speed == 0.0f) {
        o->length = 0.0f;
    } else {
        o->blend = 0.5f;
        o->length = Length(o->vel);
    }
}
