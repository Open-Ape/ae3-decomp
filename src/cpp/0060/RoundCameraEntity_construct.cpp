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
extern const char D_0071C5A0[], RoundCameraEntity_vtable[], D_006B6C08[], D_0071C5B8[], VWaitingForTouchState_006B6C20_vtable[], D_006B4320[];
void Entity_construct_base(RoundCameraEntity *, const char *, s32, const Settings *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00378AEC(void *, RoundCameraEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0020B498(RoundCamera *, const Name &);
void func_0020B8F0(RoundCamera *);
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
    self->trigger.vtable = D_006B6C08;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.time = zero;
    self->trigger.next = 0;
    func_00379864((Entry *)&self->transform);
    Timer_set(&self->time, zero);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    State *listener = (State *)::operator new(sizeof(State));
    Octaword_fromText(&name, D_0071C5B8);
    EntityState_construct_base(listener, name);
    listener->vt = VWaitingForTouchState_006B6C20_vtable;
    Timer_set(&listener->timer, zero);
    EntityStateMachine_change(self->states, listener);
    /* matching device: use the EE pack helpers for the four-word vectors. */
    (s128 &)self->settings.transform.position =
        m2c_ee_vec4_bits(self->settings.x, self->settings.y, self->settings.z, one);
    (s128 &)self->settings.transform.scale = func_0044BD3C(50.0f, 50.0f, 50.0f, one);
    RoundCamera *model = (RoundCamera *)::operator new(sizeof(RoundCamera));
    name = self->settings.name;
    func_0020B498(model, name);
    model->vt = D_006B4320;
    func_00379864(&model->entry);
    model->pos = m2c_ee_ppacw(m2c_ee_ppacw_bits(one, zero), m2c_ee_ppacw_bits(zero, zero));
    model->scale = m2c_ee_vec4_bits(100.0f, 100.0f, 100.0f, one);
    self->camera = model;
    model->size = model->scale;
    func_0020B8F0(model);
}
