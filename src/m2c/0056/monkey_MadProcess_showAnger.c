#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } State;
typedef struct Task Task;
struct Task {
    struct { void (*unused)(Task *); void (*destroy)(Task *); } *vt;
    void *actor;
    u8 fields[0x68];
};
typedef struct { void *vt, *actor; s32 state[2]; Task *task; } Action;
extern s64 D_006A2F28;
extern char monkey_MaddenProcess_vtable;
extern const State D_00707AD8, D_00707AE8;
void *_Znwj(u32);
s32 monkeyProcess_update(void **, s32);
s32 monkeyTask_update(void *, s32, u8, u8);
void Hit_construct(void *, u128, u128, u128, f32, s64);

/* Object fields and the two state words are inferred from the stores. */
s32 monkey_MadProcess_showAnger(Action *self, s32 arg)
{
    State next, copy;
    void *actor = self->actor;
    if (!self->task) {
        Task *task = _Znwj(sizeof(Task));
        task->vt = (void *)&monkey_MaddenProcess_vtable;
        task->actor = actor;
        s64 id = D_006A2F28++;
        Hit_construct((u8 *)task + 0x10, 0, 0, 0, 0.0f, id);
        M2C_FIELD(task, _Bool *, 0x68) = 0;
        M2C_FIELD(task, f32 *, 0x60) = -1.0f;
        if (self->task)
            self->task->vt->destroy(self->task);
        self->task = task;
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        s32 *state = self->state;
        if (M2C_FIELD(self->actor, f32 *, 0x4C) == 0.0f)
            copy = D_00707AE8;
        else
            copy = D_00707AD8;
        /* matching device: reuse the selected state for the two individual word copies. */
        next = copy;
        state[0] = next.a;
        copy.a = next.a;
        state[1] = next.b;
        copy.b = next.b;
        return monkeyProcess_update((void **)self, arg);
    }
    return 0;
}
