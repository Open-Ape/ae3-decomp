#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Message layout inferred from the stores before the virtual call. */
struct Message {
    s128 direction, zero;
    f32 strength;
    s128 key;
    s64 serial;
};

struct Self {
    u8 pad0[0x210];
    Vec start;
    u8 pad220[0x280 - 0x220];
    Vec end;
    u8 pad290[0x44D - 0x290];
    u8 active;
    u8 pad44E[2];
    s128 position;
};

struct Actor { s32 (**vt)(Actor *, Self *, s32, Message *); };

extern "C" {
extern s64 D_006A2F28;
extern s128 D_007167F0;
Actor *func_0032D214(void);
s32 func_0037A8AC(Actor *);
}

/* matching device: accumulate the three squared components in the low lane. */
static inline Vec squared(Vec v)
{
    Vec m = __builtin_mips5900_vmul(15, v, v, v);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    return __builtin_mips5900_vaddbc(15, m, m, 4, m);
}

static inline Vec normal(Vec v)
{
    /* matching device: read the architectural VU zero and one lanes. */
    register Vec zero asm("vf0");
    Vec sum = squared(v);
    return __builtin_mips5900_vmulf(15, v,
        __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, sum, 1)), v);
}

static inline Vec flatten(Vec v)
{
    s128 low;
    /* matching device: insert zero in the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(0), "r"(v));
    s128 bits = (s128)v;
    Pair high = __builtin_mips5900_pcpyud((Pair)bits, (Pair)bits);
    s128 result = (s128)__builtin_mips5900_pcpyld(high, (Pair)low);
    return (Vec)result;
}

extern "C" void func_005C4F38(Self *self, Actor *actor, s32 id, s32 unused, s128 position)
{
    s32 match = actor == func_0032D214();
    if (func_0037A8AC(actor) || match) {
        Vec a = self->end;
        Vec b = self->start;
        Vec direction = normal(flatten(__builtin_mips5900_vsub(15, a, b, b)));
        Message message;
        s64 serial = D_006A2F28++;
        /* matching device: keep the serial live until the final store through msg. */
        Message *msg = &message;
        message.zero = 0;
        message.direction = (s128)direction;
        message.strength = 10.0f;
        message.key = D_007167F0;
        msg->serial = serial;
        actor->vt[6](actor, self, id, msg);
        self->position = position;
        self->active = 1;
    }
}
