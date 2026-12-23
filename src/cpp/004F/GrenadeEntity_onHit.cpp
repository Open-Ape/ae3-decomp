#include "game/entity/GrenadeEntity.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lane pairs with ppacw. */
static inline Vec pair(f32 top, f32 bottom)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(top), "r"(bottom));
    return result;
}

struct Event {
    Entity *owner;
    Vec position, first, second;
};

extern "C" {
void func_00239494(void *, u32, Event);
s32 func_00238C80(void *, Vec, simd::Octaword *, Vec, f32);
s32 func_00238D48(s128, const simd::Octaword *);
void Entity_kill(Entity *);
s32 func_001651E4(void *);
void func_00165220(u16 *);

s32 GrenadeEntity_onHit(GrenadeEntity *self)
{
    struct { u128 result; simd::Octaword params; } work;
    Event event;

    /* matching device: hold the high pair separately through the final pack. */
    register Vec high asm("s0") = pair(0.0f, 0.0f);
    Vec low = pair(1.0f, 0.0f);
    Vec dir = __builtin_mips5900_ppacw(high, low);
    work.params = self->params->struckEffect;
    func_00238C80(&work.result, (Vec)self->location, &work.params, dir, 1.0f);
    work.params = self->params->struckSound;
    func_00238D48((u128)self->location, &work.params);
    event.position = (Vec)self->location;
    /* matching device: set the event owner before passing the type in a1. */
    register u32 type asm("a1");
    asm("sw %2,%0\n\tli %1,4" : "=m"(event.owner), "=r"(type) : "r"(self), "r"(event.position));
    /* matching device: order the owner and position before the direction copies. */
    asm("" : "+r"(dir) : "m"(event.position));
    event.first = dir;
    event.second = dir;
    func_00239494(&self->link, type, event);
    Entity_kill(self);
    if (func_001651E4(self->trail))
        func_00165220(self->trail);
    return 1;
}
}
