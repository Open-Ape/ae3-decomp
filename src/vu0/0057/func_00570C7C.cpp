/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_00570C7C: the step of an action that walks to a random spot near an object or the target. The first call picks
// the spot, plans a path to it and starts the walk; when the walk ends the path is released and the next state is set.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct State {
    s32 code, adjust;
};
struct Task {
    virtual ~Task();
};
struct Body {
    u8 pad[0x40];
    s128 position;
};
struct Thing {
    u8 pad[0x20];
    s128 position;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[8];
    void **target;
    u8 pad24[8];
    s32 radius, map;
};

struct Path;
extern "C" {
void func_002207D4(Path *, s32, s128, s32, s128, s32, f32) throw();
void func_00220A78(Path *) throw();
}
struct Path {
    u8 data[0x14];
    Path(s32 map, s128 from, s32 radius, s128 to, s32 mode, f32 limit)
    {
        func_002207D4(this, map, from, radius, to, mode, limit);
    }
    ~Path() { func_00220A78(this); }
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    Task *task;
    s32 result;
    Thing **thing;
    Path *path;
    s32 pending;
};

extern "C" {
extern char D_00698E48[];
extern const State D_00707DE8, D_00707DF0;
s32 func_002EB150();
void func_003103A8(Owner *, s32);
s128 func_003167D4(void **);
Vec func_00359D08();
f32 func_0036F548(void *, f32, f32);
s128 func_00312F18(void *, Vec, s128);
Task *func_0031759C(Owner *, Path *, s128, s32);
s32 func_0030FF80(Owner *);
s32 func_003161B8(Task **, s32, s32, s32);
s32 func_00316174(Action *, s32);
}

extern "C" s32 func_00570C7C(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    if (!self->task) {
        s128 position = owner->body->position;
        void **target = owner->target;
        s32 map = owner->map;
        bool alone = func_002EB150() == 3;
        func_003103A8(owner, alone ? 1 : 2);
        Thing *thing = *self->thing;
        s128 from;
        if (thing && alone)
            from = thing->position;
        else
            from = func_003167D4(target);
        Vec dir = func_00359D08();
        f32 length = func_0036F548(D_00698E48, 0.0f, 50.0f);
        Vec offset = __builtin_mips5900_vmulf(15, dir, length, dir);
        Vec spot = __builtin_mips5900_vadd(15, (Vec)from, offset, offset);
        char buf[32];
        s128 goal = func_00312F18(buf, spot, position);
        Path *path = new Path(map, position, owner->radius, goal, 1, 200.0f);
        self->path = path;
        Task *task = func_0031759C(owner, path, goal, 1);
        delete self->task;
        self->task = task;
    }
    bool idle = func_002EB150() == 0;
    self->pending = func_0030FF80(owner);
    if (func_003161B8(&self->task, flags, self->pending || idle, 0)) {
        delete self->path;
        self->path = 0;
        if (idle)
            return 2;
        State copy, next;
        if (self->pending) {
            copy = D_00707DE8;
            self->state.code = copy.code;
            next.code = copy.code;
            self->state.adjust = copy.adjust;
            next.adjust = copy.adjust;
            return func_00316174(self, flags);
        }
        if (self->result == 2) {
            next = D_00707DF0;
            self->state.code = next.code;
            copy.code = next.code;
            self->state.adjust = next.adjust;
            copy.adjust = next.adjust;
            return func_00316174(self, flags);
        }
        return func_00316174(self, flags);
    }
    return 0;
}
