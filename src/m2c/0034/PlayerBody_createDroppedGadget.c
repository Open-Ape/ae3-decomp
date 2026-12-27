#include "common.h"
#include "m2c_macros.h"

M2C_UNK LostGadget_construct(M2C_UNK **, s32, s32);
M2C_UNK **operator_new(M2C_UNK);

M2C_UNK **PlayerBody_createDroppedGadget(s32 *arg0, s32 arg1) {
    M2C_UNK **temp_v0_2;
    M2C_UNK **var_v0;
    s32 temp_v0;

    temp_v0 = droppedGadget_getSlot(arg1);
    var_v0 = NULL;
    if (temp_v0 != -1) {
        temp_v0_2 = operator_new(0xF0);
        LostGadget_construct(temp_v0_2, *arg0, temp_v0);
        var_v0 = temp_v0_2;
    }
    return var_v0;
}
