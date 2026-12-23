/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "text_panel.h"

void func_004CB46C(TextPanel *);

/* Goes on to the next part of the text: the letters of the last one fade out. */
void func_001E703C(TextLabel *self) {
    TextPanel *panel;
    func_004CB46C(self->panel);
    panel = self->panel;
    f32 zero = 0.0f;

    panel->style.dx = zero;
    panel->column = 0;
    panel->part++;
    panel->style.dy = zero;
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("" ::: "memory");
    panel->state = 0;
}
