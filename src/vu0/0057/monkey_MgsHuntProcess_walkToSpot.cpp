/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// monkey_MgsHuntProcess_walkToSpot: the step of an action that walks to a random spot near an object or the target. The first call picks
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
void AreaPath_construct(Path *, s32, s128, s32, s128, s32, f32) throw();
void AreaPath_destruct(Path *) throw();
}
struct Path {
    u8 data[0x14];
    Path(s32 map, s128 from, s32 radius, s128 to, s32 mode, f32 limit)
    {
        AreaPath_construct(this, map, from, radius, to, mode, limit);
    }
    ~Path() { AreaPath_destruct(this); }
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
extern char gameRandom[];
extern const State D_00707DE8, D_00707DF0;
s32 mgsStage_getAlertState();
void monkeyBody_setMood(Owner *, s32);
s128 senses_getTarget(void **);
Vec randomDirectionInSpace();
f32 Random_float(void *, f32, f32);
s128 MonkeyGround_findAtHeights(void *, Vec, s128);
Task *monkeyProcess_createWalkTo(Owner *, Path *, s128, s32);
s32 monkeyBody_getEvent(Owner *);
s32 monkeyTask_update(Task **, s32, s32, s32);
s32 monkeyProcess_update(Action *, s32);
}

extern "C" s32 monkey_MgsHuntProcess_walkToSpot(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    if (!self->task) {
        s128 position = owner->body->position;
        void **target = owner->target;
        s32 map = owner->map;
        bool alone = mgsStage_getAlertState() == 3;
        monkeyBody_setMood(owner, alone ? 1 : 2);
        Thing *thing = *self->thing;
        s128 from;
        if (thing && alone)
            from = thing->position;
        else
            from = senses_getTarget(target);
        Vec dir = randomDirectionInSpace();
        f32 length = Random_float(gameRandom, 0.0f, 50.0f);
        Vec offset = __builtin_mips5900_vmulf(15, dir, length, dir);
        Vec spot = __builtin_mips5900_vadd(15, (Vec)from, offset, offset);
        char buf[32];
        s128 goal = MonkeyGround_findAtHeights(buf, spot, position);
        Path *path = new Path(map, position, owner->radius, goal, 1, 200.0f);
        self->path = path;
        Task *task = monkeyProcess_createWalkTo(owner, path, goal, 1);
        delete self->task;
        self->task = task;
    }
    bool idle = mgsStage_getAlertState() == 0;
    self->pending = monkeyBody_getEvent(owner);
    if (monkeyTask_update(&self->task, flags, self->pending || idle, 0)) {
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
            return monkeyProcess_update(self, flags);
        }
        if (self->result == 2) {
            next = D_00707DF0;
            self->state.code = next.code;
            copy.code = next.code;
            self->state.adjust = next.adjust;
            copy.adjust = next.adjust;
            return monkeyProcess_update(self, flags);
        }
        return monkeyProcess_update(self, flags);
    }
    return 0;
}
