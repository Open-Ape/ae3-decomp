#include "common.h"
#include "game/enemies/Elephant.h"

extern const void *Elephant_TrampleAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&Elephant_TrampleAnimContinuation_vtable) {}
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

/* Lets the elephant stamp on the ground to hit a target close to it. */
extern "C" int Elephant_enterTrample(Elephant *p)
{
    static Handler handler;
    Sub *s = *(Sub **)&p->body;
    s->on = 1;
    s->b = -1;
    s->a = -1;
    f32 zero = 0.0f;
    s->f154 = zero;
    s->f14C = zero;
    s->f158 = zero;
    State *state = (State *)(&p->state);
    state->item = (*(Table **)&p->table)->get(7);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)&p->handler = &handler;
    enemy_ActionMachine_dispatch(&p->steps, 3);
    return 0;
}
