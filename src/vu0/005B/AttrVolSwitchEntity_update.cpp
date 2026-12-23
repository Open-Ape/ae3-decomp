#include "game/entity/AttrVolSwitchEntity.h"

/* matching device: -mvu0-use-vf1-vf31 keeps the interpolation in the VU. */
typedef float Vec __attribute__((vector_size(16)));
/* The four source vectors and shared timer suggest two linear interpolations. */
struct Tween {
    u8 pad[4];
    AttrVolSwitchEntity *owner;
    bool active;
    Vec a, b;
    Vec startA, startB, endA, endB;
    f32 timer;
};
struct Sink { s32 (**vt)(Sink *, void *); };

extern "C" {
void Timer_advance(f32 *, f32);
void EntityStateMachine_update(void *);
f32 Timer_clamp(f32 *, f32, f32);

void AttrVolSwitchEntity_update(AttrVolSwitchEntity *self)
{
    Timer_advance(&self->time, 1.0f);
    EntityStateMachine_update(self->states);
    Tween *t = (Tween *)self->volume;
    if (t) {
        f32 duration = t->owner->settings.duration;
        Timer_advance(&t->timer, 1.0f);
        Timer_clamp(&t->timer, 0.0f, duration);
        f32 u = t->timer / duration;
        f32 v = 1.0f - u;
        Vec a = __builtin_mips5900_vmulf(15, t->startA, v, t->startA);
        Vec c = __builtin_mips5900_vmulf(15, t->endA, u, t->endA);
        Vec b = __builtin_mips5900_vmulf(15, t->startB, v, t->startB);
        Vec d = __builtin_mips5900_vmulf(15, t->endB, u, t->endB);
        t->a = __builtin_mips5900_vadd(15, a, c, a);
        t->b = __builtin_mips5900_vadd(15, b, d, b);
        t->active = true;
    }
    if (self->settings.handler)
        ((Sink *)self->settings.handler)->vt[1]((Sink *)self->settings.handler, &self->modelData);
}
}
