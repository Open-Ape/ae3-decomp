#include "common.h"

/* matching device: access through a union member may alias any other access,
   which keeps the store and load order of the original. */
template <class T> union Ordered { T v; };

struct Pair { s32 x, y; };
/* Field names in this file are inferred from their use here. */
struct Owner {
    u8 pad[0x850];
    bool solo;
};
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

static inline void set(f32 *field, f32 value) { *field = value; }

/* Creates a state whose range depends on the flag at owner+850. */
extern "C" State *func_003396B0(Owner *owner)
{
    State *self = (State *)::operator new(sizeof(State));
    self->key = D_0070F4F0;
    self->f28 = false;
    self->f29 = false;
    self->f2A = false;
    self->table = D_006B3168;
    s32 x = D_0070F500.v.x;
    s32 y = D_0070F500.v.y;
    self->owner = owner;
    self->action.x = x;
    self->action.y = y;
    self->count = 0;
    self->f74 = 0;
    set(&self->range, owner->solo ? 4.875f : 14.624999f);
    return self;
}
