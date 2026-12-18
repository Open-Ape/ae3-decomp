#include "common.h"

struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; char *handle; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad[8];
    Obj *task;
    s32 result;
};

extern const Name D_007055B0;
extern "C" void *func_0030C15C(s32, Name, f32, f32);
extern "C" s32 func_003161B8(Obj **, s32, u8, u8);
extern "C" u8 func_00316814(char *);
extern "C" int func_003167B0(char *);

extern "C" s32 func_00561410(Action *p, s32 arg)
{
    Actor *actor = p->actor;
    char *h = actor->handle;
    if (!p->task) {
        Obj *next = (Obj *)func_0030C15C((s32)actor, D_007055B0, 1.0f, 0.0f);
        delete p->task;
        p->task = next;
    }
    bool done = func_00316814(h) || func_003167B0(h) == 1;
    return func_003161B8(&p->task, arg, 0, done) ? p->result : 0;
}
