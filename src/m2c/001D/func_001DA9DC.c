#include "common.h"
#include "m2c_macros.h"

s32 func_001DA940(); /* static */

s32 func_001DA9DC(void **arg0, s32 *arg1, s8 *arg2, s32 arg3) {
    s32 *var_s2;
    s32 temp_v0;
    s32 var_s3;
    s32 var_v0;
    void **var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s2 = arg1;
    var_s3 = arg3;
    if (M2C_FIELD(arg0, u8 *, 0x3ED) != 0) {
        goto block_3;
    }
    var_v0 = func_001DA940(arg0,arg1,arg2,arg3);
block_2:
    return var_v0;
block_3:
    func_001D9EBC(var_s0, func_001D9DE8(arg0, arg2));
    var_s1 = M2C_FIELD(var_s0, void **, 4);
    temp_v0 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0), s32 (**)(void *, s32 *, s32, s32, s32), 8)(var_s1, var_s2, M2C_FIELD(var_s0, s32 *, 0x18), var_s3, 1);
    if (temp_v0 == 0) {
        goto block_5;
    }
    M2C_FIELD(var_s1, s32 *, 4) = 1;
block_5:
    var_v0 = temp_v0 & 0xFF;
    *var_s2 |= 0x40000000;
    goto block_2;
}
