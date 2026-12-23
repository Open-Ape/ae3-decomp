#include "common.h"

extern u8 D_006354E0;
extern u8 D_006354EB;

s32 isDebugDisplayOn(void) {
    s32 var_v0;

    var_v0 = 0;
    if (D_006354EB != 0) {
        var_v0 = D_006354E0 == 0;
    }
    return var_v0 & 0xFF;
}
