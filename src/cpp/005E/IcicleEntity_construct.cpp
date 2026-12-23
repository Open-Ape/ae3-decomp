#include "game/entity/IcicleEntity.h"

typedef simd::Octaword Name;
struct Entry { u128 a, b, c, d, e, f, g; };

/* A state with two times. */
struct State {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    bool active;
    f32 second;
    u8 pad4C[4];
};
extern "C" {
extern const char D_00718F30[], IcicleEntity_vtable[], D_006B54C8[], D_00718F38[], PrepareState_vtable[];
extern const Name D_00718F10;
void Entity_construct_base(IcicleEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_0037D5C0(void *);
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, IcicleEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void *func_0037A1CC(Entry *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void *func_0027F8CC(void *, const Name *, void *, s32);
void func_00267F8C(void *, void *);
}

extern "C" void IcicleEntity_construct(IcicleEntity *self, const IcicleEntitySettings *settings)
{
    Entry result;
    /* matching device: preserve the spare name slot between the result and argument. */
    Name scratch;
    Name name;
    Entity_construct_base(self, D_00718F30, sizeof(IcicleEntity), &settings->name, 5);
    *(const char **)self = IcicleEntity_vtable;
    self->settings = *settings;
    /* matching device: keep the entry address in s2 through the model setup. */
    register Entry *entry asm("s2") = (Entry *)&self->transform;
    func_00379864(entry);
    self->velocity = 0.0f;
    f32 zero = self->velocity;
    Timer_set(&self->time, zero);
    self->falling = 0;
    Timer_set(&self->fallTime, zero);
    func_0037D5C0(self->messages);
    Timer_set(&self->hitTime, zero);
    self->trigger.vtable = D_006B54C8;
    self->hit = 0;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = 0;
    name = self->settings.place;
    func_00379B9C(&result, name, 1);
    *entry = result;
    self->velocity = zero;
    self->time = zero;
    self->fallTime = zero;
    self->scale = zero;
    self->falling = 0;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    State *state = (State *)::operator new(sizeof(State));
    Octaword_fromText(&name, D_00718F38);
    EntityState_construct_base(state, name);
    state->vt = PrepareState_vtable;
    Timer_set(&state->timer, zero);
    Timer_set(&state->second, zero);
    state->active = 0;
    EntityStateMachine_change(self->states, state);
    void *resource = func_0037A1CC(entry);
    void *context = func_00281870();
    name = D_00718F10;
    self->model = func_0027F8CC(func_0028197C(context, name), &self->settings.model, resource, 0);
    func_00267F8C(self->model, func_0037A1CC(entry));
}
