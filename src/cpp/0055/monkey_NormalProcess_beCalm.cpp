#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 sub[0x18];
    State state;
    Obj *task;
    u8 pad2C[4];
    bool b30;
    bool b31;
    bool flag;
};
extern "C" const State D_00704E08;
extern "C" const State D_00704E18;
extern "C" const State D_00704DF8;
extern "C" const State D_00704E20;
extern "C" const State D_00704E28;
extern "C" Obj *monkeyProcess_createCalm(Actor *, void *);
extern "C" int monkeyBody_seesDance(Actor *);
extern "C" int senses_getAlarm(int);
extern "C" int monkeyBody_canPickUpGadget(Actor *);
extern "C" int senses_getGirl(int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

/* Step of a monkey without alarm: runs the calm process until it is hurt, sees a dance, notices the player, sees a
 * dropped gadget or falls in love. */
extern "C" int monkey_NormalProcess_beCalm(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = monkeyProcess_createCalm(actor, p->sub);
        delete p->task;
        p->task = n;
        p->b31 = false;
        p->b30 = false;
    }
    int a = monkeyBody_seesDance(actor);
    if (monkeyTask_update(&p->task, arg, 0, p->flag || a)) {
        State next, copy;
        if (p->flag) {
            SET_NEXT(D_00704E08);
        } else if (a) {
            SET_COPY(D_00704E18);
        } else if (senses_getAlarm(h) == 1) {
            SET_COPY(D_00704DF8);
        } else if (monkeyBody_canPickUpGadget(actor)) {
            SET_COPY(D_00704E20);
        } else if (senses_getGirl(h)) {
            SET_COPY(D_00704E28);
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
