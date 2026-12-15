#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x48]; f32 a; f32 b; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0x20];
    bool reset;
    u8 pad35[0xB];
    u8 buf[4];
};
extern "C" const State D_00708838;
extern "C" const State D_00708840;
extern "C" void func_003103A8(void *, int);
extern "C" void func_00317DFC(void *, void *);
extern "C" Obj *func_00310F34(void *, void *);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0057A984(Action *p, int arg)
{
    Obj **task = &p->task;
    Actor *actor = p->actor;
    if (!p->task || p->reset) {
        func_003103A8(actor, 2);
        u8 *buf = p->buf;
        func_00317DFC(actor, buf);
        Obj *n = func_00310F34(actor, buf);
        delete p->task;
        p->task = n;
    }
    if (func_003161B8(task, arg, 0, 0)) {
        State next, copy;
        if (actor->a <= 0.0f || actor->b > 0.0f) {
            next = D_00708838;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708840;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
