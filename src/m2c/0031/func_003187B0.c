#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00101334();                         /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */

void func_003187B0(s32 *arg0, s32 arg1) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = arg0;
    if (arg1 > 0) {
        var_s0 = arg1;
        do {
            var_s0 -= 1;
            func_00101334(*var_s1);
            *var_s1 = -1;
            var_s1 += 1;
        } while (var_s0 != 0);
    }
}
