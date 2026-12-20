#include "common.h"

/* The two-word state, task and actor fields follow their use in the update. */
struct State { int first, second; };
struct Task { virtual ~Task(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x1C]; int flag; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    s32 pad;
    s32 *source;
};
extern "C" {
extern const State D_007055E8, D_007055D8;
void func_003103A8(Actor *, int);
Task *func_00316C64(Actor *, s32 *, int);
Task *func_003162A0(Actor *);
int func_003102F0(Actor *);
int func_003168B8(int);
int func_00316814(int);
int func_0031773C(Actor *);
void func_00316820(int);
int func_003161B8(Task **, int, int, int);
int func_00316174(Action *, int);

int func_0056164C(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    if (!p->task) {
        func_003103A8(actor, 0);
        Task *n = *p->source ? func_00316C64(actor, p->source, 0) : func_003162A0(actor);
        delete p->task;
        p->task = n;
    }
    bool stop = func_003102F0(actor) || func_003168B8(h);
    int a = func_00316814(h);
    int b = func_0031773C(actor);
    if (a && actor->flag) {
        func_00316820(h);
        b = a = 0;
    }
    if (func_003161B8(&p->task, arg, 0, stop || a || b)) {
        if ((u8)((arg >> 1) & 1) || stop)
            return 1;
        State next, copy;
        if (b) {
            next = D_007055E8;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (a) {
            copy = D_007055D8;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
}
