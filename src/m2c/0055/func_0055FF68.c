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
    void *unk18, *list;
    u8 pad20[0x18];
    _Bool flag;
} Action;
extern const State D_00705448;
extern const State D_00705450;
extern const State D_00705470;
u8 func_00316814(int);
void func_00316820(int);
int func_00316808(int);
void func_003167E0(int, int);
void *func_0030CFF4(Name *, void *);
void *func_0030C15C(void *, Name *, f32, f32);
u8 func_003168A0(int);
int func_003167B0(int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_0055FF68(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int a, r;
    if (!p->task) {
        Name name; /* matching device: unused local keeps the dead 32-byte stack slot retail has */
        void *task, *old;
        Name chosen;
        func_0030CFF4(&chosen, p->list);
        task = func_0030C15C(actor, &chosen, 1.0f, 0.0f);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_00316814(h)) {
        func_00316820(h);
        if (func_00316808(h) >= 3)
            func_003167E0(h, 0);
    }
    a = func_003168A0(h);
    if (func_003161B8(&p->task, arg, 0, a || p->flag)) {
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
        } else if (!func_003167B0(h)) {
            copy = D_00705470;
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
