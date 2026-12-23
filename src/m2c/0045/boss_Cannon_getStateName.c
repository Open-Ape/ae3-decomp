#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A3FB8;
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

s32 boss_Cannon_getStateName(s32 arg0, s32 arg1) {
    if (arg1 < 2) {
        return ((s32 *)&D_006A3FB8)[arg1];
    }
    return 0;
}
