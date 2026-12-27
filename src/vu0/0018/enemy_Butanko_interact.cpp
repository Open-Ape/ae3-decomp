/* Update step of an actor: pushes every target in reach, then turns the actor while a target it can test is in front
   of it. Layout inferred from the query results, the virtual calls and the transform loads. */
#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Model { u8 pad[0x40]; Vec pos, dir; };
struct Event { virtual void first(); virtual void second(); virtual s32 type(); };
struct State;
struct StateOps {
    void *pad[2];
    s32 (*type)(State *);
};
struct State { StateOps *ops; };
struct Source { u8 pad[4]; Event *event; };
struct Target;
struct TargetOps {
    void *pad[2];
    s32 (*test)(Target *, s128);
    void *gap[3];
    s32 (*send)(Target *, void *, s32, s128 *);
};
struct Target {
    TargetOps *ops;
    u8 pad[0x2C];
    Vec pos;
};
struct Hit { Target *target; s32 part; };
struct List { Hit *data; s32 count; bool active; };

struct Actor {
    u8 pad[4];
    void *owner;
    u8 pad8[0x18];
    Model *model;
    u8 pad24[0x35C];
    s128 direction;
    u8 pad390[0x300];
    State *state;
    u8 pad694[0x114];
    s32 mode;
};
struct Callback { void *vt; Actor *actor; };

extern "C" {
extern f32 game_pictureTime;
extern u8 enemy_Butanko_ImpactReceiver_vtable[];
extern const s128 D_006D0DF0; /* "enemy" */
extern const Name D_006D11B0;
const Name *Puppet_getMotionName(Model *, s32);
f32 Puppet_getAngle(Model *);
void Puppet_setAngle(Model *, f32);
/* matching device: the matched definition takes the callback address as a word. */
void Puppet_visitEvents(Model *, Callback *);
void FoundObjects_constructInSphere(List *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);
s32 enemy_Butanko_interact(Actor *self, Source *source);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

/* Replaces the Y lane while keeping X, Z and W. */
static inline s128 withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec dotSum(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

/* The squared length and the result share one variable. */
static inline Vec normalize(s128 q)
{
    Vec v = (Vec)q;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec normalizeInPlace(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dotSum(v, v), 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline f32 firstLane(Vec v)
{
    f32 x;
    /* matching device: extract the low lane before moving it into the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline bool same(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

static inline s32 stateType(Actor *self)
{
    State *state = self->state;
    /* matching device: issue the receiver load separately from the vtable load. */
    asm("" : "+r"(state) : : "memory");
    return state->ops->type(self->state);
}

s32 enemy_Butanko_interact(Actor *self, Source *source)
{
    Callback cb;
    cb.actor = self;
    cb.vt = enemy_Butanko_ImpactReceiver_vtable;
    Puppet_visitEvents(self->model, &cb);
    if (self->mode != 2 && source->event->type() == 10 && stateType(self) == 2) {
        const Name *key = Puppet_getMotionName(self->model, 0);
        Name name = D_006D11B0;
        if (same(*key, name)) {
            List hits;
            FoundObjects_constructInSphere(&hits, (s128)self->model->pos, 10.0f, self->owner, 4);
            for (s32 i = 0; i < hits.count; i++) {
                Target *t = hits.data[i].target;
                Vec dir = normalizeInPlace(sub(t->pos, self->model->pos));
                self->direction = (s128)dir;
                t->ops->send(t, self->owner, hits.data[i].part, &self->direction);
            }
            EntityHitList_destruct(&hits);
        }
    }
    if (source->event->type() == 9 || source->event->type() == 2 || source->event->type() == 10 ||
        source->event->type() == 7) {
        List hits;
        FoundObjects_constructInSphere(&hits, (s128)self->model->pos, 5.0f, self->owner, 1);
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            if (target->ops->test(target, D_006D0DF0)) {
                Model *model = self->model;
                Vec forward = normalize(withY(sub(target->pos, model->pos), 0.0f));
                if (firstLane(dotSum(forward, model->dir)) > 0.0f) {
                    f32 angle = Puppet_getAngle(model) + game_pictureTime * 6.283185482f;
                    if (angle > 3.141592741f)
                        angle -= 6.283185482f;
                    Puppet_setAngle(self->model, angle);
                }
            }
        }
        EntityHitList_destruct(&hits);
    }
    return 0;
}
