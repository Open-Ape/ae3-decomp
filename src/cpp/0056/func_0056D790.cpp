#include "common.h"

/* Layout inferred from the two state words and the 40-byte mover copy. */
struct State { int first, second; };
/* matching device: keep a separate 16-byte stack slot for each state copy. */
struct Slot { State state; } __attribute__((aligned(16)));
struct Name {
    s128 v[2];
    /* matching device: the timer constructor gets a two-quadword copy of the name. */
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Mover { int w[10]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; u8 pad18[8]; int h; };
struct Data { u8 pad[0x60]; Name name; };
struct Param { u8 pad[0x40]; Data *data; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[0xC];
    Param *param;
    u8 pad20[0xC];
    Mover mover;
    u8 pad54[5];
    bool flag;
};
extern "C" const State D_00707678, D_00707638;
extern "C" Mover func_003138C4(Body *, Name, f32);
extern "C" int func_00313A88(Mover *);
extern "C" void func_00317EB4(u128);
extern "C" int func_00316174(void *, int);
extern "C" void func_003103A8(Actor *, int);
extern "C" int func_003167B0(int);
extern "C" void func_0056E2A0(Action *);

extern "C" int func_0056D790(Action *p, int arg)
{
    Mover *m = &p->mover;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!m->w[0]) {
        func_003103A8(actor, 2);
        Mover r = func_003138C4(body, p->param->data->name, 1.0f);
        *m = r;
        func_00317EB4(body->pos);
    } else if (func_00313A88(m)) {
        Slot first, copy, next;
        int h = actor->h;
        p->flag = false;
        if (func_003167B0(h) == 1) {
            /* matching device: keep each mover reset in its own branch. */
            asm("sw $0,%0" : "=m"(m->w[0]));
            first.state = D_00707678;
            __builtin_memcpy(&copy.state, &first.state, sizeof(State));
            p->state.first = copy.state.first;
            next.state.first = copy.state.first;
            p->state.second = copy.state.second;
            next.state.second = copy.state.second;
        } else {
            /* matching device: reset before preparing the two arguments for the actor call. */
            asm("sw $0,%0" : "=m"(m->w[0]) : : "a0", "a1");
            next.state = D_00707638;
            __builtin_memcpy(&copy.state, &next.state, sizeof(State));
            p->state.first = copy.state.first;
            first.state.first = copy.state.first;
            p->state.second = copy.state.second;
            first.state.second = copy.state.second;
            func_003103A8(actor, 0);
        }
        return func_00316174(p, arg);
    }
    func_0056E2A0(p);
    return 0;
}
