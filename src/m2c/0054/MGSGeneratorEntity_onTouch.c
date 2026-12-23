#include "common.h"
#include "m2c_macros.h"

s32 isPlayer(s32);

void MGSGeneratorEntity_onTouch(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (isPlayer(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1A4) = arg3;
    }
}
