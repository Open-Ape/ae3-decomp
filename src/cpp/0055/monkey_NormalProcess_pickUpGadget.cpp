#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x18];
    State state;
    Obj *task;
    u8 pad2C[5];
    bool b31;
    bool flag;
};
extern "C" const State D_00704DF8;
extern "C" const State D_00704E00;
extern "C" const State D_00704E08;
extern "C" Obj *monkeyProcess_createPickUpGadget(void *, bool);
extern "C" int senses_getAlarm(int);
extern "C" bool monkeyBody_canPickUpGadget(void *);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a monkey that has seen a gadget lying around: lets it fetch the gadget, and then be alarmed or calm again. */
extern "C" int monkey_NormalProcess_pickUpGadget(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        Obj *n = monkeyProcess_createPickUpGadget(actor, p->b31);
        delete p->task;
        p->task = n;
        p->b31 = true;
    }
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00704E08;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (senses_getAlarm(actor->h) == 1) {
            copy = D_00704DF8;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else {
            copy = D_00704E00;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        p->b31 = monkeyBody_canPickUpGadget(actor);
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
