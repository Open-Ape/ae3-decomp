#include "common.h"
#include "m2c_macros.h"

s32 rangeSwitch_isLeftOutInChallenge();
M2C_UNK *operator_new(M2C_UNK);
M2C_UNK RangeSwitchEntity_construct(M2C_UNK *, s32, s32);

M2C_UNK *RangeSwitchEntity_create(s32 arg0, s32 arg1) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;

    var_s0 = NULL;
    if (rangeSwitch_isLeftOutInChallenge(arg0) == 0) {
        temp_v0 = operator_new(0x8D0);
        var_s0 = temp_v0;
        RangeSwitchEntity_construct(temp_v0, arg0, arg1);
    }
    return var_s0;
}
