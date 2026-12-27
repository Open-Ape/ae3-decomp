#include "common.h"
#include "game/enemies/ShieldRobot.h"

extern const void *ShieldRobot_ImpulseMoveContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&ShieldRobot_ImpulseMoveContinuation_vtable) {}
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
extern const void *ShieldRobot_ImpulseAnimContinuation_vtable;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&ShieldRobot_ImpulseAnimContinuation_vtable) {}
};

struct Name {
    u128 low, high;
} __attribute__((aligned(16)));
struct Point {
    u128 q;
    Point(const Point &o) : q(o.q) {}
};
struct Body {
    u8 pad[0x40];
    Point pos;
};
extern "C" s32 enemySound_playAt(void *, const Name &, const Point &, f32);

/* Starts the pistol sound and requests the shooting animation when the robot enters Impulse. */
extern "C" int ShieldRobot_enterImpulse(ShieldRobot *p)
{
    static Handler handler;
    static Handler2 handler2;
    extern const Name D_006D3470;
    Name n;
    Point pt = (*(Body **)&p->model)->pos;
    n = D_006D3470;

    enemySound_playAt(&p->unknown_CD4, n, pt, 1.0f);
    State *state = (State *)(&p->state);
    state->item = (*(Table **)&p->table)->get(7);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)&p->handler = &handler2;
    enemy_ActionMachine_dispatch(&p->secondSteps, 3);
    return 0;
}
