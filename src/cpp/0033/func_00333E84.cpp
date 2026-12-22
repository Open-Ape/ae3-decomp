#include "common.h"

/* matching device: access through a union member may alias any other access,
   which keeps the store and load order of the original. */
template <class T> union Ordered { T v; };

struct Pair { s32 x, y; };
/* Field names in this file are inferred from their use here. */
struct State {
    void *table;
    Ordered<u128> key;
    Ordered<void *> owner;
    s32 count;
    bool f28, f29, f2A;
    Pair action;
    s32 ticks;
    Ordered<u128> f40;
};
extern const Ordered<Pair> D_0070E130;
extern const u128 D_0070E120;
extern Ordered<f32> D_00635484;
extern u8 D_006B2AC8[];

/* Creates a state that lasts for the given time, converted to ticks. */
extern "C" State *func_00333E84(void *owner, f32 seconds)
{
    State *self = (State *)::operator new(sizeof(State));
    self->f28 = false;
    self->f29 = false;
    self->f2A = false;
    self->ticks = (s32)(seconds * D_00635484.v);
    self->key.v = D_0070E120;
    self->table = D_006B2AC8;
    self->f40.v = 0;
    self->owner.v = owner;
    s32 x = D_0070E130.v.x;
    s32 y = D_0070E130.v.y;
    self->action.x = x;
    self->action.y = y;
    self->count = 0;
    return self;
}
