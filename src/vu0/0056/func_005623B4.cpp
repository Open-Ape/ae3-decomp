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
extern "C" const State D_00705730;
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" int func_00316FD0(void);
extern "C" Vec func_00317038(void);
extern "C" f32 func_004748AC(Vec, Vec);
extern "C" int func_00317194(int);
extern "C" void func_0031009C(Actor *, int);
extern "C" void func_00315538(int);
extern "C" int func_003161B8(Obj **, int, int, int);
extern "C" int func_00316174(void *, int);

extern "C" int func_005623B4(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Obj *n = func_0030C15C(actor, D_00705710, 1.0f, 0.0f);
        delete p->task;
        p->task = n;
    }
    int near;
    if (func_00316FD0()) {
        Vec pos = p->actor->model->pos;
        Vec d = __builtin_mips5900_vsub(15, func_00317038(), pos, d);
        near = __builtin_sqrtf(func_004748AC(d, d)) < 10.0f;
    } else {
        near = 0;
    }
    u8 flag = near;
    if (func_003161B8(&p->task, arg, 0, flag)) {
        if (flag) {
            func_0031009C(actor, func_00317194(actor->owner->id));
            func_00315538(actor->f34);
            State copy, next;
            next = D_00705730;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
