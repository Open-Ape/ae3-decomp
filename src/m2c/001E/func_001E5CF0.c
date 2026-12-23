#include "text_panel.h"

void func_001E53D8(TextLabel *, u32);
void func_001E5A74(TextLabel *, u32);
/* matching device: the two functions for plain texts have no use for the number of the part. */
void func_001E5BB8(TextLabel *, u32);
void func_001E5C74(TextLabel *, u32);
void func_004CBB5C(TextPanel *);

/* Makes the commands or the letters of a part and begins with the first one. */
void func_001E5CF0(TextLabel *self, u32 part) {
    TextPanel *panel;
    s32 source;

    func_004CBB5C(self->panel);
    source = self->panel->style.source;
    if (source == 1) {
        func_001E5A74(self, part);
    } else if (source == 2) {
        func_001E5C74(self, part);
#ifndef VERSION_SCPS_15096
    } else if (source == 4) {
        func_001E5BB8(self, part);
#endif
    } else if (source == 3) {
        func_001E53D8(self, part);
    }
    panel = self->panel;
    panel->command = panel->commands.first;
    panel->text = panel->texts.first;
    panel->nextReading = panel->readings.first;
    panel->step = 0;
}
