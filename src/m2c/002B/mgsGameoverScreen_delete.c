#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_close();
M2C_UNK Layout_clear();
M2C_UNK operator_delete();

/* Frees the game over screen when its task is removed: layout, sound stream, sprite layer and the object itself. */
void mgsGameoverScreen_delete(M2C_UNK *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_t7;
    s32 temp_t6;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0x70);
    if (temp_t7 != NULL) {
        Layout_clear(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x70);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x6C);
    if (temp_t6 != -1) {
        SoundStream_close(temp_t6);
    }
    spriteLayers_delete(0x10);
    operator_delete(arg0);
}
