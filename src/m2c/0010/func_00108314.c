#include "common.h"

f32 func_001082C4();                                /* extern */

s32 func_00108314(void) {
    s32 var_v0;

    var_v0 = 1;
    if (!(func_001082C4() >= 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
