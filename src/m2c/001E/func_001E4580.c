#include "text_panel.h"

/* The height of a line. */
f32 func_001E4580(TextLabel *self) {
    TextPanel *panel = self->panel;

    return panel->style.height + panel->style.leading;
}
