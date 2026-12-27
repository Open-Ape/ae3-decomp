#include "common.h"
#include "m2c_macros.h"

M2C_UNK spriteLayers_delete(M2C_UNK);
M2C_UNK mgsTasks_destroy(s32);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK **D_00693D24;

/* Removes the pause menu of Mesal Gear Solid with all its screens when the stage ends. */
void mgsPause_destroy(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00693D24;
    if (temp_s0 != NULL) {
        mgsTasks_destroy(M2C_FIELD(temp_s0, s32 *, 8));
        spriteLayers_delete(0x21);
        spriteLayers_delete(0x1B);
        operator_delete(temp_s0);
    }
    D_00693D24 = NULL;
}
