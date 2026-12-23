#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A43A0;

s32 boss_LaserGoli2_getStateName(s32 arg0, s32 arg1) {
    if (arg1 < 3) {
        return ((s32 *)&D_006A43A0)[arg1];
    }
    return 0;
}
