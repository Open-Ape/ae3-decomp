#include "common.h"
#include "m2c_macros.h"

M2C_UNK sh_free(s32);
s32 DIntr();
M2C_UNK EIntr();

/* Deletes a player object of the sound library. */
void Sg2Mod_free(s32 arg0) {
    s32 temp_s1;

    temp_s1 = DIntr();
    sh_free(arg0);
    if (temp_s1 != 0) {
        EIntr();
    }
}
