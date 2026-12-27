#include "common.h"
#include "m2c_macros.h"

int monkey_PathSequenceProcess_updateStep(s32, s32, s32, s32);

int monkey_PathSequenceProcess_update(s32 arg0, s32 arg1) {
    return monkey_PathSequenceProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
