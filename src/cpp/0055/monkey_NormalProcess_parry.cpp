#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Ref {
    int v;
    ~Ref() { v = 0; }
};
struct Actor { u8 pad[0x48]; f32 a; f32 b; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x18];
    State state;
    Obj *task;
    u8 pad2C[0x64];
    Ref *ref;
};
extern "C" const State D_00704DF0;
extern "C" const State D_00704DF8;
extern "C" Obj *monkeyProcess_createParry(void *, Ref *);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a monkey that dodges a strike of the player: runs the parry process, then the monkey is mad or alarmed. */
extern "C" int monkey_NormalProcess_parry(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Obj *n = monkeyProcess_createParry(actor, p->ref);
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State next, copy;
        if (actor->a <= 0.0f || actor->b > 0.0f) {
            next = D_00704DF0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00704DF8;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        delete p->ref;
        p->ref = 0;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
