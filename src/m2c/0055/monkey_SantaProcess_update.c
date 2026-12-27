#include "common.h"
#include "m2c_macros.h"

int monkey_SantaProcess_updateStep(s32, s32, s32, s32);

/* Runs the current step of the Santa monkey each frame, with the stop wishes as flags. */
int monkey_SantaProcess_update(s32 arg0, s32 arg1) {
    return monkey_SantaProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
