#include "common.h"
#include "m2c_macros.h"
s32 DIntr(void);
s32 Sg2Mod_setParam(s32, s32, s32, s32);
s32 sh_getPointer(s32);
void sh_assertValid(s32);
s32 EIntr(void);

/* Pauses a sound effect by stopping the pitch of its voices, and mutes them too if asked; the state becomes 3 or 4. */
s32 Sg2Sep_pause(s32 arg0, s32 arg1) {
    s32 interruptsEnabled;
    s32 previous;
    s32 next;
    void *state;

    interruptsEnabled = DIntr();
    state = (void *)sh_getPointer(arg0);
    previous = M2C_FIELD(state, s32 *, 0);
    if ((u32) (previous - 1) < 2U) {
        M2C_FIELD(state, s32 *, 4) = previous;
        sh_assertValid(M2C_FIELD(state, s32 *, 0x10));
        Sg2Mod_setParam(M2C_FIELD(state, s32 *, 0x10), 0x80, 1, 0);
        Sg2Mod_setParam(M2C_FIELD(state, s32 *, 0x10), 0x10, arg1, 0);
        next = 3;
        /* matching device: preserve the branch for state four */
        if (arg1 == 0) {
            next = 4;
            asm("");
        }
        M2C_FIELD(state, s32 *, 0) = next;
    }
    if (interruptsEnabled != 0) {
        EIntr();
    }
    return 0;
}
