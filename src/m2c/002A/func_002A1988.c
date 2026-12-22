#include "common.h"

s32 func_00207F84();                                /* extern */
s32 func_002D9B64();                                /* extern */
extern s32 D_006925C0;

s32 func_002A1988(void) {
    s32 var_v0;

    if (func_00207F84() != 0) {
        var_v0 = func_002D9B64();
    } else {
        var_v0 = D_006925C0 != 0;
    }
    return var_v0;
}
