#include "common.h"

/* Layouts inferred from the state selection; shared with GroundBehavior_prepareIdleJump. */
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
};
struct Actor {
    u8 pad[0x14];
    Body *body;
    Table *table;
};
struct State {
    void *vt;
    Actor *actor;
    u8 data[0x20];
    s32 kind;
    void *item;
    void set(s32 i)
    {
        void **out = &item;
        Actor *owner = actor;
        Table *table = owner->table;
        owner->body->state = data;
        *out = table->get(i);
    }
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0xB8 - 0xC];
    bool moving;
    u8 padB9[0x3B0 - 0xB9];
    State state;
    u8 pad3E0[0x4B0 - 0x3E0];
    u8 animation[0x24];
    s32 steps[3];
};

extern "C" {
s32 zak_gnd_Machine_dispatch(void *, s32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 enemy_event_motion_Machine_dispatch(void *, s32);
}

/* Stops the motion and starts animation 23, or falls through to step 16 when the actor has none. */
extern "C" void GroundContinuation_FinishWander_run(void *, void *machine, Self *self)
{
    if (!self->actor->table->get(23)) {
        zak_gnd_Machine_dispatch(machine, 16);
        return;
    }
    self->moving = false;
    enemy_ActionMachine_dispatch(self->steps, 1);
    u8 *animation = self->animation;
    enemy_event_motion_Machine_dispatch(animation, 5);
    self->state.kind = 16;
    self->state.set(23);
    enemy_event_motion_Machine_dispatch(animation, 4);
}
