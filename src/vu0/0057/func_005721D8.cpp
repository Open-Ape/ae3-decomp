/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
// func_005721D8: the step of the parry action. The first call starts the task that fits the parry's kind (a leap over
// the attacker, a somersault, a slip, a stumble, a thrown missile, a spin or a jump); once the task has finished the
// actor returns to its action, or the step reports 2 when nothing follows.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

union Half { char text[16]; s128 q; };
/* What the parry answers; the numbers are the game's. */
enum Kind {
    KindLeapfrog = 2, KindBackflip = 3, KindSpin = 4, KindMissile = 5, KindSlip = 6, KindStumble = 7,
    KindGuard = 8, KindGuardHeld = 9
};

struct Name {
    s128 lo, hi;
    Name(const Name &o) { ((Half *)&lo)->q = o.lo; ((Half *)&hi)->q = o.hi; }
};
struct State {
    s32 code, adjust;
};
/* matching device: the constructor's copy has its own type, so it keeps its own stack slot. */
struct First {
    s32 code, adjust;
};
struct Model {
    u8 pad[0x40];
    Vec position;
};
struct Owner {
    u8 pad[0x14];
    Model *model;
};
struct Task {
    virtual ~Task();
};
extern "C" {
extern const State D_00707F10;
extern const First D_00707F48;
extern const Name D_00707F50, D_00707F70, D_00707F90, D_00707FB0, D_00707FD0, D_00707FF0, D_00708010;
extern u8 D_006B1520[];
}

/* The task of kinds 8 and 9; its virtual table is D_006B1520. */
struct GuardTask {
    /* matching device: an integer table address and this field order schedule the constructor's stores. */
    s32 vt;
    Owner *owner;
    State state;
    Task *task;
    void *unk14;
    Kind kind;
    GuardTask(Owner *o, First first, Kind k)
    {
        state.code = first.code;
        task = 0;
        owner = o;
        vt = (s32)D_006B1520;
        kind = k;
        unk14 = 0;
        state.adjust = first.adjust;
    }
};
struct Source {
    u8 pad[4];
    u8 active;
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    Task *task;
    s32 result;
    Source *source;
    Kind kind;
    u8 pad20[0x30];
    union { Vec target; s128 targetQ; };
    s32 mode;

    void setTask(Task *next)
    {
        delete task;
        task = next;
    }
};

extern "C" {
s32 func_00317A3C(const Name &);
void *func_003179C0(const Name &);
Task *func_0030C280(Owner *, s128, s32);
Task *func_0030C6D4(Owner *, const Name &);
Task *func_0030C15C(Owner *, const Name &, f32, f32);
Task *func_00312854(Owner *, void *);
void func_00276538(Model *, Vec);
void func_0030FFD0(Owner *, s32);
s32 func_003161B8(Task **, s32, s32, s32);
s32 func_00316174(Action *, s32);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

extern "C" s32 func_005721D8(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    if (!self->task) {
        Task *next;
        if (self->kind == KindGuard || self->kind == KindGuardHeld) {
            next = (Task *)new GuardTask(owner, D_00707F48, self->kind);
        } else if (self->kind == KindLeapfrog) {
            next = func_0030C280(owner, self->targetQ, func_00317A3C(Name(D_00707F50)));
        } else if (self->kind == KindBackflip) {
            next = func_0030C280(owner, self->targetQ, func_00317A3C(Name(D_00707F70)));
        } else if (self->kind == KindSlip) {
            func_00276538(model, sub(self->target, model->position));
            next = func_0030C6D4(owner, Name(D_00707F90));
        } else if (self->kind == KindStumble) {
            func_00276538(model, sub(self->target, model->position));
            next = func_0030C6D4(owner, Name(D_00707FB0));
        } else if (self->kind == KindMissile) {
            next = func_0030C15C(owner, Name(D_00707FD0), 2.0f, 0.0f);
        } else if (self->kind == KindSpin) {
            next = func_00312854(owner, func_003179C0(Name(D_00707FF0)));
        } else {
            next = func_0030C280(owner, self->targetQ, func_00317A3C(Name(D_00708010)));
        }
        self->setTask(next);
    }
    if (func_003161B8(&self->task, flags, 0, 0)) {
        func_0030FFD0(owner, self->mode);
        if (self->source->active) {
            State copy, next;
            next = D_00707F10;
            self->state.code = next.code;
            copy.code = next.code;
            self->state.adjust = next.adjust;
            copy.adjust = next.adjust;
            return func_00316174(self, flags);
        }
        return 2;
    }
    return 0;
}
