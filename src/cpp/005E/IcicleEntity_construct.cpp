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
extern const char D_00718F30[], IcicleEntity_vtable[], IcicleTrigger_vtable[], D_00718F38[], PrepareState_vtable[];
extern const Name D_00718F10;
void Entity_construct_base(IcicleEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void MessagePipe_construct(void *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void EntityStateMachineHandle_construct(void *, IcicleEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void *EntityTransform_makeMatrix(Entry *);
void *getSceneManager();
void *SceneManager_find(void *, const Name &);
void *Scene_createModel(void *, const Name *, void *, s32);
void Model_setMatrix(void *, void *);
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
    EntityTransform_construct(entry);
    self->velocity = 0.0f;
    f32 zero = self->velocity;
    Timer_set(&self->time, zero);
    self->falling = 0;
    Timer_set(&self->fallTime, zero);
    MessagePipe_construct(self->messages);
    Timer_set(&self->hitTime, zero);
    self->trigger.vtable = (const TriggerPartMethods *)IcicleTrigger_vtable;
    self->hit = 0;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = 0;
    name = self->settings.place;
    EntityTransform_constructFromName(&result, name, 1);
    *entry = result;
    self->velocity = zero;
    self->time = zero;
    self->fallTime = zero;
    self->scale = zero;
    self->falling = 0;
    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    State *state = (State *)::operator new(sizeof(State));
    Octaword_fromText(&name, D_00718F38);
    EntityState_construct_base(state, name);
    state->vt = PrepareState_vtable;
    Timer_set(&state->timer, zero);
    Timer_set(&state->second, zero);
    state->active = 0;
    EntityStateMachine_change(self->states, state);
    void *resource = EntityTransform_makeMatrix(entry);
    void *context = getSceneManager();
    name = D_00718F10;
    self->model = Scene_createModel(SceneManager_find(context, name), &self->settings.model, resource, 0);
    Model_setMatrix(self->model, EntityTransform_makeMatrix(entry));
}
