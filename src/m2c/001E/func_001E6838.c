#include "text_panel.h"

/* Goes on behind the letters of a command. */
void func_001E6838(TextLabel *self) {
    TextPanel *panel = self->panel;

    panel->command++;
    panel->text++;
}
