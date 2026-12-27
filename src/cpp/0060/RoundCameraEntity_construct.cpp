#include "game/entity/RoundCameraEntity.h"
#include "m2c_ee_packed.h"

typedef simd::Octaword Name;
struct Entry { u128 data[7]; };
typedef RoundCameraEntitySettings Settings;
struct State {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 pad44[12];
};
struct RoundCamera {
    const char *vt;
    u8 pad[0x2C];
    s128 pos, scale;
    u8 pad50[0x50];
    Entry entry;
    s128 size;
};
extern "C" {
extern const char D_0071C5A0[], RoundCameraEntity_vtable[], RoundCameraTrigger_vtable[], D_0071C5B8[], RoundCamera_VWaitingForTouchState_vtable[], EntityCamera_vtable[];
void Entity_construct_base(RoundCameraEntity *, const char *, s32, const Settings *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void EntityStateMachineHandle_construct(void *, RoundCameraEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
s128 simd_Vector_make(f32, f32, f32, f32);
void Camera_construct_base(RoundCamera *, const Name &);
void cameras_add(RoundCamera *);
}

extern "C" void RoundCameraEntity_construct(RoundCameraEntity *self, const Settings *settings)
{
    Name name;
    Entity_construct_base(self, D_0071C5A0, 0x1C0, settings, 5);
    *(const char **)self = RoundCameraEntity_vtable;
    self->settings = *settings;
    /* matching device: retain the shared zero in f20 across calls. */
    register f32 zero asm("$f20") = 0.0f;
    f32 one = 1.0f;
    self->trigger.vtable = (const TriggerPartMethods *)RoundCameraTrigger_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = 0;
    EntityTransform_construct((Entry *)&self->transform);
    Timer_set(&self->time, zero);
    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    State *listener = (State *)::operator new(sizeof(State));
    Octaword_fromText(&name, D_0071C5B8);
    EntityState_construct_base(listener, name);
    listener->vt = RoundCamera_VWaitingForTouchState_vtable;
    Timer_set(&listener->timer, zero);
    EntityStateMachine_change(self->states, listener);
    /* matching device: use the EE pack helpers for the four-word vectors. */
    self->settings.transform.position =
        m2c_ee_vec4_bits(self->settings.x, self->settings.y, self->settings.z, one);
    self->settings.transform.scale = simd_Vector_make(50.0f, 50.0f, 50.0f, one);
    RoundCamera *model = (RoundCamera *)::operator new(sizeof(RoundCamera));
    name = self->settings.name;
    Camera_construct_base(model, name);
    model->vt = EntityCamera_vtable;
    EntityTransform_construct(&model->entry);
    model->pos = m2c_ee_ppacw(m2c_ee_ppacw_bits(one, zero), m2c_ee_ppacw_bits(zero, zero));
    model->scale = m2c_ee_vec4_bits(100.0f, 100.0f, 100.0f, one);
    self->camera = model;
    model->size = model->scale;
    cameras_add(model);
}
