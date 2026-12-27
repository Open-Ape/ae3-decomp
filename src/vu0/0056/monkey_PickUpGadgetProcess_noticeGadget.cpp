#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
};
extern "C" const State monkey_PickUpGadgetProcess_Step_GoToGadget;
extern const Name D_007056E0;
extern "C" Vec droppedGadget_getCurrentPlace(void);
extern "C" void Puppet_setDirection(Body *, Vec);
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" void monkey_PickUpGadgetProcess_showFoundGadget(Action *);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* First step: turns the monkey to the dropped gadget and plays its joy at the find, then sends it there. */
extern "C" int monkey_PickUpGadgetProcess_noticeGadget(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Vec v = droppedGadget_getCurrentPlace();
        Vec d = __builtin_mips5900_vsub(15, v, body->pos, v);
        Puppet_setDirection(body, d);
        Obj *n = monkeyProcess_createMotion(actor, D_007056E0, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
        monkey_PickUpGadgetProcess_showFoundGadget(p);
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = monkey_PickUpGadgetProcess_Step_GoToGadget;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
