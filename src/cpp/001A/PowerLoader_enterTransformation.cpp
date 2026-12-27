#include "common.h"
#include "game/enemies/PowerLoader.h"

extern const void *PowerLoader_TransformationAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&PowerLoader_TransformationAnimContinuation_vtable) {}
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

/* Requests transformation motion 16 and cancels movement when the loader enters Transformation. */
extern "C" int PowerLoader_enterTransformation(PowerLoader *self)
{
    static Handler handler;
    State *state = (State *)&self->state;
    state->item = ((Table *)self->table)->get(16);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &handler;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    enemy_ActionMachine_dispatch((u8 *)&self->mover_steps, 1);
    return 0;
}
