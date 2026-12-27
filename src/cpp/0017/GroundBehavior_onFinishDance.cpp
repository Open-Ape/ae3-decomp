#include "common.h"

extern const void *GroundContinuation_ResumeAfterDance_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&GroundContinuation_ResumeAfterDance_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct Link {
    u8 pad[0x10];
    void *target;
};
struct Res {
    u8 pad[0x14];
    Link *link;
    Table *table;
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

struct Self {
    u8 pad[8];
    Res *res;
    u8 padC[0x20 - 0xC];
    State state;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

/* When the dance finishes, cancels spinning and requests the closing animation with a completion callback. */
extern "C" int GroundBehavior_onFinishDance(Self *self)
{
    static Handler handler;
    u8 *p = (u8 *)self;
    enemy_ActionMachine_dispatch(p + 0x4EC, 1);
    Link *link = self->res->link;
    link->target = p + 0x28;
    *(Link **)(p + 0x24) = link;
    State *state = &self->state;
    state->item = self->res->table->get(26);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)(p + 0x42C) = &handler;
    enemy_ActionMachine_dispatch(p + 0x4C8, 3);
    return 0;
}
