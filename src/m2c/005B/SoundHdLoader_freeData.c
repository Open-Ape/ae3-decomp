#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_deleteArray(s32);

/* Frees the header file of a set of sounds that was loaded in the background; called when the set is deleted. */
void SoundHdLoader_freeData(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_t7 != 0) {
        operator_deleteArray(temp_t7);
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
    }
}
