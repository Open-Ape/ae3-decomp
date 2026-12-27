#include "common.h"
#include "m2c_macros.h"

M2C_UNK sh_collectClass(M2C_UNK *);
s32 *sh_getPointer(s32);
s32 DIntr();
M2C_UNK EIntr();
extern M2C_UNK D_0072C4C0;

/* Allows the library to cut a sound effect by force if it still sounds 31 ticks after its stop; every new effect has
 * this set already. */
void Sg2Sep_enableEndTimeout(s32 arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = DIntr();
    sh_collectClass(&D_0072C4C0);
    temp_v0 = sh_getPointer(arg0);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x40) = 1;
    }
    if (temp_s1 != 0) {
        EIntr();
    }
}
