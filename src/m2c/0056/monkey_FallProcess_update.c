#include "common.h"
#include "m2c_macros.h"

int monkey_FallProcess_updateStep(s32, s32, s32, s32);

int monkey_FallProcess_update(s32 arg0, s32 arg1) {
    return monkey_FallProcess_updateStep(arg0 + 0xC, arg0, arg0 + 0x14, arg1);
}
