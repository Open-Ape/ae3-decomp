#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x44]; f32 a; f32 pad48; f32 b; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14;
    int a18;
    int a1C;
    bool flag;
};
extern "C" const State D_00707358;
extern "C" Obj *monkeyProcess_createNormal(void *, int, int, int, int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* The outlaw behaves like a normal monkey until it is hit while it still has stamina or is mad; then it drops its gun. */
extern "C" int monkey_OutlawProcess_actNormally(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        Obj *n = monkeyProcess_createNormal(actor, p->a18, p->a1C, 0, 0);
        delete p->task;
        p->task = n;
        p->a18 = 0;
    }
    bool *f = &p->flag;
    *f = *f && (actor->a > 0.0f || actor->b > 0.0f);
    if (monkeyTask_update(&p->task, arg, 0, p->flag)) {
        if (p->flag) {
            State copy, next;
            next = D_00707358;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
