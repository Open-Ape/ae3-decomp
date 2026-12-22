#include "common.h"

s32 func_001DBA64();                                /* extern */

s32 func_001DCDAC(void *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 var_t7;

    temp_v0 = func_001DBA64(arg0);
    *arg1 = temp_v0;
    var_t7 = 0;
    if (temp_v0 >= 0) {
        var_t7 = func_001DC498(arg0, arg0 + (temp_v0 * 0x10) + 0x34, arg2, arg3);
    }
    return var_t7;
}
