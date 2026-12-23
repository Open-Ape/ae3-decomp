#include "text_panel.h"

void func_001E5CF0(TextLabel *, s32);
void func_001E612C(TextLabel *, u16, s32);
void func_001E6838(TextLabel *);

/* Shows a text without commands, one letter in each call. */
void func_001E71D0(TextLabel *self)
{
    TextPanel *panel = self->panel;
    u16 letter;

    switch (panel->state) {
    case 0:
        func_001E5CF0(self, panel->part);
        self->panel->state = 1;
        break;
    case 1:
        letter = panel->plain[panel->letter];
        if (letter != 0) {
            func_001E612C(self, letter, 0);
            return;
        }
        func_001E6838(self);
        self->panel->state = 2;
        break;
    case 2:
        break;
    }
}
