#include "common.h"
#include "game/enemies/Elephant_MonkeyRider.h"
extern f32 game_pictureTime;

/* Runs the timer of the state Unused, again and again 0.1 seconds long; nothing else happens. */
s32 Elephant_MonkeyRider_updateUnused(Elephant_MonkeyRider *self) {
    f32 temp_f0;

    temp_f0 = self->unknown_10 - game_pictureTime;
    self->unknown_10 = temp_f0;
    if (temp_f0 <= 0.0f) {
        self->unknown_10 = (f32) 0.1f;
    }
    return 0;
}
