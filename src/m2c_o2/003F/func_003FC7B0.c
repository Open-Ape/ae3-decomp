#include "common.h"
#include "m2c_macros.h"
s32 DIntr(void);
s32 func_003F9158(s32, s32, s32, s32);
s32 func_00403410(s32);
void func_004037C0(s32);
s32 func_0043FBF0(void);

s32 func_003FC7B0(s32 arg0, s32 arg1) {
    s32 interruptsEnabled;
    s32 previous;
    s32 next;
    void *state;

    interruptsEnabled = DIntr();
    state = (void *)func_00403410(arg0);
    previous = M2C_FIELD(state, s32 *, 0);
    if ((u32) (previous - 1) < 2U) {
        M2C_FIELD(state, s32 *, 4) = previous;
        func_004037C0(M2C_FIELD(state, s32 *, 0x10));
        func_003F9158(M2C_FIELD(state, s32 *, 0x10), 0x80, 1, 0);
        func_003F9158(M2C_FIELD(state, s32 *, 0x10), 0x10, arg1, 0);
        next = 3;
        /* matching device: preserve the branch for state four */
        if (arg1 == 0) {
            next = 4;
            asm("");
        }
        M2C_FIELD(state, s32 *, 0) = next;
    }
    if (interruptsEnabled != 0) {
        func_0043FBF0();
    }
    return 0;
}
