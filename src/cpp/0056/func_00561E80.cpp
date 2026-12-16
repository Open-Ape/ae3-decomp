#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; u8 pad24[0x1C]; int mode; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[4];
    int *target;
    bool initialized;
};
extern "C" const State D_007056C8;
extern "C" void func_003103A8(Actor *, int);
extern "C" void func_003167E0(int, int);
extern "C" Obj *func_00316C64(Actor *, int *, int);
extern "C" void *func_003162E4(Actor *);
extern "C" void func_00562AC4(Action *);
extern "C" int func_0031773C(Actor *);
extern "C" int func_003167B0(int);
extern "C" int func_003102F0(Actor *);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

#define SET_NEXT(D) \
    next = D; p->state.first = next.first; copy.first = next.first; \
    p->state.second = next.second; copy.second = next.second
#define SET_COPY(D) \
    copy = D; p->state.first = copy.first; next.first = copy.first; \
    p->state.second = copy.second; next.second = copy.second

extern "C" int func_00561E80(Action *p, int arg)
{
    Obj **slot = &p->task;
    Actor *actor = p->actor;
    int h = actor->h;
    /* matching device: share the return register on all exits */
    register int r asm("t7");
    if (!p->task) {
        if (!p->initialized) {
            func_003103A8(actor, 2);
            func_003167E0(h, 1);
            p->initialized = true;
        }
        Obj *n;
        if (*p->target)
            n = func_00316C64(actor, p->target, 1);
        else
            n = (Obj *)func_003162E4(actor);
        delete p->task;
        p->task = n;
    }
    func_00562AC4(p);
    int a = func_0031773C(actor);
    int b = !func_003167B0(h);
    int c = func_003102F0(actor);
    if (func_003161B8(slot, arg, b, a || c)) {
        State next, copy;
        if (a) {
            func_003167E0(h, 0);
            SET_NEXT(D_007056C8);
        } else if (b) {
            /* matching device: reuse the return register in the mode test */
            register int mode asm("t7") = actor->mode;
            asm("" : "+r"(mode));
            if (!mode) {
                SET_COPY(D_007056C8);
            } else {
                r = 1;
                goto done;
            }
        } else if (c) {
            r = 1;
            goto done;
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
done:
    asm("" : "+r"(r));
    return r;
}
