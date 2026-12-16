#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Mover { int w[10]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Mover mover;
};
extern "C" const State D_00706A30;
extern const Name D_00706A10;
extern "C" Mover func_003138C4(Body *, Name, f32);
extern "C" int func_00313A88(Mover *);
extern "C" void func_00317EB4(u128);
extern "C" int func_00316174(void *, int);

extern "C" int func_00566460(Action *p, int arg)
{
    Mover *m = &p->mover;
    Body *body = p->actor->body;
    if (!m->w[0]) {
        Mover r = func_003138C4(body, D_00706A10, 1.0f);
        *m = r;
        func_00317EB4(body->pos);
    } else if (func_00313A88(m)) {
        m->w[0] = 0;
        State copy, next;
        /* matching device: preserve the neighboring load and store order. */
        while (0) {}
        next = D_00706A30;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
