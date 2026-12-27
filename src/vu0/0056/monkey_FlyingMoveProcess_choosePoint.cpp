/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Names inferred from the random directions, the map test and the two animations. */
struct Name { s128 v[2]; };
struct Model { u8 pad[0x40]; s128 position; };
struct Names { u8 pad[0x120]; Name far; u8 pad140[0xE0]; Name near; };
struct Ranges { u8 pad[0x368]; f32 far; u8 pad36C[0x48]; f32 near; };
struct Owner {
    u8 pad[8];
    Ranges *ranges;
    u8 padC[4];
    Names *names;
    Model *model;
    u8 pad18[8];
    void **target;
    u8 pad24[0xC];
    void *map;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 away;
    s128 start, end, direction;
    void *hit;
    f32 duration;
};
struct Random;

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: extract the rotated Y lane as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

extern "C" {
extern Random gameRandom;
f32 Random_float(Random *, f32, f32);
s128 senses_getTarget(void **);
Vec randomHorizontalDirection();
s128 navTriangle_followLine(void *, s128, s128, void **);
f32 Vector_dot(Vec, Vec);
/* matching device: the point is returned in an integer register; its Y lane is read there. */
s128 NavTriangle_getCentre(void *);
/* matching device: declared with word arguments and a name pointer, as in the neighbouring actions. */
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_setRate(Model *, u32, f32);
}

static inline f32 distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    return __builtin_sqrtf(Vector_dot(d, d));
}

/* Tries random points around the model and keeps the one farthest from the target (when moving away) or from the start,
   then plays the matching animation. */
extern "C" void monkey_FlyingMoveProcess_choosePoint(Action *p)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    Ranges *ranges = owner->ranges;
    Names *names = owner->names;
    void *map = owner->map;
    s128 target = senses_getTarget(owner->target);
    f32 range = p->away ? ranges->far : ranges->near;
    f32 best = -1.0f;
    f32 travel = 0.0f;
    p->start = model->position;
    s32 i = 0;
    f32 reach = range * 2.0f;
    while (true) {
        void *hit;
        Vec direction = randomHorizontalDirection();
        s128 start = p->start;
        Vec step = __builtin_mips5900_vmulf(15, direction, reach, direction);
        Vec goal = __builtin_mips5900_vadd(15, (Vec)start, step, (Vec)start);
        s128 end = navTriangle_followLine(map, start, (s128)goal, &hit);
        if (hit) {
            f32 length = distance((Vec)p->start, (Vec)end);
            if (!(length < range) || i >= 32) {
                f32 score = p->away ? distance((Vec)target, (Vec)end) : length;
                if (best < score) {
                    travel = length;
                    best = score;
                    p->end = end;
                    p->direction = (s128)direction;
                    p->hit = hit;
                }
            }
        }
        i++;
        if (i >= 6 && !(best < 0.0f))
            break;
    }
    p->end = setY(p->end, getY(NavTriangle_getCentre(p->hit)) + Random_float(&gameRandom, -15.0f, 15.0f));
    p->duration = travel / range;
    if (p->away) {
        if (Puppet_setMotion(model, &names->far, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
        Puppet_setRate(model, 0, 2.0f);
    } else {
        if (Puppet_setMotion(model, &names->near, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
        Puppet_setRate(model, 0, 1.0f);
    }
}
