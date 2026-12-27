#include "common.h"
#include "game/enemies/enemy_MonkeyRider.h"
extern f32 game_pictureTime;

/* During the Unused state, counts down by the frame time and resets the timer to 0.1 seconds when it expires. */
s32 enemy_MonkeyRider_updateUnused(enemy_MonkeyRider *self) {
    f32 temp_f0;

    temp_f0 = self->unknown_2A0 - game_pictureTime;
    self->unknown_2A0 = temp_f0;
    if (temp_f0 <= 0.0f) {
        self->unknown_2A0 = (f32) 0.1f;
    }
    return 0;
}
