#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
};
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0xC];
    u128 q;
    u8 pad30[0x60];
    bool started;
};
extern "C" const State D_00708900;
extern const Name D_007088E0;
extern "C" int func_00317A3C(const Name &);
extern "C" Obj *func_0030C280(void *, u128, int);
extern "C" void func_00310650(void *);
extern "C" void func_00310614(void *);
extern "C" void func_003167E0(int, int);
extern "C" void func_003103A8(void *, int);
extern "C" void func_0030FFD0(void *, int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057B608(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->started) {
        Obj *n = func_0030C280(actor, p->q, func_00317A3C(Name(D_007088E0)));
        delete p->task;
        p->task = n;
        func_00310650(actor);
        func_00310614(actor);
        func_003167E0(actor->h, 1);
        func_003103A8(actor, 2);
        p->started = true;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        func_0030FFD0(actor, 0);
        State copy, next;
        next = D_00708900;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
