#include "text_panel.h"

/* Goes on to the next command. */
void func_001E49C0(TextLabel *self) {
    TextPanel *panel = self->panel;

    panel->step = 0;
    panel->command++;
}
