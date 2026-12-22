#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);                         /* extern */
s32 func_0044E280(M2C_UNK);                         /* extern */

void func_005B7314(s32 *arg0) {
    s32 var_v0;

    *arg0 = 0;
    var_v0 = func_00101584(0x18);
    if (var_v0 == 0) {
        var_v0 = func_0044E280(0x18);
    }
    *arg0 = var_v0;
}
