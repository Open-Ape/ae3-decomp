#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Model { u8 pad[0x40]; Vec pos; };
struct Owner { u8 pad[0x3B8]; int id; };
struct Actor {
    u8 pad[8];
    Owner *owner;
    u8 padC[8];
    Model *model;
    u8 pad18[0x1C];
    int f34;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
};
extern const Name D_00705710;
extern "C" const State monkey_PickUpGadgetProcess_Step_Catch;
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" int droppedGadget_exists(void);
extern "C" Vec droppedGadget_getCurrentPlace(void);
extern "C" f32 Vector_dot(Vec, Vec);
extern "C" int droppedGadget_pickUp(int);
extern "C" void monkeyBody_takeGadget(Actor *, int);
extern "C" void MonkeyGadget_showPickUp(int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Puts the dropped gadget into the hand of the monkey if it lies within 10 units, and then starts the catch motion. */
extern "C" int monkey_PickUpGadgetProcess_pickUp(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Obj *n = monkeyProcess_createMotion(actor, D_00705710, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
    }
    int near;
    if (droppedGadget_exists()) {
        Vec pos = p->actor->model->pos;
        Vec d = __builtin_mips5900_vsub(15, droppedGadget_getCurrentPlace(), pos, d);
        near = __builtin_sqrtf(Vector_dot(d, d)) < 10.0f;
    } else {
        near = 0;
    }
    u8 flag = near;
    if (monkeyTask_update(&p->task, arg, 0, flag)) {
        if (flag) {
            monkeyBody_takeGadget(actor, droppedGadget_pickUp(actor->owner->id));
            MonkeyGadget_showPickUp(actor->f34);
            State copy, next;
            next = monkey_PickUpGadgetProcess_Step_Catch;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
