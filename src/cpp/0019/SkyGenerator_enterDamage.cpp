#include "common.h"
#include "game/enemies/SkyGenerator.h"

extern const void *SkyGenerator_DamageAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&SkyGenerator_DamageAnimContinuation_vtable) {}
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

extern "C" void EnemyGenerator_cancel(void *);
extern "C" int enemy_ActionMachine_dispatch(void *, int);

/* Cancels generation and requests the damage animation with a callback to return to Idle. */
extern "C" int SkyGenerator_enterDamage(SkyGenerator *self)
{
    static Handler handler;
    EnemyGenerator_cancel((u8 *)&self->sub);
    State *state = (State *)&self->state;
    state->item = ((Table *)self->table)->get(14);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    self->handler = &handler;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    return 0;
}
