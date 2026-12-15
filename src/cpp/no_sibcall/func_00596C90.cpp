/* matching device: -fno-optimize-sibling-calls for instruction selection and scheduling */
#include "common.h"

typedef int Vec __attribute__((vector_size(16)));
struct Owner { u8 pad[0xD0]; Vec vector; };
struct Context { u8 pad[0x20]; Owner *owner; };
struct State;
extern "C" s32 func_00344E14(u8 *);
extern "C" State *func_0033E930(Owner *, u8, f32, f32);

/* matching device: pack pairs of scalar words in general registers */
static inline Vec Pair(float hi, float lo)
{
    Vec v;
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(hi), "r"(lo));
    return v;
}

extern "C" State *func_00596C90(Context *self)
{
    Vec lo = Pair(6.0f, 0.0f);
    Vec hi = Pair(0.0f, 0.0f);
    Owner *owner = self->owner;
    owner->vector = __builtin_mips5900_ppacw((Vec)hi, (Vec)lo);
    if (func_00344E14((u8 *)owner))
        return func_0033E930(owner, 1, 0.5f, -12.0f);
    return 0;
}
