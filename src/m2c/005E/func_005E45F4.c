#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E0D74();    /* extern */
s32 func_001E11E8();                       /* extern */
s32 func_003704E8();                             /* extern */
extern M2C_UNK D_00719180;
extern M2C_UNK D_00719188;

void func_005E45F4(void *arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    u8 var_s3;
    void *var_s2;

    var_s3 = arg1 & 0xFF;
    var_s2 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x14) != var_s3) {
        var_s0 = M2C_FIELD(arg0, s32 *, 0x18);
        var_s1 = var_s0 + 0x80;
        var_s0 += 0x60;
        func_001E0D74(func_003704E8(func_001E11E8(&D_00719180)), &D_00719188, var_s1, var_s0);
    }
    M2C_FIELD(var_s2, u8 *, 0x14) = var_s3;
}
