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
extern "C" Obj *func_0030D1FC(Actor *, void *);
extern "C" int func_00317714(Actor *);
extern "C" int func_003167B0(int);
extern "C" int func_003102F0(Actor *);
extern "C" int func_003168B8(int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

extern "C" int func_0055BBE0(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = func_0030D1FC(actor, p->sub);
        delete p->task;
        p->task = n;
        p->b31 = false;
        p->b30 = false;
    }
    int a = func_00317714(actor);
    if (func_003161B8(&p->task, arg, 0, p->flag || a)) {
        State next, copy;
        if (p->flag) {
            SET_NEXT(D_00704E08);
        } else if (a) {
            SET_COPY(D_00704E18);
        } else if (func_003167B0(h) == 1) {
            SET_COPY(D_00704DF8);
        } else if (func_003102F0(actor)) {
            SET_COPY(D_00704E20);
        } else if (func_003168B8(h)) {
            SET_COPY(D_00704E28);
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
