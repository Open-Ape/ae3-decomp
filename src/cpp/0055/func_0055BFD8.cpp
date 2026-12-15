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
extern "C" Obj *func_0030D2B4(void *, bool);
extern "C" int func_003167B0(int);
extern "C" bool func_003102F0(void *);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0055BFD8(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        Obj *n = func_0030D2B4(actor, p->b31);
        delete p->task;
        p->task = n;
        p->b31 = true;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00704E08;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (func_003167B0(actor->h) == 1) {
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
        p->b31 = func_003102F0(actor);
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
