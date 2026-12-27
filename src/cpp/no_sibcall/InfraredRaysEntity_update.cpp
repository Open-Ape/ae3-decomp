/* matching device: -fno-optimize-sibling-calls preserves instruction order and register allocation. */
#include "game/entity/InfraredRaysEntity.h"

typedef void **Iterator;

struct Fn {};
typedef void (*SetOn)(TriggerPart *, s32);

extern "C" {
    f32 Timer_get(f32 *);
    void Timer_advance(f32 *, f32);
    Fn TrackList_update(Iterator, Iterator, Fn);
    Fn EntityModels_update(Iterator, Iterator, Fn);
    void InfraredRaysEntity_passDisplayMessage(InfraredRaysEntity *);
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
    TriggerPart *trigger = &self->trigger;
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
    InfraredRaysEntity_passDisplayMessage(self);
    EntityModels_update(self->models, ModelsEnd(self), Fn());
    TrackList_update(PartsBegin(self), self->partsEnd, Fn());
}
