#include "common.h"

s32 func_0037A6A8(f32 fparg0, f32 fparg1, f32 fparg2) {
    s32 var_v0;

    var_v0 = 1;
    if (!(((fparg0 - fparg1) * (fparg0 - (fparg1 + fparg2))) < 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
