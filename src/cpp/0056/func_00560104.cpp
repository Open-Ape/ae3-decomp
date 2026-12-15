#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x24];
    bool flag;
};
extern "C" const State D_00705440;
extern "C" const State D_00705448;
extern "C" const State D_00705458;
extern "C" Obj *func_0030D19C(void *);
extern "C" int func_003168A0(int);
extern "C" int func_003167B0(int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_00560104(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int r;
    if (!p->task) {
        Obj *n = func_0030D19C(actor);
        delete p->task;
        p->task = n;
    }
    int a = func_003168A0(h);
    bool b = func_003167B0(h) == 1;
    if (func_003161B8(&p->task, arg, 0, a || b || p->flag)) {
        State next, copy;
        if (a) {
            next = D_00705448;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (b) {
            copy = D_00705458;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else {
            copy = D_00705440;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
