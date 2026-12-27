#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x48]; f32 a; f32 b; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x20];
    bool reset;
    u8 pad35[0xB];
    u8 buf[4];
};
extern "C" const State D_00708838;
extern "C" const State D_00708840;
extern "C" void monkeyBody_setMood(void *, int);
extern "C" void monkeyBody_noticeHit(void *, void *);
extern "C" Obj *monkeyProcess_createStun(void *, void *);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a shoveling monkey that was hit: runs the stun process, again for a new hit; then the monkey is mad or looks
 * around. */
extern "C" int monkey_ShovelProcess_beStunned(Action *p, int arg)
{
    Obj **task = &p->task;
    Actor *actor = p->actor;
    if (!p->task || p->reset) {
        monkeyBody_setMood(actor, 2);
        u8 *buf = p->buf;
        monkeyBody_noticeHit(actor, buf);
        Obj *n = monkeyProcess_createStun(actor, buf);
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(task, arg, 0, 0)) {
        State next, copy;
        if (actor->a <= 0.0f || actor->b > 0.0f) {
            next = D_00708838;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708840;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
