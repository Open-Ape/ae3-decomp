#include "common.h"
#include "m2c_macros.h"

s32 *sh_getPointer();
s32 sh_isValid();

/* Looks at the player of a sound effect without using the answer; probably a leftover, since nothing calls it. */
s32 Sg2Sep_checkPlayer(s32 arg0) {
    s32 *temp_v0;

    if (sh_isValid(arg0) != 0) {
        temp_v0 = sh_getPointer(arg0);
        if (sh_isValid(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
            Sg2Mod_isActive(M2C_FIELD(temp_v0, s32 *, 0x10));
        }
    }
    return 0;
}
