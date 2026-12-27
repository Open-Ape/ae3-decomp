#include "common.h"

/* Layouts inferred from the vtable offsets, name constructor and position copy. */
struct Name { s128 lo, hi; };
struct Handle { s16 index, id; };
struct State {
    u8 pad[0x4C];
    u32 mode;
    bool ready() const { return mode < 2; }
};
typedef int Words __attribute__((vector_size(16)));
struct Model { u8 pad[0x40]; Words position; };
struct Data { u8 pad[0x100]; char name[4]; };
struct Actor {
    u8 pad[0x10];
    Data *data;
    Model *model;
    u8 pad18[0x6C - 0x18];
    s32 mode;
    u8 pad70[0xB6 - 0x70];
    bool active;
    u8 padB7[0x160 - 0xB7];
    u8 state[4];
};

struct Self;
struct Methods {
    u8 pad[0x11C];
    s32 (*first)(Self *, void *);
    u8 pad120[4];
    s32 (*second)(Self *, void *);
};
struct Self {
    Methods *vt;
    u8 pad[4];
    Actor *actor;
    u8 padC[0x504 - 0xC];
    u8 first[0x620 - 0x504], second[4];
};

extern "C" {
s32 enemy_ActionMachine_dispatch(void *, s32);
void Octaword_fromText(Name *, const char *);
Handle *effects_playAt(Handle *, s128 *, Words);
s32 EntityHandle_isValid(void *);
State *EntityHandle_get(void *);
s32 zak_gnd_Machine_dispatch(void *, s32);
s32 strncmp(const char *, const char *, unsigned int);
extern const char D_006CF048[];
extern const char *D_006A663C;
}

/* When knockback ends, finishes vibration, optionally emits smoke, cancels the displacement and requests idle, hover,
 * impulse or approach. */
extern "C" void GroundContinuation_RecoverAfterKnockback_run(void *, void *ctx, Self *self)
{
    enemy_ActionMachine_dispatch(self->first, 2);
    if (!self->actor->active) {
        Handle handle;
        Name key;
        Octaword_fromText(&key, D_006CF048);
        effects_playAt(&handle, &key.lo, self->actor->model->position);
    }
    enemy_ActionMachine_dispatch(self->second, 1);

    if (EntityHandle_isValid(self->actor->state) && EntityHandle_get(self->actor->state)->ready()) {
        zak_gnd_Machine_dispatch(ctx, 11);
    } else if (self->actor->active) {
        zak_gnd_Machine_dispatch(ctx, 10);
    } else if (!strncmp(self->actor->data->name, D_006A663C, 3)) {
        zak_gnd_Machine_dispatch(ctx, 12);
    } else if (self->actor->mode == 2) {
        zak_gnd_Machine_dispatch(ctx, 11);
    } else {
        self->vt->first(self, ctx);
        self->vt->second(self, ctx);
        zak_gnd_Machine_dispatch(ctx, 2);
    }
}
