#include "common.h"

s32 *sh_getPointer();
s32 sh_isValid();

/* Tells whether a player still exists and has a sound bank; used to find effects that have ended. */
s32 Sg2Mod_isActive(s32 arg0) {
    s32 var_v0;

    if (sh_isValid(arg0) != 0) {
        var_v0 = ~*sh_getPointer(arg0) != 0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
