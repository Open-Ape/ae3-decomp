/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return scale(v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)));
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Search {
    u128 point;
    u128 direction;
    s32 kind;
    f32 distance, angle, value;
};

struct Actor {
    u8 pad0[0x210];
    u128 velocity;
    u8 pad220[0x2C];
    f32 rise;
    u8 pad250[0x210];
    f32 scale;
};

struct Owner {
    void *vtbl;
    Actor *actor;
};

struct Candidate {
    u8 pad0[0x10];
    u128 point;
};

struct Target {
    u8 pad0[0x14];
    s32 state;
    u8 pad18[0x38];
    Vec point;
};

struct State {
    u8 pad0[0x58];
    Owner *owner;
    u8 pad5C[0x14];
    u128 position;
    u8 pad80[0x2C];
    f32 height;
    u8 padB0[0x80];
    u8 heading[0x210];
    Target target;
};

extern "C" {
u128 func_0047DACC(u128, f32);
s32 func_003531A4(Target *, Search *, s32, u8);
Candidate *func_00352DA4(Target *, s32);
void func_00355A50(void *, u128, f32);
void func_0032EEE4(State *, u128);
}

static inline u128 positionOf(State *self)
{
    f32 y = self->height;
    return func_0047DACC(self->position, y);
}

/* Picks a target in the given direction, or a point ahead of the owner's motion when there is none, and turns
   towards it. */
void func_0032EEE4(State *self, u128 direction)
{
    Search search;
    f32 range = 30.0f;
    u128 position = positionOf(self);

    search.point = position;
    search.direction = direction;
    search.distance = range;
    search.angle = 3.1415923f;
    search.value = range;
    search.kind = 4;
    func_003531A4(&self->target, &search, 1, 1);

    Candidate *found = func_00352DA4(&self->target, 0);
    if (found) {
        self->target.point = (Vec)found->point;
    } else {
        Actor *actor = self->owner->actor;
        u128 velocity = setY(actor->velocity, actor->rise);
        u128 origin = positionOf(self);
        self->target.point = add(add((Vec)origin, scale((Vec)direction, 22.0f)),
                                 scale(scale((Vec)velocity, actor->scale), 8.0f));
    }

    Vec delta = sub(self->target.point, (Vec)position);
    u128 flat = setY((u128)delta, 0.0f);
    Vec facing = normalize((Vec)flat);
    func_00355A50(self->heading, (u128)facing, 10.471973f);
    self->target.state = 2;
}
