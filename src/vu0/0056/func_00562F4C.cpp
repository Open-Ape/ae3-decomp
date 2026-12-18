#include "common.h"
#include "mmi.h"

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
extern "C" int func_003161B8(Task **, int, int, int);
extern "C" int func_00316174(Action *, int);

typedef float Vec __attribute__((vector_size(16)));
extern const Name D_00706010, D_00706030, D_00706050, D_00706070;
extern const State D_00706090;
extern "C" int func_003168B8(char *);
extern "C" void func_00276538(Body *, Vec);
extern "C" int func_0027679C(Body *, const Name *);
extern "C" int func_00276780(Body *, Name);
extern "C" void func_003104CC(Actor *, Name, Name);
extern "C" void *func_0030C15C(Actor *, Name, f32, f32);

extern "C" int func_00562F4C(Action *self, int arg)
{
    Task **slot = &self->task;
    Actor *actor = self->actor;
    if (!self->task) {
        char *handle = actor->target;
        Body *body = actor->body;
        u8 *target = (u8 *)func_003168B8(handle);
        if (target) {
            Vec position = *(Vec *)(target + 0x30);
            Vec direction = __builtin_mips5900_vsub(15, position, (Vec)body->pos, position);
            func_00276538(body, direction);
        }
        u8 *data = actor->data;
        Name *name = (Name *)(data + 0x2E0);
        body = actor->body;
        int empty = 0;
        /* matching device: use the packed equality helper for both halves. */
        if (EQ128_ZERO(name->v[0]))
            empty = EQ128_ZERO(*(s128 *)(data + 0x2F0)) != 0;
        if (!(empty & 255))
            func_0027679C(body, name);
        func_00276780(body, D_00706010);
        func_003104CC(actor, D_00706050, D_00706030);
        Task *task = (Task *)func_0030C15C(actor, D_00706070, 1.0f, 0.0f);
        delete self->task;
        self->task = task;
    }
    if (func_003161B8(slot, arg, 0, 0)) {
        State copy, next;
        next = D_00706090;
        self->state.first = next.first;
        copy.first = next.first;
        self->state.second = next.second;
        copy.second = next.second;
        return func_00316174(self, arg);
    }
    return 0;
}
