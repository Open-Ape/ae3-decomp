#include "common.h"

/* matching device: use the VU0 register file and the constant vector (0,0,0,1). */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec vz asm("vf0");

/* Inferred from the query result stride, virtual calls and transform loads. */
struct Model { u8 pad[0x40]; Vec pos, dir; };
struct Owner {
    u8 pad[4];
    void *actor;
    u8 gap[0xC];
    Model *model;
    u8 gap18[0x218];
    s128 pos;
};
struct Action { u8 pad[8]; Owner *owner; };
struct Callback { void *vt; Owner *owner; };
struct Event { virtual void first(); virtual void second(); virtual s32 type(); };
struct Source { u8 pad[4]; Event *event; };
struct Target {
    virtual void first();
    virtual void second();
    virtual s32 test(s128);
    u8 pad[0x2C];
    Vec pos;
};
struct Hit { Target *target; s32 part; };
struct List { Hit *data; s32 count; bool active; };

extern "C" {
extern u8 GroundBehavior_ImpactReceiver_vtable[];
extern s8 D_007320B8;
extern Callback D_007320C0;
extern const s128 D_006CE780; /* "enemy" */
extern f32 game_pictureTime;
void Puppet_visitEvents(Model *, Callback *);
void GroundBehavior_checkFlameHits(Action *);
void FoundObjects_constructInSphere(List *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);
f32 Puppet_getAngle(Model *);
void Puppet_setAngle(Model *, f32);

static inline Vec Dot(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline Vec Flat(Vec v, f32 y)
{
    Pair xy;
    /* matching device: interleave the scalar with the low word of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: extract the low lane before moving it into the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Processes motion events and flame hits; while idle, approaching or escaping, also turns when another enemy is close
 * ahead. */
s32 GroundBehavior_interact(Action *p, Source *source)
{
    if (!D_007320B8) {
        D_007320C0.vt = GroundBehavior_ImpactReceiver_vtable;
        D_007320B8 = 1;
    }
    Callback *cb = &D_007320C0;
    cb->owner = p->owner;
    Puppet_visitEvents(p->owner->model, cb);
    GroundBehavior_checkFlameHits(p);
    if (source->event->type() == 11 || source->event->type() == 2 || source->event->type() == 8) {
        List hits;
        FoundObjects_constructInSphere(&hits, p->owner->pos, 5.0f, p->owner->actor, 1);
        for (s32 i = 0; i < hits.count; i++) {
            Target *t = hits.data[i].target;
            if (t->test(D_006CE780)) {
                Model *model = p->owner->model;
                Vec d = __builtin_mips5900_vsub(15, t->pos, model->pos, t->pos);
                Vec v = Flat(d, 0.0f);
                /* matching device: the squared length and then the unit vector stay in vf2. */
                register Vec unit asm("vf2") = Dot(v, v);
                f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, unit, 1));
                unit = __builtin_mips5900_vmulf(15, v, inv, unit);
                /* The model direction is overwritten by the dot product (same variable, same register). */
                Vec dot = model->dir;
                dot = __builtin_mips5900_vmul(15, unit, dot, dot);
                dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
                dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
                if (X(dot) > 0.0f) {
                    f32 angle = Puppet_getAngle(model) + game_pictureTime * 6.2831855f;
                    if (angle > 3.1415927f)
                        angle -= 6.2831855f;
                    Puppet_setAngle(p->owner->model, angle);
                }
            }
        }
        EntityHitList_destruct(&hits);
    }
    return 0;
}
}
