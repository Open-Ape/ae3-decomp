#include "common.h"
#include "m2c_macros.h"

s32 *sh_getPointer();
s32 sh_isValid();

/* Marks a player so that it is deleted when its last note has faded. */
s32 Sg2Mod_requestDelete(s32 arg0) {
    if (sh_isValid(arg0) != 0) {
        M2C_FIELD(sh_getPointer(arg0), s32 *, 0x10) = 1;
    }
    return 0;
}
