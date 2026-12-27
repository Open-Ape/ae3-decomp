#include "common.h"
#include "m2c_macros.h"

M2C_UNK spriteLayers_delete(M2C_UNK);
M2C_UNK Layout_clear(s32);
M2C_UNK operator_delete(s32);

/* Deletes the pictures of the button help and sprite layer 3 when the film mode ends. */
void ButtonHelp_destruct(void *arg0) {
    s32 temp_s0;

    Layout_clear(M2C_FIELD(arg0, s32 *, 8));
    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_s0 != 0) {
        Layout_clear(temp_s0);
        operator_delete(temp_s0);
    }
    spriteLayers_delete(3);
}
