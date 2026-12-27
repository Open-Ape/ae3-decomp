#include "name_entry_panel.h"

/* Starts to let the on-screen keyboard appear within the given number of seconds. */
/* Lets the panel appear. */
void TextEditor_fadeIn(Panel *self, f32 seconds)
{
    self->opacity = 0.0f;
    self->opacityMoves = 1;
    self->opacityPeriod = seconds;
}
