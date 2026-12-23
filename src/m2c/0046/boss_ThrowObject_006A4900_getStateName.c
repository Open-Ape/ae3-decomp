#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A49A0;

s32 boss_ThrowObject_006A4900_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 2) {
        goto block_2;
    }
    return ((s32 *)&D_006A49A0)[arg1];
block_2:
    return 0;
}
