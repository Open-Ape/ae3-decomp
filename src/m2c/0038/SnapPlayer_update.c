#include "common.h"
#include "m2c_macros.h"

void snapPlayer_release();
extern f32 game_pictureTime;

/* Counts the frames in which nobody has asked for the snap movement and lets the player go after ten of them. */
void SnapPlayer_update(void **arg0) {
    s32 temp_t6;
    void *temp_t5;

    temp_t5 = *arg0;
    temp_t6 = M2C_FIELD(temp_t5, s32 *, 0) + 1;
    M2C_FIELD(temp_t5, s32 *, 0) = temp_t6;
    M2C_FIELD(temp_t5, f32 *, 4) = (f32) (M2C_FIELD(temp_t5, f32 *, 4) + game_pictureTime);
    if (temp_t6 == 0xA) {
        snapPlayer_release();
    }
}
