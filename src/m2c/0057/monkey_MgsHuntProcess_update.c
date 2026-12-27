#include "common.h"
#include "m2c_macros.h"

s32 monkey_MgsHuntProcess_updateStep(void *, void *, s32, s32);

/* Runs the current step of the hunt each frame; a guard without a known place in the navigation mesh does nothing. */
s32 monkey_MgsHuntProcess_update(void *arg0, s32 arg1) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x30) != 0) {
        return monkey_MgsHuntProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
    }
    return 0;
}
