#include "name_entry_panel.h"

/* Lets the panel disappear. */
void func_0028B4CC(Panel *self, f32 seconds)
{
    self->opacity = 1.0f;
    self->opacityPeriod = -seconds;
    self->opacityMoves = 1;
}
