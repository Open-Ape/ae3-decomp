#include "text_panel.h"

/* Switches the sounds of the text off and returns the flag as it was. */
u8 func_001E7470(TextLabel *self) {
    TextPanel *panel = self->panel;
    TextFlag quiet = panel->quiet;

    panel->quiet = 1;
    return quiet;
}
