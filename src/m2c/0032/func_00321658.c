#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
s128 *func_00221728();                              /* extern */
s32 func_003467DC();                             /* extern */
M2C_UNK **func_0041B800();                   /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* static */

void func_0031D540(void *, void *, void *, s32);
M2C_UNK **func_00321658(void *arg0) {
    M2C_UNK **var_s2;
    s32 var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = func_0041B800(0x510);
    var_s0 = func_003467DC(M2C_FIELD(var_s1, s32 *, 0x40));
    func_0031D540(var_s2, func_00221728(), var_s1, var_s0);
    return var_s2;
}
