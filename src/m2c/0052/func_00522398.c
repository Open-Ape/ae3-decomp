#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AD608(); /* extern */
s32 func_003ADD08();     /* extern */
M2C_UNK func_003AE808();                         /* extern */
M2C_UNK func_003AE868();                         /* extern */

void func_00522398(s32 arg0, M2C_UNK **arg1, M2C_UNK *arg2, s8 *arg3) {
    M2C_UNK **var_s2;
    M2C_UNK *var_s3;
    s32 var_s0;
    s32 var_s1;
    s8 *var_s4;

    var_s0 = (s32)((u8 *)arg2 + 0x30);
    var_s1 = (s32)((u8 *)arg2 + 0x158);
    var_s2 = arg1;
    var_s3 = arg2;
    var_s4 = arg3;
    func_003AE808(var_s0);
    func_003AD608(var_s0, var_s4, 0, 0);
    M2C_FIELD(var_s2, s32 *, 4) = var_s0;
    func_003AE868(var_s1);
    var_s1 = (func_003ADD08(var_s1, var_s4, 0, 0) != 0) ? 0 : var_s1;
    M2C_FIELD(var_s2, M2C_UNK **, 0) = var_s3;
    M2C_FIELD(var_s2, s32 *, 8) = var_s1;
    M2C_FIELD(var_s2, s32 *, 0xC) = 0;
    return;
}
