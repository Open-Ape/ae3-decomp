#include "common.h"
#include "m2c_macros.h"

s32 func_004C43BC(f32 fparg0) {
    s32 var_v0;

    var_v0 = 0;
    if (!(fparg0 < 5.0f)) {
        var_v0 = 1;
        if (!(fparg0 < 14.0f)) {
            var_v0 = 2;
        }
    }
    return var_v0;
}
