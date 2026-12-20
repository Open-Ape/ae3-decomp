#include "common.h"
typedef int Vec __attribute__((vector_size(16)));

/* Offsets inferred from the two timer calls and the scale stores. */
struct Actor {
    u8 pad0[0xD0];
    Vec offset;
    u8 padE0[0x160];
    f32 a, b;
    u8 pad248[4];
    f32 x, y, z;
    u8 pad258[0x178];
    u8 part[0x94];
    f32 scale;
    u8 pad468[0x3E4];
    s32 active;
};
struct Action {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[0x2C];
    f32 timer;
};
extern "C" {
f32 func_003318A0(f32 *, f32);
f32 func_00331948(f32 *);
s32 func_0033E5D8(Actor *);
s32 func_00348C24(void *, int);
s32 func_003497A8(void *, int);
}

/* matching device: pack the scalar float bits for the vector constructor. */
static inline Vec pair(f32 hi, f32 lo)
{
    Vec r;
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

extern "C" s32 func_00581EF4(Action *self)
{
    Actor *actor = self->actor;
    f32 *timer = &self->timer;
    void *part = actor->part;
    actor->offset = __builtin_mips5900_ppacw(pair(0.0f, 0.0f), pair(7.0f, 0.0f));
    /* matching device: use the GNU C++ maximum operator for max.s. */
    f32 amount = func_00331948(timer) >? -359.63998f;
    if (func_003318A0(timer, self->timer) < 1.0f) {
        f32 value = amount * actor->scale;
        actor->b = 0.0f;
        actor->a = 0.0f;
        actor->x = value;
        actor->z = value;
        actor->y = value;
    }
    int result = 0;
    if (!actor->active) {
        func_003497A8(part, 15);
        func_00348C24(part, 4);
        result = func_0033E5D8(actor);
    }
    return result;
}
