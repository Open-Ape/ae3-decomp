/* matching device: -fno-strict-aliasing and --param max-pending-list-length=11
   preserve the order of the state and flag updates. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Elephant.h"
int enemy_ActionMachine_dispatch(void *, int);
extern M2C_UNK Elephant_AngerAnimContinuation_vtable;
extern M2C_UNK D_00735470;
/* The state pointer is eight bytes after its guard in both releases. */
/* matching device: give the table its own address calculation at that offset. */
extern s8 D_00735A90;
extern struct { u8 pad[8]; M2C_UNK *table; } step asm("D_00735A90");

/* The pointer at 0x28 and the reset fields are inferred from the stores. */
s32 Elephant_enterAnger(Elephant *self)
{
    void *state;
    /* matching device: convert integer zero once for the three float stores. */
    s32 zero = 0;

    if (D_00735A90 == 0) {
        D_00735A90 = 1;
        step.table = &Elephant_AngerAnimContinuation_vtable;
    }
    state = self->body;
    /* matching device: order the reset words before the flag bytes. */
    M2C_FIELD(state, volatile s32 *, 0x170) = 1;
    M2C_FIELD(state, volatile s32 *, 0x148) = -1;
    /* matching device: issue the second -1 store after the first and before clearing the flags. */
    asm("sw %1,%0" : "=m"(M2C_FIELD(state, s32 *, 0x150))
        : "r"(-1), "m"(M2C_FIELD(state, s32 *, 0x148)));
    self->state_flag = 0;
    self->state_active = 0;
    self->state_table = &D_00735470;
    M2C_FIELD(state, f32 *, 0x158) = zero;
    M2C_FIELD(state, f32 *, 0x154) = zero;
    self->handler = &step.table;
    M2C_FIELD(state, f32 *, 0x14C) = zero;
    self->state_timer = 0;
    enemy_ActionMachine_dispatch(&self->steps, 3);
    return 0;
}
