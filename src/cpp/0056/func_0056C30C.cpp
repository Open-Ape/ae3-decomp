#include "common.h"

/* Provisional field names and layouts. */
struct State { int first, second; };
struct Name {
    s128 v[2];
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Task { virtual ~Task(); };
struct Body { u8 pad[0x40]; s128 pos; };
struct Actor {
    u8 pad[0x14];
    Body *body;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    u8 pad14[0x6C];
    int count;
};
extern "C" int func_003161B8(Task **, int, int, int);
extern "C" int func_00316174(Action *, int);
extern const Name D_00707360, D_00707380, D_007073A0, D_007073C0;
extern const State D_00707350, D_007073E0;
extern "C" int func_0027679C(Body *, Name);
extern "C" int func_0036252C(const Name &, s128, int, int, u8, int, u8, f32);
extern "C" void *func_0030C15C(Actor *, Name, f32, f32);
extern "C" void func_0056C6D8(Action *, int);

extern "C" int func_0056C30C(Action *self, int arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        func_0027679C(body, D_00707360);
        {
            s128 pos = body->pos;
            Name sound(D_00707380);
            func_0036252C(sound, pos, 64, 64, 0, 0, 0, 1.0f);
        }
        {
            s128 pos = body->pos;
            Name sound(D_007073A0);
            func_0036252C(sound, pos, 64, 64, 0, 0, 0, 1.0f);
        }
        Task *task = (Task *)func_0030C15C(actor, D_007073C0, 1.0f, 0.0f);
        delete self->task;
        self->task = task;
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        State next, copy;
        if (--self->count) {
            next = D_007073E0;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
            return func_00316174(self, arg);
        } else {
            func_0056C6D8(self, 0);
            copy = D_00707350;
            self->state.first = copy.first;
            next.first = copy.first;
            self->state.second = copy.second;
            next.second = copy.second;
        }
        return func_00316174(self, arg);
    }
    return 0;
}
