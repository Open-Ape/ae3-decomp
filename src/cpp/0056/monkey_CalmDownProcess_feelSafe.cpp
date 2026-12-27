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
extern "C" void *monkeyProcess_createMotion(s32, Name, f32, f32);
extern "C" s32 monkeyTask_update(Obj **, s32, u8, u8);
extern "C" u8 senses_isSuspicious(char *);
extern "C" int senses_getAlarm(char *);

/* Last step: the monkey shows that it feels safe, unless it becomes suspicious or alarmed again. */
extern "C" s32 monkey_CalmDownProcess_feelSafe(Action *p, s32 arg)
{
    Actor *actor = p->actor;
    char *h = actor->handle;
    if (!p->task) {
        Obj *next = (Obj *)monkeyProcess_createMotion((s32)actor, D_007055B0, 1.0f, 0.0f);
        delete p->task;
        p->task = next;
    }
    bool done = senses_isSuspicious(h) || senses_getAlarm(h) == 1;
    return monkeyTask_update(&p->task, arg, 0, done) ? p->result : 0;
}
