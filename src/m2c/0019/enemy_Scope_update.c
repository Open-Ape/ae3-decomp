#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* Advances the visible scope's angle each frame and limits it to the range from minus 90 to zero degrees. */
void enemy_Scope_update(void *arg0) {
    f32 temp_f0;

    if ((M2C_FIELD(arg0, s32 *, 0) != 0) && (M2C_FIELD(arg0, u8 *, 8) != 0)) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x50) + (M2C_FIELD(arg0, f32 *, 0x54) * game_pictureTime);
        M2C_FIELD(arg0, f32 *, 0x50) = temp_f0;
        if (temp_f0 < -1.5707964f) {
            M2C_FIELD(arg0, f32 *, 0x50) = -1.5707964f;
        }
        if (M2C_FIELD(arg0, f32 *, 0x50) > 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x50) = 0.0f;
        }
    }
}
