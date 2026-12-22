#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the transition query, the cone search and the shared owner. */
struct Query { s32 kind; f32 angle; s32 mask; };
/* The shape has its own type: the store of the search state does not alias it. The name is a guess. */
enum Shape { SHAPE_CONE = 8 };
struct Cone { s128 origin, direction; Shape kind; f32 range, angle, width; };
struct Item;
struct Targets { s32 pad; Item **items; s32 count; u8 padC[0xC]; s32 state; s32 current; };
struct Actor {
    u8 pad[0xE0];
    s128 facing;
    u8 padF0[0x3D0 - 0xF0];
    u8 sound[0x40C - 0x3D0];
    Targets *targets;
};
struct Owner {
    u8 pad[0x45];
    bool busy;
    u8 pad46[0x50 - 0x46];
    s128 target;
};
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[8];
    bool fired, hit;
    s32 delay, timer;
};

/* matching device: read the low vector word as a float. */
static inline f32 getX(Vec v) { f32 x; __asm__("sll %0,%1,0" : "=r"(x) : "r"(v)); return x; }

static inline f32 distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX(d));
}

extern "C" {
void *func_0033F41C(Actor *, Query *);
s32 func_003501C8(void *, const void *, s32, s32);
void func_0032DFB8(Owner *);
void func_003497A8(void *, s32);
s32 func_0032E164(Owner *, Vec *);
void func_00352944(Item *);
void func_003531A4(Targets *, Cone *, s32, s32);
void func_0032E0D8(Owner *);
void *func_0034C48C(Actor *, s32);

void *func_00594B98(Self *self)
{
    Actor *actor = self->actor;
    Query query;
    query.kind = --self->timer <= 0 ? 0x3D : 1;
    query.angle = -1.0f;
    query.mask = 10;
    void *next = func_0033F41C(actor, &query);
    if (next) {
        self->owner->busy = false;
        return next;
    }
    if (!self->fired && --self->delay == 0) {
        Cone cone;
        cone.direction = actor->facing;
        cone.origin = 0;
        cone.kind = SHAPE_CONE;
        cone.range = 80.0f;
        cone.angle = 0.785398066f;
        cone.width = 20.0f;
        func_003501C8(actor, &cone, 1, 0x12);
        func_0032DFB8(self->owner);
#ifdef VERSION_SCPS_15096
        func_003497A8(actor->sound, 0x2B);
#else
        func_003497A8(actor->sound, 0x2C);
#endif
        self->fired = true;
    }
    if (self->fired) {
        Vec point;
        if (func_0032E164(self->owner, &point)) {
            s128 target = self->owner->target;
            if (distance(point, (Vec)target) < 8.0f) {
                Targets *targets = actor->targets;
                if (targets->count > 0) {
                    Item *item = targets->items[targets->current];
                    if (item) {
                        func_00352944(item);
                        Cone cone;
                        cone.direction = actor->facing;
                        cone.origin = target;
                        cone.kind = SHAPE_CONE;
                        cone.range = 35.0f;
                        cone.angle = 3.14159226f;
                        cone.width = 0.0f;
                        targets->state = 0x12;
                        func_003531A4(targets, &cone, 1, 1);
                        if (targets->count > 0) {
                            func_0032E0D8(self->owner);
                            self->hit = true;
                            return func_0034C48C(actor, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}
