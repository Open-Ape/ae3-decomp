#include "common.h"

extern u8 preference_hideAll;
extern u8 preference_trap_debug;

s32 isDebugDisplayOn(void) {
    s32 var_v0;

    var_v0 = 0;
    if (preference_trap_debug != 0) {
        var_v0 = preference_hideAll == 0;
    }
    return var_v0 & 0xFF;
}
