#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
};
extern "C" const State D_00705500;
extern const Name D_007056E0;
extern "C" Vec func_00317038(void);
extern "C" void func_00276538(Body *, Vec);
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" void func_00562C54(Action *);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_005621B0(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Vec v = func_00317038();
        Vec d = __builtin_mips5900_vsub(15, v, body->pos, v);
        func_00276538(body, d);
        Obj *n = func_0030C15C(actor, D_007056E0, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
        func_00562C54(p);
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00705500;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    return 0;
}
