#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the shot states of this actor and its target.
   matching device: the union lets a whole position alias the float fields. */
union Point { s128 all; f32 lane[4]; };
struct Actor {
    u8 pad[0x10];
    f32 rise, drift;
    u8 pad18[8];
    Point position;
    s128 last, base;
    f32 pull, push;
    u8 pad58[4];
    f32 height, height1, height2;
    u8 pad68[0xD0 - 0x68];
    s128 scale;
    u8 padE0[0x240 - 0xE0];
    f32 dx, dy, pad248, speed, speed1, speed2;
    u8 pad258[0x580 - 0x258];
    s128 muzzle;
    u8 pad590[0x860 - 0x590];
    s128 floor;
};
struct State { void (*handler)(); s32 adjustment; };
struct Owner { u8 pad[4]; Actor *target; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    State next;
    u8 pad38[6];
    bool lost;
    u8 pad3F;
    s128 origin, muzzle;
};

/* matching device: insert Y with pextlw to keep the scalar in its integer register. */
static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}
}

extern "C" {
struct NextState;
extern const State D_0070AB50, D_0070AB58;
void func_005872A4();
s32 func_00343800(Actor *);
void func_00343FB8(Actor *);
s32 func_003439A0(Actor *, s32);
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00588C9C(Owner *);
NextState *func_0033E5D8(Actor *);
NextState *func_00351218(Action *);

NextState *func_005877B4(Action *self)
{
    Actor *actor = self->actor;
    self->origin = setY(actor->position.all, actor->height);
    self->muzzle = actor->muzzle;
    if (func_00343800(actor)) {
        actor->scale = setY(0, 3.0f);
        func_00343FB8(actor);
        /* matching device: the reference orders this store before the target is read. */
        f32 &speed = actor->speed;
        speed += 1.5f;
        f32 limit = 359.639984f;
        speed = (speed >? -limit) <? limit;
        actor->dy = 0.0f;
        actor->dx = 0.0f;
        Owner *owner = self->owner;
        /* matching device: read the position through a reference before the last two speed stores. */
        const Point &point = owner->target->position;
        s128 at = point.all;
        actor->speed1 = actor->speed2 = speed;
        s128 position = func_0047DACC(at, owner->target->height);
        f32 floor = func_0044C3A8(owner->target->floor) + 26.0f;
        if (floor - func_0044C3A8(position) < 0.0f) {
            Actor *target = owner->target;
            position = func_0047DACC(position, floor);
            target->last = target->base = target->position.all = func_0047DACC(position, 0.0f);
            target->rise = target->drift = 0.0f;
            target->height1 = target->height2 = target->height = func_0044C3A8(position);
            target->pull = target->push = 0.0f;
        }
        func_00588C9C(self->owner);
        if (!func_003439A0(actor, 2))
            self->lost = true;
        if (!func_00343800(actor)) {
            NextState *next;
            if (self->next.handler == func_005872A4 &&
                (self->next.adjustment == D_0070AB58.adjustment || !self->next.handler)) {
                void (*handler)() = D_0070AB50.handler;
                s32 adjustment = D_0070AB50.adjustment;
                self->next.handler = handler;
                self->next.adjustment = adjustment;
                next = func_00351218(self);
            } else {
                next = func_0033E5D8(actor);
            }
            return next;
        }
    }
    return 0;
}
}
