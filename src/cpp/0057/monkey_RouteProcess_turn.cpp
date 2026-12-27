#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Owner {
    u8 pad[0x30];
    u128 pos;
    u8 pad2[0x18];
    u32 flags;
};
struct Action {
    void *vt;
    char *actor;
    State state;
    Obj *task;
    int pad14;
    u8 flag;
    u8 pad19[7];
    Owner *owner;
};
extern "C" const State D_00708300;
extern "C" Obj *monkeyProcess_createTurn(void *, u128, int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a route after the arrival: turns the monkey to the direction of the point, unless the point forbids it, and
 * goes on with its action. */
extern "C" int monkey_RouteProcess_turn(Action *p, int arg)
{
    /* matching device: retain both local state copies for the stack layout. */
    State next, copy;
    Obj **task = &p->task;
    char *actor = p->actor;
    if (!*task) {
        Owner *o = p->owner;
        if (o->flags & 8) {
            copy = D_00708300;
            /* matching device: keep the first word of the local state copy on the stack. */
            *(volatile int *)&next.first = copy.first;
            next.second = copy.second;
            p->state.second = copy.second;
            /* matching device: keep the stores to state in this order. */
            while (0) {}
            p->state.first = copy.first;
            return monkeyProcess_update(p, arg);
        }
        Obj *n = monkeyProcess_createTurn(actor, o->pos, p->flag);
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(task, arg, 0, 0)) {
        next = D_00708300;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
