#include "common.h"
#include "m2c_macros.h"

M2C_UNK PackDirectory_destruct(s32);
M2C_UNK operator_delete(s32);

/* Frees the pictures of the title screen of the film mode. */
void CinemaFiles_closeTitle(void *arg0) {
    s32 temp_s0;

    if (M2C_FIELD(arg0, u8 *, 0) != 0) {
        temp_s0 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_s0 != 0) {
            PackDirectory_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        M2C_FIELD(arg0, u8 *, 0) = 0U;
    }
}
