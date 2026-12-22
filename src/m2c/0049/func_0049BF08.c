#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_00626FB0();                            /* extern */
M2C_UNK func_00627550();                    /* extern */

s32 func_0049BF08(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = arg2;
    func_00626FB0(arg0, arg1);
    func_00627550(var_s0, var_s1);
    return var_s0;
}
