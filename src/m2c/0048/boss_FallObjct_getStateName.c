#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
extern M2C_UNK D_006A5900;

s32 boss_FallObjct_getStateName(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        goto block_2;
    }
    return ((s32 *)&D_006A5900)[arg1];
block_2:
    return 0;
}
