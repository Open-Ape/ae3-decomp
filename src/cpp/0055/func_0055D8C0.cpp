#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[8];
    State state;
    u8 pad18[0x68];
    f32 timer;
};
extern "C" const State D_00704EF0;
extern const Name D_00704ED0;
extern "C" f32 D_00635488;
extern "C" int func_00276B68(Body *, Name, int, int, f32);
extern "C" void func_002767F4(Body *);
extern "C" f32 func_002773D4(Body *, int, int);
extern "C" void func_00317EB4(u128);
extern "C" void func_003103A8(void *, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0055D8C0(Action *p, int arg)
{
    f32 zero = 0.0f;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (p->timer < zero) {
        if (func_00276B68(body, D_00704ED0, 0, 0, zero))
            func_002767F4(body);
        func_002773D4(body, 0, 0);
        func_00317EB4(body->pos);
        func_003103A8(actor, 2);
        p->timer = zero;
    }
    p->timer += D_00635488;
    if (p->timer < 2.0f)
        return 0;
    State copy, next;
    next = D_00704EF0;
    p->state.first = next.first;
    copy.first = next.first;
    p->state.second = next.second;
    copy.second = next.second;
    return func_00316174(p, arg);
}
