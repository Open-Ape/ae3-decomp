#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_destruct(s32);
M2C_UNK operator_delete(s32);

/* Frees the pictures of the studio when the player leaves it. */
void CinemaFiles_closeStudio(void *arg0) {
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_s0 != 0) {
            PackDirectory_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        M2C_FIELD(arg0, u8 *, 1) = 0U;
    }
}
