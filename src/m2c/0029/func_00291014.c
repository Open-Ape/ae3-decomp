#include "common.h"

s32 func_00290EC4();                                /* extern */
extern s32 D_00691FD8;
extern s32 D_00691FDC;

s32 func_00291014(s32 arg0) {
    s32 temp_v0;
    s32 var_t5;

    temp_v0 = func_00290EC4(arg0);
    var_t5 = 0;
    if (temp_v0 != (D_00691FDC - 1)) {
        var_t5 = D_00691FD8 + ((temp_v0 + 1) << 6);
    }
    return var_t5;
}
