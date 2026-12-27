#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x1C]; int mode; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[4];
    int *target;
    bool initialized;
};
extern "C" const State D_007056C8;
extern "C" void monkeyBody_setMood(Actor *, int);
extern "C" void senses_reset(int, int);
extern "C" Obj *monkeyProcess_createRoute(Actor *, int *, int);
extern "C" void *monkeyProcess_createFlee(Actor *);
extern "C" void monkey_AlarmedProcess_giveUpSearch(Action *);
extern "C" int monkeyBody_seesFriend(Actor *);
extern "C" int senses_getAlarm(int);
extern "C" int monkeyBody_canPickUpGadget(Actor *);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

/* Lets the alarmed monkey flee, along its escape path if it has one, until the alarm is over, it sees a friend or a
 * dropped gadget. */
extern "C" int monkey_AlarmedProcess_flee(Action *p, int arg)
{
    Obj **slot = &p->task;
    Actor *actor = p->actor;
    int h = actor->h;
    /* matching device: share the return register on all exits */
    register int r asm("t7");
    if (!p->task) {
        if (!p->initialized) {
            monkeyBody_setMood(actor, 2);
            senses_reset(h, 1);
            p->initialized = true;
        }
        Obj *n;
        if (*p->target)
            n = monkeyProcess_createRoute(actor, p->target, 1);
        else
            n = (Obj *)monkeyProcess_createFlee(actor);
        delete p->task;
        p->task = n;
    }
    monkey_AlarmedProcess_giveUpSearch(p);
    int a = monkeyBody_seesFriend(actor);
    int b = !senses_getAlarm(h);
    int c = monkeyBody_canPickUpGadget(actor);
    if (monkeyTask_update(slot, arg, b, a || c)) {
        State next, copy;
        if (a) {
            senses_reset(h, 0);
            SET_NEXT(D_007056C8);
        } else if (b) {
            /* matching device: reuse the return register in the mode test */
            register int mode asm("t7") = actor->mode;
            asm("" : "+r"(mode));
            if (!mode) {
                SET_COPY(D_007056C8);
            } else {
                r = 1;
                goto done;
            }
        } else if (c) {
            r = 1;
            goto done;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
done:
    asm("" : "+r"(r));
    return r;
}
