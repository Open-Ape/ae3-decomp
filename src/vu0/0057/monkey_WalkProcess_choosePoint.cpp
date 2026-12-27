/* matching device: -mvu0-use-vf1-vf31 enables the weighted vector sum. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the target checks and the triangle point calls. */
struct Mesh;
struct Body { u8 pad[0x40]; s128 position; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x18];
    s128 target;
    bool fixed;
};

extern "C" {
extern char gameRandom[];
s32 NavTriangle_contains(Mesh *, s128, f32);
s128 NavTriangle_getCorner(Mesh *, s32);
s128 monkey_choosePointBetween(Mesh *, s128, s128);
f32 Random_nextFloat(void *);
f32 Random_float(void *, f32, f32);

#define WEIGHT_SCALE 0.8f
#define WEIGHT_BASE 0.06666666269302368f

static inline Vec scale(s128 v, f32 s)
{
    Vec r;
    r = __builtin_mips5900_vmulf(15, (Vec)v, s, r);
    return r;
}
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* Picks a random point inside the triangle unless the action already has a target. */
Vec monkey_WalkProcess_choosePoint(Action *self, Mesh *mesh)
{
    if (self->fixed) {
        if ((u8)NavTriangle_contains(mesh, self->target, 0.1f))
            return (Vec)self->target;
        return (Vec)monkey_choosePointBetween(mesh, self->actor->body->position, self->target);
    } else {
        s128 a = NavTriangle_getCorner(mesh, 0);
        s128 b = NavTriangle_getCorner(mesh, 1);
        s128 c = NavTriangle_getCorner(mesh, 2);
        f32 u = Random_nextFloat(gameRandom);
        f32 rest = 1.0f - u;
        f32 v = Random_float(gameRandom, 0.0f, rest);
        f32 w = rest - v;
        /* The first two weighted points stay in general registers until the sum. */
        f32 weightA = u * WEIGHT_SCALE + WEIGHT_BASE;
        f32 weightB = v * WEIGHT_SCALE + WEIGHT_BASE;
        w = w * WEIGHT_SCALE + WEIGHT_BASE;
        a = bits(scale(a, weightA));
        b = bits(scale(b, weightB));
        return add(add((Vec)a, (Vec)b), scale(c, w));
    }
}
}
