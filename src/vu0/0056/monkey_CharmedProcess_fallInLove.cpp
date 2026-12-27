#include "common.h"
#include "name_compare.h"

/* Provisional field names and layouts. */
struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Task { virtual ~Task(); };
struct Body { u8 pad[0x40]; s128 pos; };
struct Actor {
    u8 pad[8];
    u8 *data;
    u8 padC[8];
    Body *body;
    u8 pad18[8];
    char *target;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
};
extern "C" int monkeyTask_update(Task **, int, int, int);
extern "C" int monkeyProcess_update(Action *, int);

typedef float Vec __attribute__((vector_size(16)));
extern const Name D_00706010, D_00706030, D_00706050, D_00706070;
extern const State monkey_CharmedProcess_Step_Reel;
extern "C" int senses_getGirl(char *);
extern "C" void Puppet_setDirection(Body *, Vec);
extern "C" int Puppet_detachModel(Body *, const Name *);
extern "C" int Puppet_attachModel(Body *, Name);
extern "C" void monkeyBody_showEmotionWithSound(Actor *, Name, Name);
extern "C" void *monkeyProcess_createMotion(Actor *, Name, f32, f32);

extern "C" int monkey_CharmedProcess_fallInLove(Action *self, int arg)
{
    Task **slot = &self->task;
    Actor *actor = self->actor;
    if (!self->task) {
        char *handle = actor->target;
        Body *body = actor->body;
        u8 *target = (u8 *)senses_getGirl(handle);
        if (target) {
            Vec position = *(Vec *)(target + 0x30);
            Vec direction = __builtin_mips5900_vsub(15, position, (Vec)body->pos, position);
            Puppet_setDirection(body, direction);
        }
        u8 *data = actor->data;
        Name *name = (Name *)(data + 0x2E0);
        body = actor->body;
        int empty = 0;
        /* matching device: use the packed equality helper for both halves. */
        if (emptyName(name->v[0]))
            empty = emptyName(*(s128 *)(data + 0x2F0)) != 0;
        if (!(empty & 255))
            Puppet_detachModel(body, name);
        Puppet_attachModel(body, D_00706010);
        monkeyBody_showEmotionWithSound(actor, D_00706050, D_00706030);
        Task *task = (Task *)monkeyProcess_createMotion(actor, D_00706070, 1.0f, 0.0f);
        delete self->task;
        self->task = task;
    }
    if (monkeyTask_update(slot, arg, 0, 0)) {
        State copy, next;
        next = monkey_CharmedProcess_Step_Reel;
        self->state.first = next.first;
        copy.first = next.first;
        self->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
