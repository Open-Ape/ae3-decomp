#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x20]; int h; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    void *task;
    u8 pad14[4];
    void *list;
    u8 pad1C[0x1C];
    _Bool flag;
} Action;
extern const State D_00705448;
extern const State D_00705450;
extern const State D_00705458;
void func_003103A8(Actor *, int);
Name func_0030CFF4(void *);
void *func_0030C15C(void *, Name, f32, f32);
int func_003168A0(int);
int func_003167B0(int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0055FC64(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int a, b, r;
    if (!p->task) {
        Name name; /* matching device: unused local keeps the dead 32-byte stack slot retail has */
        void *task, *old;
        func_003103A8(actor, 0);
        task = func_0030C15C(actor, func_0030CFF4(p->list), 1.0f, 0.0f);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    a = func_003168A0(h);
    b = func_003167B0(h) == 1;
    if (func_003161B8(&p->task, arg, 0, a || b || p->flag)) {
        State next, copy;
        if (a) {
            next = D_00705448;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (p->flag) {
            copy = D_00705450;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else if (b) {
            copy = D_00705458;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = func_00316174(p, arg);
    } else {
        r = 0;
    }
    return r;
}
