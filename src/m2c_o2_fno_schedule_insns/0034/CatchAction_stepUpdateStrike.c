#include "common.h"
#include "m2c_macros.h"

s32 CatchAction_shiftCamera(void *);
s32 PlayerState_updateAll(void *);
/* The call at 003513A4 forwards the returned state to PlayerState_setInner. */
#ifdef VERSION_SCPS_15096
s32 PlayerDummy_create(void *);
#else
s32 PlayerDummy_create(void);
#endif
void CatchAction_drawBlur(void *, u8);

/* The three adjacent constants supply the words at +0x140 and +0x144. */
typedef struct { s32 a, b; } Pair;
extern const Pair D_00712BA8;
extern const Pair D_00712BB0;
extern const Pair D_00712BB8;

#ifdef VERSION_SCPS_15096
/* Tracks the current target during a strike, then advances to another target or follows the strike result to success
 * or failure. */
s32 CatchAction_stepUpdateStrike(void *self)
{
    void *task = M2C_FIELD(M2C_FIELD(self, void **, 0x20), void **, 0x40C);
    s32 mode = M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *), 0x20)(self);
    s32 next;
    /* The first path loads the pair the other way round. */
    s32 x, y;
    /* matching device: prepare a0 before the branches and again before the stores. */
    register void *receiver asm("a0") = self;
    switch (mode) {
    case 0:
        CatchAction_shiftCamera(receiver);
        CatchAction_drawBlur(self, 0);
        return 0;
    case 3:
        return PlayerDummy_create(receiver);
    default:
        next = M2C_FIELD(task, s32 *, 0x1C) + 1;
        if (next < M2C_FIELD(task, s32 *, 8)) {
            /* matching device: hold the pair address in t7. */
            register const Pair *pair asm("t7") = &D_00712BB0;
            M2C_FIELD(task, s32 *, 0x1C) = next;
            /* matching device: the argument is set again on this path. */
            asm("" : "=r"(receiver));
            receiver = self;
            y = pair->a;
            x = pair->b;
            M2C_FIELD(self, s32 *, 0x140) = y;
            M2C_FIELD(self, s32 *, 0x144) = x;
        } else {
            const Pair *pair;
            if (mode == 1) {
                pair = &D_00712BB8;
                x = pair->a;
            } else {
                pair = &D_00712BA8;
                x = pair->a;
            }
            y = pair->b;
            receiver = self;
            M2C_FIELD(self, s32 *, 0x140) = x;
            M2C_FIELD(self, s32 *, 0x144) = y;
        }
        return PlayerState_updateAll(receiver);
    }
}
#else
/* Tracks the current target during a strike, then advances to another target or follows the strike result to success
 * or failure. */
/* matching device: use -O2 with the first scheduling pass disabled for the shared tail. */
s32 CatchAction_stepUpdateStrike(void *self)
{
    /* matching device: hold the pair address in t6 through the second load. */
    register const Pair *pair asm("t6");
    s32 next;
    s32 mode;
    s32 a, b;
    void *task;
    /* matching device: prepare a0 on each path before the common stores. */
    register void *receiver asm("a0");

    task = M2C_FIELD(M2C_FIELD(self, void **, 0x20), void **, 0x40C);
    mode = M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *), 0x20)(self);
    switch (mode) {
    case 3:
        return PlayerDummy_create();
    default:
        next = M2C_FIELD(task, s32 *, 0x1C) + 1;
        if (next < M2C_FIELD(task, s32 *, 8)) {
            M2C_FIELD(task, s32 *, 0x1C) = next;
            receiver = self;
            pair = &D_00712BB0;
            a = pair->a;
loadSecond:
            b = pair->b;
        } else {
            if (mode == 1) {
                pair = &D_00712BB8;
                a = pair->a;
            } else {
                pair = &D_00712BA8;
                a = pair->a;
            }
            b = pair->b;
            receiver = self;
        }
        M2C_FIELD(self, s32 *, 0x140) = a;
        M2C_FIELD(self, s32 *, 0x144) = b;
        /* matching device: keep the task live until both stores so s0 is restored first. */
        asm("" : : "r"(task));
        return PlayerState_updateAll(receiver);
    case 0:
        if (CatchAction_shiftCamera(self) == 0) {
            receiver = self;
            pair = &D_00712BB8;
            a = pair->a;
            goto loadSecond;
        }
        CatchAction_drawBlur(self, 0);
        return 0;
    }
}
#endif
