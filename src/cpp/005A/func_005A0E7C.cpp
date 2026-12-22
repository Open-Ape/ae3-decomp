#include "common.h"

/* matching device: access through a union member may alias any other access,
   which keeps the store and load order of the original. */
template <class T> union Ordered { T v; };

struct Pair { s32 x, y; };
/* Field names in this file are inferred from their use here. */
struct Owner {
    u8 pad0[0x48C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 pose;
    u8 pad844[0xC];
    bool solo;
};
struct Self {
    u8 pad0[0x20];
    Owner *owner;
};
/* Same object as the one made by func_003396B0. */
struct State {
    void *table;
    u128 key;
    Owner *owner;
    s32 count;
    bool f28, f29, f2A;
    Pair action;
    u8 pad34[0x38];
    f32 range;
    s32 f70;
    s32 f74;
};
extern const Ordered<Pair> D_0070F500;
extern const u128 D_0070F4F0;
extern u8 D_006B3168[];
extern "C" void func_00344798(Owner *);
extern "C" void func_00345570(Owner *, f32);

static inline void set(f32 *field, f32 value) { *field = value; }

/* Resets the owner's pose, then creates a state whose range depends on the flag at owner+850. */
extern "C" State *func_005A0E7C(Self *self)
{
    Owner *owner = self->owner;
    owner->flags = 0x40;
    owner->pose = 0x13;
    func_00344798(owner);
    func_00345570(owner, 0.0f);
    State *state = (State *)::operator new(sizeof(State));
    state->key = D_0070F4F0;
    state->f28 = false;
    state->f29 = false;
    state->f2A = false;
    state->table = D_006B3168;
    s32 x = D_0070F500.v.x;
    s32 y = D_0070F500.v.y;
    state->owner = owner;
    state->action.x = x;
    state->action.y = y;
    state->count = 0;
    state->f74 = 0;
    set(&state->range, owner->solo ? 4.875f : 14.624999f);
    return state;
}
