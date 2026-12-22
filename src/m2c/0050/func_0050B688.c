#include "common.h"

s32 func_00101584(s32);                             /* extern */
s32 func_0044E280(s32);                             /* extern */

void func_0050B688(s32 *arg0) {
    s32 var_v0;

    *arg0 = 0;
    var_v0 = func_00101584(0x18);
    if (var_v0 == 0) {
        var_v0 = func_0044E280(0x18);
    }
    *arg0 = var_v0;
}
