#include "common.h"
#include "m2c_macros.h"

extern const f32 D_006FAE58; /* Enters the first state of the attack that was chosen by chance; returns 0 if the choice was to do nothing. */
/* 2.0f */

s32 MGSMetalBody_startChosenAttack(void *self)
{
    s32 flags;
    s32 next;
    s32 changed;
    u32 state;
    /* matching device: -fno-schedule-insns keeps the two state paths distinct.
       Both supply the high half in t7 to the common low relocation. */
    register u32 high asm("t7");
    const f32 *ptr;

    state = M2C_FIELD(self, u32 *, 0x28C);
    switch (state) {
    case 0:
        /* matching device: begin the timer address before the delay slot. */
        asm("lui %0,%%hi(%1)" : "=r"(high) : "i"(&D_006FAE58) : "memory");
        changed = 0;
set_time:
        /* matching device: complete the address using this path's high half. */
        asm("addiu %0,%1,%%lo(%2)" : "=r"(ptr) : "0"(high), "i"(&D_006FAE58));
        M2C_FIELD(self, f32 *, 0x244) = *ptr;
        return changed;
    case 1:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 6;
change_state:
        M2C_FIELD(self, s32 *, 0x288) = next;
        changed = 1;
        M2C_FIELD(self, s32 *, 0x280) = flags;
        /* matching device: begin the timer address before the delay slot. */
        asm("lui %0,%%hi(%1)" : "=r"(high) : "i"(&D_006FAE58) : "memory");
        M2C_FIELD(self, s32 *, 0x23C) = 0;
        goto set_time;
    case 2:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 9;
        goto change_state;
    case 3:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0xC;
        goto change_state;
    case 4:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0xE;
        goto change_state;
    case 5:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0x11;
        goto change_state;
    case 6:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0x14;
        goto change_state;
    case 7:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0x17;
        goto change_state;
    case 8:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0x1D;
        goto change_state;
    case 9:
        flags = M2C_FIELD(self, s32 *, 0x280) & ~2;
        next = 0x1A;
        goto change_state;
    default:
        return 0;
    }
}
