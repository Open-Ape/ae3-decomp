#include "common.h"
#include "game/objects/BreathPuff.h"

/* The copied settings and the four equal-sized entries are inferred from the initialization loop and calls. */
struct Settings { u128 data[19]; };
struct Entry { u128 data[7]; };
struct Name { u128 lo, hi; };
struct EntityState { const char *vt; u8 pad[0x3C]; };

extern "C" {
extern const char BreathPuff_vtable[], VInitState_vtable[], D_007168D0[];
void EntityTransform_construct(Entry *);
void EntityStateMachineHandle_construct(void *, BreathPuff *);
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityStateMachine_change(void *, EntityState *);
}

extern "C" void BreathPuff_construct(BreathPuff *self, s32 id, const Settings *settings)
{
    self->id = id;
    self->flag = 0;
    self->vtable = BreathPuff_vtable;
    *(Settings *)&self->settings = *settings;
    EntityTransform_construct(&((Entry *)self->entries)[0]);
    EntityTransform_construct(&((Entry *)self->entries)[1]);
    EntityTransform_construct(&((Entry *)self->entries)[2]);
    EntityTransform_construct(&((Entry *)self->entries)[3]);
    self->second = self->first = -1;
    self->count = 0;
    self->active = 0;
    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->manager = manager;
    EntityState *listener = (EntityState *)::operator new(sizeof(EntityState));
    EntityState_construct_base(listener, Octaword_fromText(D_007168D0));
    listener->vt = VInitState_vtable;
    EntityStateMachine_change(self->manager, listener);
}
