/* Part of stage_clear.cpp: it matches only with one more option of the compiler. */
#include "game/menus/stage_clear_internal.h"

extern "C" {

/* Every six frames one more digit begins to run through the numbers. It stops when it comes to the right one. */
void ClearTimePanel_draw(ClearTimePanel *self)
{
    Layout_setFlags(self->layout, SPRITE_ONCE);
    Layout_setFrame(self->layout, self->time);
    for (s32 i = 0; i < ClearTimePanel::DIGITS; i++) {
        if (self->frames >= i * 6) {
            if (self->hasStopped[i])
                Layout_setPictureFrame(self->layout, self->parts[i], (f32)self->digits[i]);
            else if (self->time == (f32)self->digits[i])
                self->hasStopped[i] = true;
            else
                Layout_setPictureFrame(self->layout, self->parts[i], self->time);
        }
    }
    self->frames++;
}

}
