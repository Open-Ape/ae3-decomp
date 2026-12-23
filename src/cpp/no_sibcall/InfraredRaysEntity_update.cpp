/* matching device: -fno-optimize-sibling-calls preserves instruction order and register allocation. */
#include "game/entity/InfraredRaysEntity.h"

typedef void **Iterator;

struct Fn {};
typedef void (*SetOn)(InfraredRaysEntityTrigger *, s32);

extern "C" {
    f32 Timer_get(f32 *);
    void Timer_advance(f32 *, f32);
    Fn func_00525304(Iterator, Iterator, Fn);
    Fn func_005DFC8C(Iterator, Iterator, Fn);
    void func_005E4340(InfraredRaysEntity *);
}

static inline Iterator ModelsEnd(InfraredRaysEntity *self)
{
    return self->modelsEnd;
}

static inline Iterator PartsBegin(InfraredRaysEntity *self)
{
    return self->parts;
}

extern "C" void InfraredRaysEntity_update(InfraredRaysEntity *self)
{
    InfraredRaysEntityTrigger *trigger = &self->trigger;
    f32 *timer = &self->touchTime;
    f32 value;
    s32 on;

    Timer_advance(&self->time, 1.0f);
    Timer_advance(timer, 1.0f);
    value = Timer_get(timer);
    on = 1;
    if (!(value < 0.1f)) {
        on = 0;
    }
    (*(const SetOn *)self->trigger.vtable)(trigger, on);
    func_005E4340(self);
    func_005DFC8C(self->models, ModelsEnd(self), Fn());
    func_00525304(PartsBegin(self), self->partsEnd, Fn());
}
