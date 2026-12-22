#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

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
s32 func_00207F84(void);
Record *func_00208ECC(u128);
void func_003103A8(Actor *, s32);
void func_00310614(Actor *);
void func_00310650(Actor *);
Task *func_00310EC4(Actor *, f32);
s32 func_00316174(Task *, s32);
void func_00316794(void *);
void func_003167A4(void *);
void func_0055CB0C(Task **, Task *);
void func_00566304(Task *, Actor *, u128, s32, f32) throw();
void func_00567648(Chaser *);
s32 func_005668D4(Chaser *, s32);
}

static inline s32 Equal(u128 a, u128 b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: 128-bit compare tail */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0" : "=r"(r) : "r"(eq));
    return r;
}

static inline bool Busy()
{
    return func_00207F84() ? true : D_0064991C != 0;
}

static inline void InitRun(Task *run, Actor *actor, u128 target, s32 mode, f32 speed)
{
    func_00566304(run, actor, target, mode, speed);
}

static inline void SetTask(Chaser *self, Task *run)
{
    Task *old = self->task;
    if (old)
        old->table->destroy(old);
    self->task = run;
}

s32 func_005668D4(Chaser *self, s32 arg)
{
    Task **slot = &self->task;
    Actor *actor = self->actor;
    void *mover = actor->mover;

    if (!*slot) {
        f32 speed = 0.0f;
        func_003167A4(mover);
        func_003103A8(actor, 2);
        if (actor->delay <= speed) {
            if (Busy()) {
                Actor *a = self->actor;
                func_00310614(a);
                func_00310650(a);
                func_00567648(self);
                f32 d = self->scale * 0.19999999f;
                f32 t = d * d + 1.5f;
                func_0055CB0C(slot, func_00310EC4(a, t <? 8.0f));
                goto run;
            }
            /* matching device: hide the second zero from constant propagation. */
            asm("" : "=f"(speed) : "0"(0.0f));
            if (!(speed < actor->wait)) {
                f32 pace = func_00208ECC(self->route)->speed * self->scale * 0.099999994f;
                func_00567648(self);
                Task *run = (Task *)_Znwj(0x90);
                InitRun(run, self->actor, self->target, 1, pace);
                SetTask(self, run);
                goto run;
            }
        }
        Task *run = (Task *)_Znwj(0x90);
        InitRun(run, self->actor, self->target, Equal(self->route, D_00706AF0) ? 0 : 2, speed);
        SetTask(self, run);
    }
run:
    s32 result = func_00316174(self->task, arg);
    if (result)
        func_00316794(mover);
    return result;
}
