#include "game/entity/MagnetCameraEntity.h"

typedef simd::Octaword Name;
struct Entry { u128 data[7]; };

/* A state with a time. */
struct State {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 pad44[12];
};

extern "C" {
extern const char D_00719428[], MagnetCameraEntity_vtable[], D_00719438[], VWaitingForTouchState_006B5750_vtable[];
void Entity_construct_base(MagnetCameraEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, MagnetCameraEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
}

extern "C" void MagnetCameraEntity_construct(MagnetCameraEntity *self, const MagnetCameraEntitySettings *settings)
{
    Entry result;
    Name name;
    Entity_construct_base(self, D_00719428, sizeof(MagnetCameraEntity), &settings->name, 5);
    *(const char **)self = MagnetCameraEntity_vtable;
    self->settings = *settings;
    /* matching device: retain the shared zero in f20 across calls. */
    register f32 zero asm("$f20") = 0.0f;
    func_00379864((Entry *)&self->plane);
    func_00379864((Entry *)&self->area);
    self->touched = 0;
    Timer_set(&self->touchTime, zero);
    self->camera = 0;
    self->started = 0;
    name = self->settings.plane;
    func_00379B9C(&result, name, 0);
    (Entry &)self->plane = result;
    name = self->settings.area;
    func_00379B9C(&result, name, 0);
    (Entry &)self->area = result;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    State *state = (State *)::operator new(sizeof(State));
    Octaword_fromText(&name, D_00719438);
    EntityState_construct_base(state, name);
    state->vt = VWaitingForTouchState_006B5750_vtable;
    Timer_set(&state->timer, zero);
    EntityStateMachine_change(self->states, state);
}
