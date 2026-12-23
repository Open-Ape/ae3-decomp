#include "text_panel.h"

void func_004CB514(TextPanel *);

/* Centres a reading above its word and goes on behind it. */
void func_001E6858(TextLabel *self) {
    TextPanel *panel;

    func_004CB514(self->panel);
    panel = self->panel;
    panel->command++;
    panel->nextReading++;
}
