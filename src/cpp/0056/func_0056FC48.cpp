#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 sub[0x28];
    State state;
    Obj *task;
    u8 pad3C[4];
    bool flag;
};
extern "C" const State D_00707D10;
extern "C" const State D_00707D18;
extern "C" const State D_00707CE8;
extern "C" Obj *func_0030D124(Actor *, bool);
extern "C" void func_002C38D8(int);
extern "C" int func_003167B0(int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

extern "C" int func_0056FC48(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = func_0030D124(actor, false);
        delete p->task;
        p->task = n;
        func_002C38D8(0);
    }
    bool b = func_003167B0(h) == 1;
    if (func_003161B8(&p->task, arg, 0, p->flag || b)) {
        State next, copy;
        if (p->flag) {
            SET_NEXT(D_00707D10);
        } else if (b) {
            SET_COPY(D_00707D18);
        } else {
            SET_NEXT(D_00707CE8);
            func_002C38D8(1);
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
