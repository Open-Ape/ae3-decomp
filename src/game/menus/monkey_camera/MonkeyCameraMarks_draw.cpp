/*
 * MonkeyCameraMarks_draw: a part of src/game/menus/monkey_camera.cpp.
 * matching device: -fforce-addr of the folder keeps the addresses of the columns in registers.
 */
#include "game/menus/monkey_camera.h"

extern "C" {
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
}

/* The upper two rows come from the left with their last mark first, the lower two from the right. */
void MonkeyCameraMarks_draw(MonkeyCameraMarks *self)
{
    Layout_setFlags(self->layout, SPRITE_ONCE);
    for (s32 i = 0; i < MonkeyCameraMarks::COLUMNS; i++) {
        Layout_setPictureOffset(self->layout, self->parts[MonkeyCameraMarks::ALERT][4 - i], self->slide[i] * 0.4f + -0.4f, 0.0f);
        Layout_setPictureOffset(self->layout, self->parts[MonkeyCameraMarks::SPEED][4 - i], self->slide[i] * 0.4f + -0.4f, 0.0f);
        Layout_setPictureOffset(self->layout, self->parts[MonkeyCameraMarks::AGGRESSION][i], 0.4f - self->slide[i] * 0.4f, 0.0f);
        Layout_setPictureOffset(self->layout, self->parts[MonkeyCameraMarks::TEMPER][i], 0.4f - self->slide[i] * 0.4f, 0.0f);
        if (self->delay[i] <= 0) {
            if (self->slide[i] > 1.0f) {
                self->slide[i] -= self->speed[i];
                self->isSettling[i] = true;
            } else if (self->slide[i] < 1.0f) {
                self->slide[i] += self->speed[i];
            }
            self->speed[i] *= 0.86f;
            if (self->isSettling[i])
                self->speed[i] *= 0.64f;
        } else {
            self->delay[i]--;
        }
    }
}
