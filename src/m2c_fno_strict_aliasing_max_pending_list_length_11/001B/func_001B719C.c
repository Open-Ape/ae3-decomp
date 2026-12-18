/* matching device: -fno-strict-aliasing and --param max-pending-list-length=11
   preserve the order of the state and flag updates. */
#include "common.h"
#include "m2c_macros.h"
int func_0018B5E8(void *, int);
extern M2C_UNK D_006ACE90;
extern M2C_UNK D_00735470;
/* The state pointer is eight bytes after its guard in both releases. */
/* matching device: give the table its own address calculation at that offset. */
extern s8 D_00735A90;
extern struct { u8 pad[8]; M2C_UNK *table; } step asm("D_00735A90");

/* The pointer at 0x28 and the reset fields are inferred from the stores. */
s32 func_001B719C(void *self)
{
    void *state;
    /* matching device: convert integer zero once for the three float stores. */
    s32 zero = 0;

    if (D_00735A90 == 0) {
        D_00735A90 = 1;
        step.table = &D_006ACE90;
    }
    state = M2C_FIELD(self, void **, 0x28);
    /* matching device: order the reset words before the flag bytes. */
    M2C_FIELD(state, volatile s32 *, 0x170) = 1;
    M2C_FIELD(state, volatile s32 *, 0x148) = -1;
    /* matching device: issue the second -1 store after the first and before clearing the flags. */
    asm("sw %1,%0" : "=m"(M2C_FIELD(state, s32 *, 0x150))
        : "r"(-1), "m"(M2C_FIELD(state, s32 *, 0x148)));
    M2C_FIELD(self, s8 *, 0x518) = 0;
    M2C_FIELD(self, s8 *, 0x51A) = 0;
    M2C_FIELD(self, M2C_UNK **, 0x50C) = &D_00735470;
    M2C_FIELD(state, f32 *, 0x158) = zero;
    M2C_FIELD(state, f32 *, 0x154) = zero;
    M2C_FIELD(self, M2C_UNK ***, 0x524) = &step.table;
    M2C_FIELD(state, f32 *, 0x14C) = zero;
    M2C_FIELD(self, s32 *, 0x514) = 0;
    func_0018B5E8(self + 0x530, 3);
    return 0;
}
