#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(*this)); }
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x100]; f32 t; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x70];
    bool done;
};
extern "C" const State D_00707350;
extern const Name D_007073F0;
extern const Name D_00707410;
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" s32 func_00276780(Body *, Name);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0056C4EC(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Obj *n = func_0030C15C(actor, D_007073F0, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
        p->done = false;
    } else if (!p->done && body->t > 0.33f) {
        func_00276780(actor->body, D_00707410);
        p->done = true;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00707350;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
