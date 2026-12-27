#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x28]; f32 value; u8 pad50; bool flag; };
struct Action {
    void *vt;
    Actor *actor;
    int current;
    int initial;
    bool initialized;
    u8 pad11[3];
    u8 sub[0xC];
    State state;
    Obj *task;
    u8 pad2C[4];
    bool b30;
    bool b31;
    bool flag;
    u8 pad33[0x5D];
    s32 mode;
};
extern "C" const State D_00704E08;
extern "C" const State D_00704E18;
extern "C" const State D_00704DF8;
extern "C" const State D_00704E20;
extern "C" const State D_00704E30;
extern "C" const State D_00704E00;
extern "C" const State D_00704DF0;
extern "C" s128 *monkeyProcess_createAlarmed(Actor *, void *, bool);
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

/* Step of an alarmed monkey: runs the alarmed process, mostly a flight, until it parries, is hurt, sees a dance or a
 * dropped gadget, or calms down. */
extern "C" int monkey_NormalProcess_beAlarmed(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = (Obj *)monkeyProcess_createAlarmed(actor, p->sub, p->b30);
        delete p->task;
        p->task = n;
        p->b30 = true;
        if (!p->initialized) {
            p->current = p->initial;
            p->initialized = true;
        }
    }
    int a = monkeyBody_seesDance(actor);
    if (monkeyTask_update(&p->task, arg, 0, p->flag || p->mode || a)) {
        State next, copy;
        if (p->mode) {
            SET_NEXT(D_00704E30);
        } else if (p->flag) {
            SET_COPY(D_00704E08);
        } else if (a) {
            SET_COPY(D_00704E18);
        } else if (monkeyBody_canPickUpGadget(actor)) {
            SET_COPY(D_00704E20);
        } else {
            SET_COPY(D_00704E00);
        }
        p->b30 = senses_getAlarm(h) == 1;
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
