#include "game/entity/InfraredRaysEntity.h"

extern "C" {
extern const char D_00719020[], InfraredRaysEntity_vtable[], D_006B55C0[];
void Entity_construct_base(InfraredRaysEntity *, const char *, s32, const InfraredRaysEntitySettings *, s32);
void Timer_set(f32 *, f32);
void func_0037D5C0(void *);
}

extern "C" void InfraredRaysEntity_construct(InfraredRaysEntity *self, const InfraredRaysEntitySettings *settings)
{
    /* matching device: preserve the two temporary quadwords below the timer. */
    u128 scratch[2];
    f32 initial;
    Entity_construct_base(self, D_00719020, sizeof(InfraredRaysEntity), settings, 5);
    *(const void **)self = InfraredRaysEntity_vtable;
    self->settings = *settings;
    /* matching device: keep the zero shared by the timer calls in f20. */
    register f32 zero asm("$f20") = 0.0f;
    self->started = 0;
    self->first = 0;
    self->second = 0;
    self->models = 0;
    self->modelsEnd = 0;
    self->modelsLimit = 0;
    self->parts = 0;
    self->partsEnd = 0;
    self->partsLimit = 0;
    self->model = 0;
    Timer_set(&self->time, zero);
    Timer_set(&self->touchTime, zero);
    self->trigger.vtable = D_006B55C0;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = 0;
    func_0037D5C0(self->messages);
    Timer_set(&initial, 100.0f);
    self->touchTime = initial;
}
