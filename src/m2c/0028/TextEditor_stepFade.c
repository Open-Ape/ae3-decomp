#include "name_entry_panel.h"

extern f32 game_pictureRate; /* frames in a second */

/* Moves the opacity on by one frame and stops it at either end. */
f32 TextEditor_stepFade(Panel *self)
{
    self->opacity += 1.0f / (game_pictureRate * self->opacityPeriod);
    if (self->opacity > 1.0f) {
        self->opacity = 1.0f;
        self->opacityMoves = 0;
    } else if (self->opacity < 0.0f) {
        self->opacityMoves = 0;
        self->opacity = 0.0f;
    }
    return self->opacity;
}
