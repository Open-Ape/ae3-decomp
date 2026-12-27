#include "name_entry_panel.h"

/* Starts to let the on-screen keyboard disappear within the given number of seconds; also shrinks it when the entered
 * code is answered. */
/* Lets the panel disappear. */
void TextEditor_fadeOut(Panel *self, f32 seconds)
{
    self->opacity = 1.0f;
    self->opacityPeriod = -seconds;
    self->opacityMoves = 1;
}
