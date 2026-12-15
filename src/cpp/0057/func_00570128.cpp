#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x28];
    State state;
    Obj *task;
    int pad3C;
    bool flag;
};
extern "C" const State D_00707CE8;
extern "C" const State D_00707D10;
extern const Name D_00707D50;
extern "C" void func_003167E0(int, int);
extern "C" void func_003103A8(void *, int);
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_00570128(Action *p, int arg)
{
    Actor *actor = p->actor;
    int r;
    if (!p->task) {
        func_003167E0(actor->h, 0);
        func_003103A8(actor, 0);
        Obj *n = func_0030C15C(actor, D_00707D50, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (p->flag) {
            next = D_00707D10;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00707CE8;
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
