#include "common.h"

/* The two-word state, task and actor fields follow their use in the update. */
struct State { int first, second; };
struct Task { virtual ~Task(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x1C]; int flag; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    s32 pad;
    s32 *source;
};
extern "C" {
extern const State D_007055E8, D_007055D8;
void monkeyBody_setMood(Actor *, int);
Task *monkeyProcess_createRoute(Actor *, s32 *, int);
Task *monkeyProcess_createIdle(Actor *);
int monkeyBody_canPickUpGadget(Actor *);
int senses_getGirl(int);
int senses_isSuspicious(int);
int monkeyBody_seesFriend(Actor *);
void senses_giveUpSearch(int);
int monkeyTask_update(Task **, int, int, int);
int monkeyProcess_update(Action *, int);

/* Lets a calm monkey idle or follow its path until it gets suspicious, sees a friend, a girl or a dropped gadget; in
 * water it ignores suspicion. */
int monkey_CalmProcess_idle(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    if (!p->task) {
        monkeyBody_setMood(actor, 0);
        Task *n = *p->source ? monkeyProcess_createRoute(actor, p->source, 0) : monkeyProcess_createIdle(actor);
        delete p->task;
        p->task = n;
    }
    bool stop = monkeyBody_canPickUpGadget(actor) || senses_getGirl(h);
    int a = senses_isSuspicious(h);
    int b = monkeyBody_seesFriend(actor);
    if (a && actor->flag) {
        senses_giveUpSearch(h);
        b = a = 0;
    }
    if (monkeyTask_update(&p->task, arg, 0, stop || a || b)) {
        if ((u8)((arg >> 1) & 1) || stop)
            return 1;
        State next, copy;
        if (b) {
            next = D_007055E8;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (a) {
            copy = D_007055D8;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
}
