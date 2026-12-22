/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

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

/* Layouts and names are inferred from the query results and the field accesses. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};

struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x5A0];
    Vec aim;
};

struct State {
    void *vtbl;
    Actor *actor;
    u8 pad8[0x68];
    Vec point;
    Vec normal;
    s32 timer;
};

extern "C" {
/* matching device: const, so both factors of the timer are loaded right before their use, as in the game. */
extern const f32 D_00635484;
Vec func_0034628C(Actor *);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
void func_002903B8(Hit *, u128, u128, s32, s32, s32, f32);
s32 func_00290864(Hit *);
void func_0032F8C0(State *);
}

static inline s32 touchesSurface(Hit *hit)
{
    return hit->hit && (func_00290864(hit) & 8) != 0;
}

/* Looks ahead for a surface once the timer has run out; until then it checks that the last one is still there. */
void func_0032F8C0(State *self)
{
    Actor *actor = self->actor;
    Hit ahead, behind;
    Vec point, normal;
    s32 found;

    if (self->timer <= 0) {
        Vec dir = func_0034628C(actor);
        Vec from = add(actor->aim, scale(dir, 3.0f));
        Vec to = add(from, scale(dir, 6.0f));
        func_002903B8(&ahead, (u128)from, (u128)to, 0, 0, 0, 6.0f);
        found = touchesSurface(&ahead);
        point = ahead.point;
        normal = ahead.normal;
    } else {
        Vec pos = (Vec)setY(actor->position, actor->height);
        func_0029023C(&behind, add(pos, scale(self->normal, 8.0f)), sub(pos, scale(self->normal, 7.0f)), 0, 0, 0);
        found = touchesSurface(&behind);
        point = behind.point;
        normal = behind.normal;
    }

    if (found) {
        self->normal = normal;
        self->point = add(point, scale(normal, 2.0f));
        self->timer = (s32)(D_00635484 * 2.4999988f * 0.016666666f);
    } else {
        self->timer--;
    }
}
