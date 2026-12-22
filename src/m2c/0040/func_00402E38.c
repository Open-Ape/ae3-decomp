#include "common.h"
#include "m2c_macros.h"

s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
extern s32 D_0074F840;

s32 func_00402E38(void *arg0) {
    s32 temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = -2;
    var_s3 = func_0043FBA0();
    temp_v0 = func_00402900();
    var_s1 = temp_v0;
    if (temp_v0 >= 0) {
        var_s2 = -3;
        var_s2 = (~func_00402938((u8 *)&D_0074F840 + (temp_v0 * 0x2C), var_s0) != 0) ? var_s1 : -3;
        if (var_s3 != 0) {
            func_0043FBF0();
        }
    }
    return var_s2;
}
