#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Mod_initForMusic(s32);
s32 *sh_getPointer(s32);
s32 sh_alloc(M2C_UNK, M2C_UNK *);
s32 DIntr();
M2C_UNK EIntr();
s32 Sg2Slot_newOwnerNumber();
extern M2C_UNK D_0072C480;

/* Creates a player object for a piece of music or a sound effect and returns its handle. */
s32 Sg2Mod_allocate(void) {
    s32 *temp_s0;
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = DIntr();
    temp_v0 = sh_alloc(0x9B4, &D_0072C480);
    temp_s0 = sh_getPointer(temp_v0);
    M2C_FIELD(temp_s0, s32 *, 4) = Sg2Slot_newOwnerNumber();
    Sg2Mod_initForMusic(temp_v0);
    if (temp_s1 != 0) {
        EIntr();
    }
    return temp_v0;
}
