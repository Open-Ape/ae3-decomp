#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_0033D4C0(s32, s32, s32, s32);              /* extern */
void *func_0033F144(void *);                          /* extern */

s32 func_0034A1B8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = (s32)func_0033F144(M2C_FIELD(arg0, void **, 0x58));
    if (temp_v0 != 0) {
        var_v0 = func_0033D4C0(temp_v0, arg1, arg2, arg3);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
