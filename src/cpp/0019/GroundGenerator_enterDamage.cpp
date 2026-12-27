#include "common.h"
#include "game/enemies/GroundGenerator.h"

extern const void *GroundGenerator_DamageAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&GroundGenerator_DamageAnimContinuation_vtable) {}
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
extern "C" void enemy_Flash_begin(void *, f32);
extern "C" void EnemyGenerator_cancel(void *);

/* Cancels generation, starts a half-second flash and requests the damage animation with a callback to return to Idle. */
extern "C" int GroundGenerator_enterDamage(GroundGenerator *p)
{
    static Handler handler;
    enemy_Flash_begin(&p->unknown_49C, 0.5f);
    enemy_ActionMachine_dispatch(&p->unknown_4C0, 3);
    EnemyGenerator_cancel(&p->source);
    State *state = (State *)(&p->unknown_450);
    state->item = (*(Table **)&p->first)->get(12);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)&p->unknown_484 = &handler;
    enemy_ActionMachine_dispatch(&p->ctrl, 3);
    return 0;
}
