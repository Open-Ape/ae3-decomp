#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0032A28C();         /* extern */
M2C_UNK *func_0041B800();                    /* extern */
extern M2C_UNK *D_00697174;

s32 func_00329F20(s32 arg0, s32 arg1) {
    M2C_UNK **var_s3;
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;

    var_v0 = 0;
    var_s3 = &D_00697174;
    var_s2 = arg0;
    var_s1 = arg1 & 0xFF;
    if (D_00697174 == NULL) {
        temp_v0 = func_0041B800(0x6D0);
        var_s0 = temp_v0;
        func_0032A28C(temp_v0, var_s2, var_s1);
        D_00697174 = var_s0;
        var_v0 = 1;
    }
    return var_v0;
}
