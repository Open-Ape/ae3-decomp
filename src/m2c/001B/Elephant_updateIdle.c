#include "common.h"
#include "game/enemies/Elephant.h"
extern f32 game_pictureTime;

/* This probable idle update counts down a nonzero timer and restarts it at one second each time it expires. */
s32 Elephant_updateIdle(Elephant *self) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = self->timer;
    if (temp_f1 != 0.0f) {
        temp_f0 = temp_f1 - game_pictureTime;
        self->timer = temp_f0;
        if (temp_f0 <= 0.0f) {
            self->timer = (f32) 1.0f;
        }
    }
    return 0;
}
