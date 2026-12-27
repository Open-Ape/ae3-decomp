#include "common.h"
#include "m2c_macros.h"

s32 *sh_getPointer(s32);
s32 sh_isValid(s32);
s32 DIntr();
M2C_UNK EIntr();

/* Returns the state of a sound effect: 1 playing, 2 ending, 3 or 4 paused, 0 if the handle is no longer valid. */
s32 Sg2Sep_getState(s32 arg0) {
    s32 temp_s1;
    s32 var_s2;

    var_s2 = 0;
    temp_s1 = DIntr();
    if (sh_isValid(arg0) != 0) {
        var_s2 = *sh_getPointer(arg0);
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return var_s2;
}
