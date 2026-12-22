#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00368A68();                         /* extern */
extern u8 D_006981B0;
extern M2C_UNK D_006981C4;

void func_00368AB4(s32 arg0) {
    u8 var_s0;

    if (D_006981B0 != 0) {
        var_s0 = 1;
        func_00368954();
    } else {
        var_s0 = 0;
    }
    if (M2C_FIELD(&D_006981C4, u8 *, 1) != var_s0) {
        func_00368A68(arg0);
    }
    M2C_FIELD(&D_006981C4, u8 *, 1) = var_s0;
}
