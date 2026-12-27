#include "common.h"
#include "m2c_macros.h"

M2C_UNK Scene_deleteModel(s32, s32);

/* Deletes the laser model during base destruction if a scene was assigned. */
void enemy_MonkeyUfoLaser_destruct_base(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_t7 != 0) {
        Scene_deleteModel(temp_t7, M2C_FIELD(arg0, s32 *, 0x24));
    }
}
