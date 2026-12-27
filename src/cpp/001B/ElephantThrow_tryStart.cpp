#include "common.h"

extern const void *Elephant_ThrowAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&Elephant_ThrowAnimContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
struct Sub {
    u8 pad[0x148];
    s32 a;
    f32 f14C;
    s32 b;
    f32 f154;
    f32 f158;
    u8 pad15C[0x170 - 0x15C];
    s32 on;
};
struct Ctx {
    void *p0;
    u8 *self;
    bool done;
};

/* Starts the throw animation and enables trunk tracking when the player interface is available. */
extern "C" int ElephantThrow_tryStart(Ctx *c)
{
    static Handler handler;
    u8 *p = c->self;
    Sub *s = *(Sub **)(p + 0x38);
    s->on = 1;
    s->b = -1;
    s->a = -1;
    f32 zero = 0.0f;
    s->f154 = zero;
    s->f14C = zero;
    s->f158 = zero;
    State *state = (State *)(p + 0x500);
    state->item = (*(Table **)(p + 0x80))->get(8);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)(p + 0x534) = &handler;
    enemy_ActionMachine_dispatch(p + 0x540, 3);
    if (*(s32 *)(c->self + 0x688) != 0)
        c->done = 1;
    return 1;
}
