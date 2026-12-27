#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Mod_setParam();
s32 *sh_getPointer();
s32 DIntr();
M2C_UNK EIntr();
s32 sh_isValid();
extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Lets a paused sound effect continue where it was. */
s32 Sg2Sep_resume(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = DIntr();
    temp_v0 = sh_getPointer(arg0);
    if (((u32) (M2C_FIELD(temp_v0, s32 *, 0) - 3) < 2U) && (sh_isValid(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0)) {
        Sg2Mod_setParam(M2C_FIELD(temp_v0, s32 *, 0x10), 0x80, 0, 0);
        Sg2Mod_setParam(M2C_FIELD(temp_v0, s32 *, 0x10), 0x10, 0, 0);
        M2C_FIELD(temp_v0, s32 *, 0) = M2C_FIELD(temp_v0, s32 *, 4);
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return 0;
}
