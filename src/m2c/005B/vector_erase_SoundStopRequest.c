#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_copy_SoundStopRequest(s32, s32, s32, M2C_UNK);

/* Removes one request to stop a sound from the list and moves the later ones forward. */
s32 vector_erase_SoundStopRequest(void *arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_t7;

    temp_t7 = arg1 + 0x50;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != temp_t6) {
        vector_copy_SoundStopRequest(temp_t7, temp_t6, arg1, 0);
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - 0x50);
    return arg1;
}
