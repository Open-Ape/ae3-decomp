/* matching device: -mvu0-use-vf1-vf31 for the point ahead of the body. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the state selection and the range update; shared with GroundBehavior_enterAppearance. */
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
    u8 pad14[0x2C];
    Vec position;
    Vec direction;
};
struct Header {
    u8 pad[0x1DC];
    f32 reach;
    f32 range;
};
struct Actor {
    u8 pad[0x10];
    Header *header;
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
struct Handler {
    const void *vt;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x10];
    s32 mode;
    u8 pad20[0x3B0 - 0x20];
    State state;
    u8 pad3E0[0x43C - 0x3E0];
    Handler *handler;
    u8 pad440[0x44C - 0x440];
    s32 blend;
    u8 pad450[0x4B0 - 0x450];
    u8 animation[0xC];
    u8 slots[4];
};

extern "C" {
extern const void *GroundContinuation_EndMotionAfterIdleJump_vtable;
extern s8 D_00732138;
extern Handler D_00732140;
s32 enemy_event_motion_Machine_dispatch(void *, s32);
s32 enemy_idle_Machine_dispatch(void *, s32);
/* matching device: the definition uses an integer vector type for the point and the result. */
s128 GroundBehavior_findGroundWithin(Self *, const Vec *, f32);
void GroundBehavior_jumpTo(Self *, s128, s32, f32);
}

/* Aims at the ground below a point ahead of the body and starts the move towards it. */
extern "C" void GroundBehavior_prepareIdleJump(Self *self)
{
    if (!D_00732138) {
        D_00732140.vt = &GroundContinuation_EndMotionAfterIdleJump_vtable;
        D_00732138 = 1;
    }
    Actor *actor = self->actor;
    Vec ahead = actor->body->direction;
    f32 reach = actor->header->reach;
    ahead = __builtin_mips5900_vmulf(15, ahead, reach, ahead);
    Vec point = __builtin_mips5900_vadd(15, actor->body->position, ahead, actor->body->position);
    s128 target = GroundBehavior_findGroundWithin(self, &point, 100.0f);

    self->handler = &D_00732140;
    self->blend = 0;
    enemy_event_motion_Machine_dispatch(self->animation, 5);
    self->state.kind = 7;
    State *state = &self->state;
    s32 fallback = 0;
    self->state.set(18);
    if (!state->item) {
        fallback = 1;
        self->state.set(2);
    }
    GroundBehavior_jumpTo(self, target, fallback, self->actor->header->range);
    enemy_event_motion_Machine_dispatch(self->animation, 4);
    if (self->mode != 1)
        self->mode = 0;
    enemy_idle_Machine_dispatch(self->slots, 1);
}
