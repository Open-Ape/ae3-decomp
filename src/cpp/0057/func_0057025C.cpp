#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int handle; u8 pad24[0x20]; f32 amount; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad08[0x28];
    State state;
    Obj *task;
    int pad3C;
    bool restart;
    int id;
    u8 pad48[8];
    u128 pos;
    u8 pad60[0x10];
    f32 distance;
};

extern "C" {
extern const State D_00707CD0, D_00707D30, D_00707D20;
void func_003167A4(int);
void func_003103A8(Actor *, int);
int func_00221668(int);
void func_0057122C(Action *);
void func_003167E0(int, int);
Obj *func_00310EC4(Actor *, f32);
Obj *func_00310E68(Actor *, u128);
Obj *func_00310E0C(Actor *, u128);
int func_003161B8(Obj **, int, int, int);
void func_00316794(int);
int func_002EB150();
int func_003167B0(int);
void func_00317DFC(Actor *, u128 *);
int func_00316174(Action *, int);

int func_0057025C(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->handle;
    if (!p->task || p->restart) {
        func_003167A4(h);
        func_003103A8(actor, 2);
        if (func_00221668(p->id) && p->distance >= 30.0f)
            func_0057122C(p);
        Obj *n;
        if (actor->amount <= 0.0f) {
            func_003167E0(h, 0);
            n = func_00310EC4(actor, (p->distance - 20.0f) * 0.19999999f + 4.0f);
        } else if (p->distance >= 20.0f) {
            n = func_00310E68(actor, p->pos);
        } else {
            n = func_00310E0C(actor, p->pos);
        }
        delete p->task;
        p->task = n;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        func_00316794(h);
        State next, copy;
        if (func_002EB150() == 2 || func_002EB150() == 3) {
            next = D_00707CD0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (func_003167B0(h) == 1) {
            copy = D_00707D30;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else {
            func_00317DFC(actor, &p->pos);
            copy = D_00707D20;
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
