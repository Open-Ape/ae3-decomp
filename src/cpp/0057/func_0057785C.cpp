#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; u128 q; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Src { u8 pad[0x20]; u128 q; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14[3];
    Src *src;
};
extern "C" const State D_007085C8;
extern const Name D_007085D0;
extern "C" u128 func_00312F18(void *, u128, u128);
extern "C" int func_00317A3C(const Name &);
extern "C" Obj *func_0030C280(void *, u128, int);
extern "C" void func_0030FFD0(void *, int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057785C(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        char buf[32];
        Body *body = actor->body;
        Src *src = p->src;
        u128 q = func_00312F18(buf, src->q, body->q);
        Obj *n = func_0030C280(actor, q, func_00317A3C(Name(D_007085D0)));
        delete p->task;
        p->task = n;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        func_0030FFD0(actor, 0);
        State copy, next;
        next = D_007085C8;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
