#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5368;

s32 boss_Beam_getStateName(s32 arg0, s32 arg1) {
    if (arg1 < 2) {
        return ((s32 *)&D_006A5368)[arg1];
    }
    return 0;
}
