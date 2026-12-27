#include "common.h"
#include "m2c_macros.h"

int monkey_NormalProcess_updateStep(void *, void *, void *, s32);

/* Runs the current step of the normal behaviour and forgets a hit that was not used in this frame. */
int monkey_NormalProcess_update(void *arg0, s32 arg1) {
    int result = monkey_NormalProcess_updateStep(arg0 + 0x20, arg0, arg0 + 0x28, arg1);

    M2C_FIELD(arg0, s8 *, 0x32) = 0;
    return result;
}
