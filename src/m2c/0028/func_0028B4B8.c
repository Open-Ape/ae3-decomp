#include "name_entry_panel.h"

/* Lets the panel appear. */
void func_0028B4B8(Panel *self, f32 seconds)
{
    self->opacity = 0.0f;
    self->opacityMoves = 1;
    self->opacityPeriod = seconds;
}
