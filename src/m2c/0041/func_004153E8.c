#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00416640();                 /* extern */
void func_004155F8();           /* static */
M2C_UNK ***func_00416C90(); /* static */

s32 func_004153E8(s32 arg0, void *arg1, M2C_UNK ***arg2) {
    M2C_UNK ***var_s0;
    M2C_UNK ***var_s2;
    s32 var_s3;
    void *var_s1;

    var_s0 = arg1 + 0xA8;
    var_s1 = arg1;
    var_s2 = arg2;
    var_s3 = arg0;
    func_00416640(arg0, var_s0);
    func_00416C90(var_s0, var_s2);
    func_004155F8(var_s1, 1);
    return var_s3;
}
