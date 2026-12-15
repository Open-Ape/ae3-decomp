#include "common.h"

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Body { u8 pad[0x40]; u128 pos; u8 pad50[0xB0]; f32 f100; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[4];
    State state;
    u8 pad14[8];
    int handle;
    bool done;
};
extern "C" const State D_00706B90;
extern const Name D_00706BA0;
extern const Name D_00706BC0;
extern const Name D_00706BE0;
extern "C" f32 D_00635488;
extern "C" void func_003622A8(int, int);
extern "C" int func_00276B68(Body *, Name, int, int, f32);
extern "C" void func_002767F4(Body *);
extern "C" f32 func_002773D4(Body *, int, int);
extern "C" int func_0037052C(int);
extern "C" int func_0036252C(const Name &, u128, int, int, int, int, int, f32);
extern "C" void func_0031040C(Actor *, Name);
extern "C" int func_00316174(void *, int);

extern "C" int func_00566DA4(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (p->done) {
        func_003622A8(p->handle, 1);
        State copy, next;
        next = D_00706B90;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    if (func_00276B68(body, D_00706BA0, 0, 0, 0.0f))
        func_002767F4(body);
    func_002773D4(body, 0, 0);
    if (!(u8)func_0037052C(p->handle)) {
        u128 pos = body->pos;
        p->handle = func_0036252C(Name(D_00706BC0), pos, 64, 64, 0, 0, 0, 1.0f);
    }
    if (body->f100 < D_00635488)
        func_0031040C(actor, D_00706BE0);
    return 0;
}
