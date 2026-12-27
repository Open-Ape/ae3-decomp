#include "common.h"
#include "name_compare.h"

/* The child task at +8 is replaced through the virtual destructor in slot 1. */
struct Task {
    struct Table { void *first; void (*destroy)(Task *); } *table;
};
struct Actor {
    u8 pad0[0x20];
    void *mover;
    u8 pad24[0x20];
    f32 delay;
    u8 pad48[4];
    f32 wait;
};
struct Record { u8 pad0[0x18]; f32 speed; };
struct Chaser {
    void *table;
    Actor *actor;
    Task *task;
    u8 padC[4];
    u128 target;
    u128 route;
    f32 scale;
};

extern "C" {
void *_Znwj(u32);
extern s32 D_0064991C;
extern const u128 D_00706AF0;
s32 stage_isSnakeGame(void);
Record *findHitKind(u128);
void monkeyBody_setMood(Actor *, s32);
void monkeyBody_resetMentality(Actor *);
void monkeyBody_endMadness(Actor *);
Task *monkeyProcess_createDizzy(Actor *, f32);
s32 monkeyProcess_update(Task *, s32);
void senses_switchOn(void *);
void senses_switchOff(void *);
void monkeyTask_start(Task **, Task *);
void monkey_KnockProcess_construct(Task *, Actor *, u128, s32, f32) throw();
void monkey_StunProcess_loseGadget(Chaser *);
s32 monkey_StunProcess_update(Chaser *, s32);
}

static inline bool Busy()
{
    return stage_isSnakeGame() ? true : D_0064991C != 0;
}

static inline void InitRun(Task *run, Actor *actor, u128 target, s32 mode, f32 speed)
{
    monkey_KnockProcess_construct(run, actor, target, mode, speed);
}

static inline void SetTask(Chaser *self, Task *run)
{
    Task *old = self->task;
    if (old)
        old->table->destroy(old);
    self->task = run;
}

s32 monkey_StunProcess_update(Chaser *self, s32 arg)
{
    Task **slot = &self->task;
    Actor *actor = self->actor;
    void *mover = actor->mover;

    if (!*slot) {
        f32 speed = 0.0f;
        senses_switchOff(mover);
        monkeyBody_setMood(actor, 2);
        if (actor->delay <= speed) {
            if (Busy()) {
                Actor *a = self->actor;
                monkeyBody_resetMentality(a);
                monkeyBody_endMadness(a);
                monkey_StunProcess_loseGadget(self);
                f32 d = self->scale * 0.19999999f;
                f32 t = d * d + 1.5f;
                monkeyTask_start(slot, monkeyProcess_createDizzy(a, t <? 8.0f));
                goto run;
            }
            /* matching device: hide the second zero from constant propagation. */
            asm("" : "=f"(speed) : "0"(0.0f));
            if (!(speed < actor->wait)) {
                f32 pace = findHitKind(self->route)->speed * self->scale * 0.099999994f;
                monkey_StunProcess_loseGadget(self);
                Task *run = (Task *)_Znwj(0x90);
                InitRun(run, self->actor, self->target, 1, pace);
                SetTask(self, run);
                goto run;
            }
        }
        Task *run = (Task *)_Znwj(0x90);
        InitRun(run, self->actor, self->target, nameDifference(self->route, D_00706AF0) ? 0 : 2, speed);
        SetTask(self, run);
    }
run:
    s32 result = monkeyProcess_update(self->task, arg);
    if (result)
        senses_switchOn(mover);
    return result;
}
