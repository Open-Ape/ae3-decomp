#include "text_panel.h"

/* Sets the opacity and returns the last one. */
f32 func_001E74AC(TextLabel *self, f32 opacity) {
    TextPanel *panel = self->panel;
    f32 last;
#ifndef VERSION_SCPS_15096
    if (opacity != panel->opacity)
        panel->tintFrame = 0;
    /* matching device: volatile, retail loads the opacity again after the store of the frame. */
    last = *(volatile f32 *)&panel->opacity;
#else
    last = panel->opacity;
#endif
    panel->opacity = opacity;
    return last;
}
