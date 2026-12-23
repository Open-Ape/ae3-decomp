#include "text_panel.h"

/* The Japanese version has neither the function nor the flag. */
#ifndef VERSION_SCPS_15096
void func_001E611C(TextLabel *self) {
    self->panel->resetsColor = 1;
}
#endif
