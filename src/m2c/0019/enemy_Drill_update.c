#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* While the bound drill is visible, advances its angle in radians and clamps its changing scale to the range from zero
 * to one. */
void enemy_Drill_update(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;

    if ((M2C_FIELD(arg0, s32 *, 0) != 0) && (M2C_FIELD(arg0, u8 *, 8) != 0)) {
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x14) + (M2C_FIELD(arg0, f32 *, 0x18) * game_pictureTime);
        M2C_FIELD(arg0, f32 *, 0x14) = temp_f2;
        if (temp_f2 < -3.1415927f) {
            M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f2 + 6.2831855f);
        }
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x14);
        if (temp_f1 > 3.1415927f) {
            M2C_FIELD(arg0, f32 *, 0x14) = (f32) (temp_f1 - 6.2831855f);
        }
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xC) + (M2C_FIELD(arg0, f32 *, 0x10) * game_pictureTime);
        M2C_FIELD(arg0, f32 *, 0xC) = temp_f2_2;
        if (temp_f2_2 < 0.0f) {
            M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
        }
        if (M2C_FIELD(arg0, f32 *, 0xC) > 1.0f) {
            M2C_FIELD(arg0, f32 *, 0xC) = 1.0f;
        }
    }
}
