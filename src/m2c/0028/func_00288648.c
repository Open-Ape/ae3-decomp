#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00520104();                         /* extern */
extern M2C_UNK D_00650BB0;

void func_00288648(s32 arg0, s32 arg1) {
    s32 temp_t7;

    temp_t7 = ((s32 *)&D_00650BB0)[arg0];
    if (temp_t7 == 0) {
        goto block_3;
    }
    func_00520104(temp_t7, arg1);
    return;
block_3:
    return;
}
