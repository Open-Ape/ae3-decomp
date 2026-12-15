#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x24]; f32 a; f32 b; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad8[0x18];
    State state;
    Obj *task;
    u8 pad2C[6];
    bool flag;
    u8 pad33[0xD];
    u8 buf[4];
};
extern "C" const State D_00704DF0;
extern "C" const State D_00704DF8;
extern "C" const State D_00704E00;
extern "C" void func_00317DFC(void *, void *);
extern "C" Obj *func_00310F34(void *, void *);
extern "C" int func_003167B0(int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_0055C4B8(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        u8 *buf = p->buf;
        func_00317DFC(actor, buf);
        Obj *n = func_00310F34(actor, buf);
        delete p->task;
        p->task = n;
        p->flag = false;
    }
    if (func_003161B8(&p->task, arg, 0, p->flag)) {
        State next, copy;
        if (actor->a <= 0.0f || actor->b > 0.0f) {
            next = D_00704DF0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (!p->flag) {
            if (func_003167B0(actor->h) == 1) {
                copy = D_00704DF8;
                p->state.first = copy.first;
                next.first = copy.first;
                p->state.second = copy.second;
                next.second = copy.second;
            } else {
                copy = D_00704E00;
                p->state.first = copy.first;
                next.first = copy.first;
                p->state.second = copy.second;
                next.second = copy.second;
            }
        }
        return func_00316174(p, arg);
    }
    return 0;
}
