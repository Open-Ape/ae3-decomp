#include "common.h"
#include "m2c_macros.h"

int monkey_MadShovelProcess_updateStep(s32, s32, s32, s32);

/* Runs the current step each frame, either the outburst of anger or the shoveling. */
int monkey_MadShovelProcess_update(s32 arg0, s32 arg1) {
    return monkey_MadShovelProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
