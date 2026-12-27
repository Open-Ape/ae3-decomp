#include "common.h"
#include "game/enemies/ShieldRobot.h"

extern const void *ShieldRobot_EncounterAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&ShieldRobot_EncounterAnimContinuation_vtable) {}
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
typedef float v4sf __attribute__((vector_size(16)));

struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 spin;
};
extern "C" v4sf entity_getNearestTargetPoint(void *, v4sf);
extern "C" void Puppet_turnTo(Body *, v4sf);

/* Cancels movement, requests the encounter animation, turns toward the nearest player point and resets the target angle. */
extern "C" int ShieldRobot_enterEncounter(ShieldRobot *p)
{
    static Handler handler;
    p->idle = 0;
    *(s32 *)&p->mover_handler = 0;
    enemy_ActionMachine_dispatch(&p->mover_steps, 1);
    State *state = (State *)(&p->state);
    state->item = ((Table *)p->table)->get(5);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    p->handler = &handler;
    enemy_ActionMachine_dispatch(&p->secondSteps, 3);
    Body *b = (Body *)p->model;
    b->spin = 6.2831855f;
    v4sf t = entity_getNearestTargetPoint(p->tracker, b->pos);
    Puppet_turnTo((Body *)p->model, __builtin_mips5900_vsub(15, t, ((Body *)p->model)->pos, t));
    *(s32 *)&p->target = 0;
    return 0;
}
